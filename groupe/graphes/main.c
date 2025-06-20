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


void affiche_matrice(int **matrice, int nbligne, int nbcol) {
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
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

    int n = 15;

    // -------- MATRICE D'ADJACENCE ET COMPOSANTES ----------
    int **mat = matrice_adjacence(n);
    partition *part = trouver_composantes_adjacence(mat, n);

    if (part)
    {
        genere_graphe_adjacence(mat, n);
        genere_graphe_avec_composantes(part, n, "g1.dot");
        libere_partition(part);
    }
    libere_matrice(mat, n);

    // -------- GRAPHE D'ARETES SIMPLE ----------
    graphe_aretes *g = generer_graphe_aretes(n);
    genere_graphe_aretes(g);

    printf("\n--- Arêtes du graphe initial ---\n");
    for (int i = 0; i < g->nb_aretes; i++)
        printf("  %d -- %d\n", g->aretes[i].a, g->aretes[i].b);
    }

    int nb_res = 0;
    Kruskal(g, &nb_res);


    int nbligne = 30;
    int nbcol = 30;
    int x1=15;
    int y1=15;
    int x2=29;
    int y2=29;
    graphe_aretes *graphe = genere_graphe_laby(nbcol, nbligne);
    

=======
    int x = 7, y = 7;
    graphe_aretes *graphe = genere_graphe_laby(x, y);
>>>>>>> 1663facf1dad2d2bb0fe7f14bd432859cbe289c0
    Kruskal(graphe, &graphe->nb_aretes);
    genere_graphe_aretes(graphe);
    int **mur=Creatematrix(graphe,nbcol,nbligne);
    int **path=getpath(mur,nbligne,nbcol,x1,y1,x2,y2);
    int **dist=createdist(mur,nbligne,nbcol,x1,y1);
    affiche_matrice(dist,nbligne,nbcol);






    SDL_Window *windowtiles = SDL_CreateWindow("labyrinthe_tuiles", 100, 100, 400, 400, SDL_WINDOW_RESIZABLE);
    SDL_Renderer *renderertiles = SDL_CreateRenderer(windowtiles, -1, SDL_RENDERER_ACCELERATED);

    SDL_Window *windowdroite = SDL_CreateWindow("labyrinthe_droites", 650, 100, 400, 400, SDL_WINDOW_RESIZABLE);
    SDL_Renderer *rendererdroite = SDL_CreateRenderer(windowdroite, -1, SDL_RENDERER_ACCELERATED);

<<<<<<< HEAD
    afficheMatriceUTF8(graphe, nbcol, nbligne,x1,y1,x2,y2,path);
=======
    // Chargement textures voiture
    SDL_Texture *car_north = IMG_LoadTexture(renderertiles, "voiture/north.png");
    SDL_Texture *car_south = IMG_LoadTexture(renderertiles, "voiture/south.png");
    SDL_Texture *car_east = IMG_LoadTexture(renderertiles, "voiture/east.png");
    SDL_Texture *car_west = IMG_LoadTexture(renderertiles, "voiture/west.png");

    // Initialisation
    int **matrice = Creatematrix(graphe, x, y); // génère une fois
    int posx = 1, posy = 1;
    SDL_Texture *current_car = car_south;
>>>>>>> 1663facf1dad2d2bb0fe7f14bd432859cbe289c0

    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;

    while (program_on)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                program_on = SDL_FALSE;

            else if (event.type == SDL_KEYDOWN)
            {
                int walls = matrice[posy][posx];

                switch (event.key.keysym.sym)
                {
                case SDLK_ESCAPE:
                    program_on = SDL_FALSE;
                    break;
                case SDLK_z: // haut
                    if (posy > 0 && !(walls & HAUT))
                    {
                        posy--;
                        current_car = car_north;
                    }
                    break;
                case SDLK_s: // bas
                    if (posy < y - 1 && !(walls & BAS))
                    {
                        posy++;
                        current_car = car_south;
                    }
                    break;
                case SDLK_q: // gauche
                    if (posx > 0 && !(walls & GAUCHE))
                    {
                        posx--;
                        current_car = car_west;
                    }
                    break;
                case SDLK_d: // droite
                    if (posx < x - 1 && !(walls & DROIT))
                    {
                        posx++;
                        current_car = car_east;
                    }
                    break;
                }
            }
        }

        int wtiles, htiles, wdroite, hdroite;
        SDL_GetWindowSize(windowtiles, &wtiles, &htiles);
        SDL_GetWindowSize(windowdroite, &wdroite, &hdroite);

<<<<<<< HEAD
        renderertiles = afficheSDL(graphe, nbcol, nbligne, renderertiles, wtiles, htiles);
        rendererdroite = affichedroite(graphe, nbcol, nbligne, rendererdroite, wdroite, hdroite, x1, y1);
=======
        // Affichage labyrinthe tuiles
        renderertiles = afficheSDL(graphe, x, y, renderertiles, wtiles, htiles, posx, posy, current_car);
>>>>>>> 1663facf1dad2d2bb0fe7f14bd432859cbe289c0

        // Affichage mur + carré rouge dans fenêtre droite
        rendererdroite = affichedroite(graphe, x, y, rendererdroite, wdroite, hdroite);
        int cell_width = wdroite / x;
        int cell_height = hdroite / y;

        SDL_Rect rect = {
            .x = posx * cell_width + cell_width / 4,
            .y = posy * cell_height + cell_height / 4,
            .w = cell_width / 2,
            .h = cell_height / 2};
        SDL_SetRenderDrawColor(rendererdroite, 255, 0, 0, 255);
        SDL_RenderFillRect(rendererdroite, &rect);
        SDL_RenderPresent(rendererdroite);

        SDL_Delay(16);
    }

    // Libération textures voiture
    SDL_DestroyTexture(car_north);
    SDL_DestroyTexture(car_south);
    SDL_DestroyTexture(car_east);
    SDL_DestroyTexture(car_west);

    SDL_DestroyRenderer(renderertiles);
    SDL_DestroyWindow(windowtiles);
    SDL_DestroyRenderer(rendererdroite);
    SDL_DestroyWindow(windowdroite);
    deplacementsUTF8(graphe, x, y);

    libere_graphe_aretes(graphe);
    libere_graphe_aretes(g);
    libere_matrice(matrice, y);

    IMG_Quit();
    SDL_Quit();

    return 0;
}
