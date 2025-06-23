#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "partition.h"
#include "graphe_adjacence.h"
#include "graphe_aretes.h"
#include "affichage.h"
#include "../parcoursgraphe/bfs.h"
#include "../parcoursgraphe/a_star.h"

#define OFFSET_EPSILON 15
typedef struct
{
    int x;
    int y;
    int orientation; // indice 0 -> Nord / 1 -> est / 2 -> sud / 3 -> west
    int offset[2];   // axe haut bas / axe droite gauche
} car;

void affiche_matrice(int **matrice, int nbligne, int nbcol)
{
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            printf("%3d ", matrice[i][j]); // formaté pour aligner
        }
        printf("\n");
    }
}
int main()
{
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);
    srand(time(NULL));
    int nbligne = 10;
    int nbcol = 10;
    graphe_aretes *graphe = genere_graphe_laby(nbcol, nbligne);
    Kruskal_p(graphe, &graphe->nb_aretes,0.5);
    genere_graphe_aretes(graphe);
    SDL_Window *windowtiles = SDL_CreateWindow("labyrinthe_tuiles", 100, 100, 800, 800, SDL_WINDOW_RESIZABLE);
    if (!windowtiles)
    {
        fprintf(stderr, "Erreur SDL_CreateWindow (tiles): %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }
    SDL_Renderer *renderertiles = SDL_CreateRenderer(windowtiles, -1, SDL_RENDERER_SOFTWARE);
    if (!renderertiles)
    {
        fprintf(stderr, "Erreur création renderertiles : %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }
    SDL_Window *windowdroite = SDL_CreateWindow("labyrinthe_droites", 650, 100, 400, 400, SDL_WINDOW_RESIZABLE);
    SDL_Renderer *rendererdroite = SDL_CreateRenderer(windowdroite, -1, SDL_RENDERER_SOFTWARE);
    if (!rendererdroite)
    {
        fprintf(stderr, "Erreur création rendererdroite: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }
    // Chargement textures voiture
    SDL_Texture *cartexture[4];
    cartexture[0] = IMG_LoadTexture(renderertiles, "voiture/north.png");
    cartexture[1] = IMG_LoadTexture(renderertiles, "voiture/west.png");
    cartexture[2] = IMG_LoadTexture(renderertiles, "voiture/south.png");
    cartexture[3] = IMG_LoadTexture(renderertiles, "voiture/east.png");

    car *mycar;
    mycar = malloc(sizeof(car));
    mycar->x = rand() % nbligne;
    mycar->y = rand() % nbcol;

    for (int i = 0; i < 2; i++)
    {
        mycar->offset[i] = 0;
    }
    mycar->orientation = 0;

    int destx = rand() % nbligne;
    int desty = rand() % nbcol;
    printf("mycarx %d\nmycary %d\ndestx %d\ndesty %d\n", mycar->x, mycar->y, destx, desty);
    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;
    int speed=16;
    int **mur = Creatematrix(graphe, nbcol, nbligne);
    int *visited=NULL;
    ajouterPoidsTerrain(mur,nbligne,nbcol);
    int **path = a_star(mur, nbligne, nbcol, mycar->x, mycar->y, destx, desty,heuristique_manhattan,&visited);
    if (!path || path[mycar->x][mycar->y] < 0)
    {
        affiche_matrice(path,nbligne,nbcol);
        printf("\n %d\n",path[mycar->x][mycar->y]);
        return EXIT_FAILURE;
    }
    affiche_matrice(path, nbligne, nbcol);
    afficheMatriceUTF8(graphe, nbcol, nbligne, mycar->x, mycar->y, destx, desty, path);
    while (program_on)

    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                program_on = SDL_FALSE;

            else if (event.type == SDL_KEYDOWN)
            {

                switch (event.key.keysym.sym)
                {
                case SDLK_ESCAPE:
                    program_on = SDL_FALSE;
                    break;
                }
            }
        }
        int wtiles, htiles, wdroite, hdroite;
        SDL_GetWindowSize(windowtiles, &wtiles, &htiles);
        SDL_GetWindowSize(windowdroite, &wdroite, &hdroite);
        int cell_width = wtiles / nbcol;
        int cell_height = htiles / nbligne;
        if(mur[mycar->x][mycar->y] & HERBE){
            speed=8;
        }else if( mur[mycar->x][mycar->y] & EAU){
            speed=4;
        }else{
            speed=16;
        }
        if (mycar->x == destx && mycar->y == desty)
        {
            destx = rand() % nbcol;
            desty = rand() % nbligne;
            path = a_star(mur, nbligne, nbcol, mycar->x, mycar->y, destx, desty,heuristique_manhattan,&visited);
            if (!path || path[mycar->x][mycar->y] < 0)
            {
                fprintf(stderr, "Erreur : aucun chemin trouvé.\n");
                return EXIT_FAILURE;
            }
        }
        else // partie offset pour un rendu + fluide
        {
            if (mycar->x > 0 && path[mycar->x][mycar->y] == path[mycar->x - 1][mycar->y] + 1)
            {
                if (mycar->offset[0] + (cell_height / speed) > cell_height / 2)
                {
                    path[mycar->x][mycar->y] = -1;
                    mycar->x -= 1;
                    mycar->offset[0] = -cell_height / 2;
                }
                else
                {
                    if (abs(mycar->offset[1]) > OFFSET_EPSILON)
                    {
                        if (mycar->offset[1] < 0)
                        {
                            mycar->offset[1] += cell_width / speed;
                            mycar->orientation = 3;
                        }
                        else
                        {
                            mycar->offset[1] -= cell_width / speed;
                            mycar->orientation = 1;
                        }
                    }
                    else
                    {
                        mycar->offset[1] = 0;
                        mycar->offset[0] += cell_height / speed;
                        mycar->orientation = 0;
                    }
                }
            }

            else if (mycar->y < nbcol - 1 && path[mycar->x][mycar->y] == path[mycar->x][mycar->y + 1] + 1)
            {
                if (mycar->offset[1] + (cell_width / speed) > cell_width / 2)
                {
                    path[mycar->x][mycar->y] = -1;
                    mycar->y += 1;
                    mycar->offset[1] = -cell_width / 2;
                }
                else
                {
                    if (abs(mycar->offset[0]) > OFFSET_EPSILON)
                    {
                        if (mycar->offset[0] < 0)
                        {
                            mycar->offset[0] += cell_height / speed;
                            mycar->orientation = 0;
                        }
                        else
                        {
                            mycar->offset[0] -= cell_height / speed;
                            mycar->orientation = 2;
                        }
                    }
                    else
                    {
                        mycar->offset[0] = 0;
                        mycar->offset[1] += cell_width / speed;
                        mycar->orientation = 3;
                    }
                }
            }

            else if (mycar->x < nbligne - 1 && path[mycar->x][mycar->y] == path[mycar->x + 1][mycar->y] + 1)
            {
                if (mycar->offset[0] - (cell_height / speed) < -cell_height / 2)
                {
                    path[mycar->x][mycar->y] = -1;
                    mycar->x += 1;
                    mycar->offset[0] = cell_height / 2;
                }
                else
                {
                    if (abs(mycar->offset[1]) > OFFSET_EPSILON)
                    {
                        if (mycar->offset[1] < 0)
                        {
                            mycar->offset[1] += cell_width / speed;
                            mycar->orientation = 3;
                        }
                        else
                        {
                            mycar->offset[1] -= cell_width / speed;
                            mycar->orientation = 1;
                        }
                    }
                    else
                    {
                        mycar->offset[1] = 0;
                        mycar->offset[0] -= cell_height / speed;
                        mycar->orientation = 2;
                    }
                }
            }

            else
            {
                if (mycar->offset[1] - (cell_width / speed) < -cell_width / 2)
                {
                    path[mycar->x][mycar->y] = -1;
                    mycar->y -= 1;
                    mycar->offset[1] = cell_width / 2;
                }
                else
                {
                    if (abs(mycar->offset[0]) > OFFSET_EPSILON)
                    {
                        if (mycar->offset[0] < 0)
                        {
                            mycar->offset[0] += cell_height / speed;
                            mycar->orientation = 0;
                        }
                        else
                        {
                            mycar->offset[0] -= cell_height / speed;
                            mycar->orientation = 2;
                        }
                    }
                    else
                    {
                        mycar->offset[0] = 0;
                        mycar->offset[1] -= cell_width / speed;
                        mycar->orientation = 1;
                    }
                }
            }
        }
        // Affichage labyrinthe tuiles
        renderertiles = afficheSDL(graphe, nbcol, nbligne, renderertiles, wtiles, htiles, mycar->y, mycar->x, mycar->offset, cartexture[mycar->orientation]);

        // Affichage mur + carré rouge dans fenêtre droite
        rendererdroite = affichedroite(mur, path, nbcol, nbligne, rendererdroite, wdroite, hdroite);

        // SDL_Rect rect = {
        //     .x = mycar->y * cell_height + cell_height / 4,
        //     .y = mycar->x * cell_width + cell_width / 4,
        //     .w = cell_width / 2,
        //     .h = cell_height / 2};
        // SDL_SetRenderDrawColor(rendererdroite, 0, 0, 0, 255);
        // SDL_RenderFillRect(rendererdroite, &rect);
        SDL_RenderPresent(rendererdroite);

        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderertiles);
    SDL_DestroyWindow(windowtiles);
    SDL_DestroyRenderer(rendererdroite);
    SDL_DestroyWindow(windowdroite);
    // deplacementsUTF8(graphe, nbcol, nbligne);

    libere_graphe_aretes(graphe);
    libere_matrice(mur, nbligne);
    free(mycar);
    IMG_Quit();
    SDL_Quit();

    return 0;
}
