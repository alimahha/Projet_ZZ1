#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "../graphes/partition.h"
#include "../graphes/graphe_adjacence.h"
#include "../graphes/graphe_aretes.h"
#include "../graphes/affichage.h"
#include "../parcoursgraphe/bfs.h"
#include "../parcoursgraphe/a_star.h"

#define OFFSET_EPSILON 15
typedef struct
{
    int x;
    int y;
    int orientation; // indice 0 -> Nord / 1 -> est / 2 -> sud / 3 -> west
    int offset[2];   // axe haut bas / axe droite gauche
    int speed;
} car;

void movecar(int **mur, car *mycar, int d, int cell_width, int cell_height, int speed)
{
    int i = mycar->x;
    int j = mycar->y;
    int k = cell_height / 4;
    switch (d)
    {
    case 0: // droite
        if (mycar->offset[1] + (cell_width / speed) > cell_width / 2)
        {
            if (!(mur[i][j] & DROIT) && j < cell_width - 1)
            {
                mycar->y += 1;
                mycar->offset[1] = -cell_width / 2;
            }
        }
        else
        {

            mycar->offset[1] += cell_width / speed;
            mycar->orientation = 3;
        }
        break;

    case 1: // haut
        if (mycar->offset[0] + (cell_height / speed) > cell_height / 2)
        {
            if (!(mur[i][j] & HAUT) && i > 0)
            {
                mycar->x -= 1;
                mycar->offset[0] = -cell_height / 2;
            }
        }
        else
        {
            mycar->offset[0] += cell_height / speed;
            mycar->orientation = 0;
        }
        break;

    case 2: // gauche
        if (mycar->offset[1] - (cell_width / speed) < -cell_width / 2)
        {
            if (!(mur[i][j] & GAUCHE) && j > 0)
            {
                mycar->y -= 1;
                mycar->offset[1] = cell_width / 2;
            }
        }
        else
        {
            mycar->offset[1] -= cell_width / speed;
            mycar->orientation = 1;
        }
        break;

    case 3: // bas
        if (mycar->offset[0] - (cell_height / speed) < -cell_height / 2)
        {
            if (!(mur[i][j] & BAS) && i < cell_height - 1)
            {
                mycar->x += 1;
                mycar->offset[0] = cell_height / 2;
            }
        }
        else
        {
            mycar->offset[0] -= cell_height / speed;
            mycar->orientation = 2;
        }
        break;
    }
}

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
    int nbligne = 15;
    int nbcol = 15;
    graphe_aretes *graphe = genere_graphe_laby(nbcol, nbligne);
    Kruskal_p(graphe, &graphe->nb_aretes, 0.5);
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
    cartexture[0] = IMG_LoadTexture(renderertiles, "../graphes/voiture/north.png");
    cartexture[1] = IMG_LoadTexture(renderertiles, "../graphes/voiture/west.png");
    cartexture[2] = IMG_LoadTexture(renderertiles, "../graphes/voiture/south.png");
    cartexture[3] = IMG_LoadTexture(renderertiles, "../graphes/voiture/east.png");

    SDL_Texture *bidon = IMG_LoadTexture(renderertiles, "../graphes/bidon.png");
    SDL_Texture *cadenas = IMG_LoadTexture(renderertiles, "../graphes/cadenas.png");

    int bidon_x = rand() % nbcol;
    int bidon_y = rand() % nbligne;
    int cadenas_x = rand() % nbcol;
    int cadenas_y = rand() % nbligne;

    // Ces booléens indiquent s’ils sont encore visibles
    SDL_bool bidon_visible = SDL_TRUE;
    SDL_bool cadenas_visible = SDL_TRUE;

    car *eclaireur;
    eclaireur = malloc(sizeof(car));
    eclaireur->x = nbligne - 1;
    eclaireur->y = nbcol - 1;

    car *mycar;
    mycar = malloc(sizeof(car));
    mycar->x = 0;
    mycar->y = 0;

    // On s’assure que ce ne sont pas les mêmes que la position initiale de la voiture
    while ((bidon_x == mycar->x && bidon_y == mycar->y) || (cadenas_x == mycar->x && cadenas_y == mycar->y) ||
           (cadenas_x == bidon_x && cadenas_y == bidon_y))
    {
        bidon_x = rand() % nbcol;
        bidon_y = rand() % nbligne;
        cadenas_x = rand() % nbcol;
        cadenas_y = rand() % nbligne;
    }

    for (int i = 0; i < 2; i++)
    {
        eclaireur->offset[i] = 0;
        mycar->offset[i] = 0;
    }
    eclaireur->orientation = 0;
    mycar->orientation = 0;
    printf("eclaireurx %d\neclaireury %d\nmycar->x %d\nmycar->y %d\n", eclaireur->x, eclaireur->y, mycar->x, mycar->y);
    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;
    int speedeclaireur = 16;
    int speedcar = 16;
    int **mur = Creatematrix(graphe, nbcol, nbligne);
    int *visited = NULL;
    ajouterPoidsTerrain(mur, nbligne, nbcol);
    int **path = a_star(mur, nbligne, nbcol, eclaireur->x, eclaireur->y, mycar->x, mycar->y, heuristique_manhattan, &visited);
    if (!path || path[eclaireur->x][eclaireur->y] < 0)
    {
        affiche_matrice(path, nbligne, nbcol);
        printf("\n %d\n", path[eclaireur->x][eclaireur->y]);
        return EXIT_FAILURE;
    }
    affiche_matrice(path, nbligne, nbcol);
    afficheMatriceUTF8(graphe, nbcol, nbligne, eclaireur->x, eclaireur->y, mycar->x, mycar->y, path);
    while (program_on)
    {
        int wtiles, htiles, wdroite, hdroite;
        SDL_GetWindowSize(windowtiles, &wtiles, &htiles);
        SDL_GetWindowSize(windowdroite, &wdroite, &hdroite);
        int cell_width = wtiles / nbcol;
        int cell_height = htiles / nbligne;

        path = a_star(mur, nbligne, nbcol, eclaireur->x, eclaireur->y, mycar->x, mycar->y, heuristique_manhattan, &visited);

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
                case SDLK_RIGHT:
                    movecar(mur, mycar, 0, cell_width, cell_height, speedcar);
                    break;
                case SDLK_UP:
                    movecar(mur, mycar, 1, cell_width, cell_height, speedcar);
                    break;
                case SDLK_LEFT:
                    movecar(mur, mycar, 2, cell_width, cell_height, speedcar);
                    break;
                case SDLK_DOWN:
                    movecar(mur, mycar, 3, cell_width, cell_height, speedcar);
                    break;
                }
                // Vérification de la collecte
                if (bidon_visible && mycar->x == bidon_x && mycar->y == bidon_y)
                {
                    bidon_visible = SDL_FALSE;
                    printf("Bidon ramassé !\n");
                }
                if (cadenas_visible && mycar->x == cadenas_x && mycar->y == cadenas_y)
                {
                    cadenas_visible = SDL_FALSE;
                    printf("Cadenas ramassé !\n");
                }
            }
        }
        if (mur[eclaireur->x][eclaireur->y] & HERBE)
        {
            speedeclaireur = 32;
        }
        else if (mur[eclaireur->x][eclaireur->y] & EAU)
        {
            speedeclaireur = 50;
        }
        else
        {
            speedeclaireur = 16;
        }
        if (mur[mycar->x][mycar->y] & HERBE)
        {
            speedcar = 8;
        }
        else if (mur[mycar->x][mycar->y] & EAU)
        {
            speedcar = 16;
        }
        else
        {
            speedcar = 4;
        }
        if (eclaireur->x == mycar->x && eclaireur->y == mycar->y)
        {
            printf("PERDU");
            exit(0);
        }
        else // partie offset pour un rendu + fluide
        {
            if (eclaireur->x > 0 && path[eclaireur->x][eclaireur->y] == path[eclaireur->x - 1][eclaireur->y] + 1)
            {
                if (eclaireur->offset[0] + (cell_height / speedeclaireur) > cell_height / 2)
                {
                    path[eclaireur->x][eclaireur->y] = -1;
                    eclaireur->x -= 1;
                    eclaireur->offset[0] = -cell_height / 2;
                }
                else
                {
                    if (abs(eclaireur->offset[1]) > OFFSET_EPSILON)
                    {
                        if (eclaireur->offset[1] < 0)
                        {
                            eclaireur->offset[1] += cell_width / speedeclaireur;
                            eclaireur->orientation = 3;
                        }
                        else
                        {
                            eclaireur->offset[1] -= cell_width / speedeclaireur;
                            eclaireur->orientation = 1;
                        }
                    }
                    else
                    {
                        eclaireur->offset[1] = 0;
                        eclaireur->offset[0] += cell_height / speedeclaireur;
                        eclaireur->orientation = 0;
                    }
                }
            }

            else if (eclaireur->y < nbcol - 1 && path[eclaireur->x][eclaireur->y] == path[eclaireur->x][eclaireur->y + 1] + 1)
            {
                if (eclaireur->offset[1] + (cell_width / speedeclaireur) > cell_width / 2)
                {
                    path[eclaireur->x][eclaireur->y] = -1;
                    eclaireur->y += 1;
                    eclaireur->offset[1] = -cell_width / 2;
                }
                else
                {
                    if (abs(eclaireur->offset[0]) > OFFSET_EPSILON)
                    {
                        if (eclaireur->offset[0] < 0)
                        {
                            eclaireur->offset[0] += cell_height / speedeclaireur;
                            eclaireur->orientation = 0;
                        }
                        else
                        {
                            eclaireur->offset[0] -= cell_height / speedeclaireur;
                            eclaireur->orientation = 2;
                        }
                    }
                    else
                    {
                        eclaireur->offset[0] = 0;
                        eclaireur->offset[1] += cell_width / speedeclaireur;
                        eclaireur->orientation = 3;
                    }
                }
            }

            else if (eclaireur->x < nbligne - 1 && path[eclaireur->x][eclaireur->y] == path[eclaireur->x + 1][eclaireur->y] + 1)
            {
                if (eclaireur->offset[0] - (cell_height / speedeclaireur) < -cell_height / 2)
                {
                    path[eclaireur->x][eclaireur->y] = -1;
                    eclaireur->x += 1;
                    eclaireur->offset[0] = cell_height / 2;
                }
                else
                {
                    if (abs(eclaireur->offset[1]) > OFFSET_EPSILON)
                    {
                        if (eclaireur->offset[1] < 0)
                        {
                            eclaireur->offset[1] += cell_width / speedeclaireur;
                            eclaireur->orientation = 3;
                        }
                        else
                        {
                            eclaireur->offset[1] -= cell_width / speedeclaireur;
                            eclaireur->orientation = 1;
                        }
                    }
                    else
                    {
                        eclaireur->offset[1] = 0;
                        eclaireur->offset[0] -= cell_height / speedeclaireur;
                        eclaireur->orientation = 2;
                    }
                }
            }

            else
            {
                if (eclaireur->offset[1] - (cell_width / speedeclaireur) < -cell_width / 2)
                {
                    path[eclaireur->x][eclaireur->y] = -1;
                    eclaireur->y -= 1;
                    eclaireur->offset[1] = cell_width / 2;
                }
                else
                {
                    if (abs(eclaireur->offset[0]) > OFFSET_EPSILON)
                    {
                        if (eclaireur->offset[0] < 0)
                        {
                            eclaireur->offset[0] += cell_height / speedeclaireur;
                            eclaireur->orientation = 0;
                        }
                        else
                        {
                            eclaireur->offset[0] -= cell_height / speedeclaireur;
                            eclaireur->orientation = 2;
                        }
                    }
                    else
                    {
                        eclaireur->offset[0] = 0;
                        eclaireur->offset[1] -= cell_width / speedeclaireur;
                        eclaireur->orientation = 1;
                    }
                }
            }
        }
        // Affichage labyrinthe tuiles

        renderertiles = afficheSDL(mur, nbcol, nbligne, renderertiles, wtiles, htiles);
        renderertiles = affichecar(nbcol, nbligne, renderertiles, wtiles, htiles, eclaireur->y, eclaireur->x, eclaireur->offset, cartexture[eclaireur->orientation]);
        renderertiles = affichecar(nbcol, nbligne, renderertiles, wtiles, htiles, mycar->y, mycar->x, mycar->offset, cartexture[mycar->orientation]);

        // Affichage mur + carré rouge dans fenêtre droite
        rendererdroite = affichedroite(mur, path, nbcol, nbligne, rendererdroite, wdroite, hdroite);
        if (bidon_visible)
        {
            SDL_Rect bidon_rect = {
                .x = bidon_x * cell_width + cell_width / 4,
                .y = bidon_y * cell_height + cell_height / 4,
                .w = cell_width / 2,
                .h = cell_height / 2};
            SDL_RenderCopy(renderertiles, bidon, NULL, &bidon_rect);
        }

        if (cadenas_visible)
        {
            SDL_Rect cadenas_rect = {
                .x = cadenas_x * cell_width + cell_width / 4,
                .y = cadenas_y * cell_height + cell_height / 4,
                .w = cell_width / 2,
                .h = cell_height / 2};
            SDL_RenderCopy(renderertiles, cadenas, NULL, &cadenas_rect);
        }
        SDL_RenderPresent(rendererdroite);
        SDL_RenderPresent(renderertiles);
        SDL_Delay(16);
    }
    SDL_DestroyTexture(bidon);
    SDL_DestroyTexture(cadenas);
    SDL_DestroyRenderer(renderertiles);
    SDL_DestroyWindow(windowtiles);
    SDL_DestroyRenderer(rendererdroite);
    SDL_DestroyWindow(windowdroite);
    // deplacementsUTF8(graphe, nbcol, nbligne);

    libere_graphe_aretes(graphe);
    libere_matrice(mur, nbligne);
    free(eclaireur);
    IMG_Quit();
    SDL_Quit();

    return 0;
}
