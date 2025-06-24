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

    int nb_res = 0;
    Kruskal(g, &nb_res);

    int nbligne = 10;
    int nbcol = 10;
    int x1 = 0;
    int y1 = 0;
    int x2 = 9;
    int y2 = 9;
    graphe_aretes *graphe = genere_graphe_laby(nbcol, nbligne);
    Kruskal_p(graphe, &graphe->nb_aretes,0.4);
    genere_graphe_aretes(graphe);

    SDL_Window *windowtiles = SDL_CreateWindow("labyrinthe_tuiles", 100, 100, 400, 400, SDL_WINDOW_RESIZABLE);
    SDL_Renderer *renderertiles = SDL_CreateRenderer(windowtiles, -1, SDL_RENDERER_ACCELERATED);

    SDL_Window *windowdroite = SDL_CreateWindow("labyrinthe_droites", 650, 100, 400, 400, SDL_WINDOW_RESIZABLE);
    SDL_Renderer *rendererdroite = SDL_CreateRenderer(windowdroite, -1, SDL_RENDERER_ACCELERATED);

    // Chargement textures voiture
    SDL_Texture *car_north = IMG_LoadTexture(renderertiles, "voiture/north.png");
    SDL_Texture *car_south = IMG_LoadTexture(renderertiles, "voiture/south.png");
    SDL_Texture *car_east = IMG_LoadTexture(renderertiles, "voiture/east.png");
    SDL_Texture *car_west = IMG_LoadTexture(renderertiles, "voiture/west.png");

    int posx = 1, posy = 1;
    SDL_Texture *current_car = car_south;

    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;
    int **mur = Creatematrix(graphe, nbcol, nbligne);
    int **path = getpath(mur, nbligne, nbcol, x1, y1, x2, y2);
    afficheMatriceUTF8(graphe,nbcol,nbligne,x1,y1,x2,y2,path);
    while (program_on)

    {
        int **mur = Creatematrix(graphe, nbcol, nbligne);
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                program_on = SDL_FALSE;

            else if (event.type == SDL_KEYDOWN)
            {
                int walls = mur[posy][posx];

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
                    if (posy < nbligne - 1 && !(walls & BAS))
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
                    if (posx < nbcol - 1 && !(walls & DROIT))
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
        int offset[2]={0,0};

        // Affichage labyrinthe tuiles
        renderertiles = afficheSDL(mur, nbcol, nbligne, renderertiles, wtiles, htiles);
        renderertiles = affichecar(nbcol,nbligne,renderertiles,wtiles,htiles,posx,posy,offset,current_car);
        SDL_RenderPresent(renderertiles);

        // Affichage mur + carré rouge dans fenêtre droite
        rendererdroite = affichedroite(mur, path, nbcol, nbligne,rendererdroite, wdroite, hdroite);
        int cell_width = wdroite / nbcol;
        int cell_height = hdroite / nbligne;

        SDL_Rect rect = {
            .x = posx * cell_width + cell_width / 4,
            .y = posy * cell_height + cell_height / 4,
            .w = cell_width / 2,
            .h = cell_height / 2};
        SDL_SetRenderDrawColor(rendererdroite, 0, 0, 0, 255);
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
    // deplacementsUTF8(graphe, nbcol, nbligne);

    libere_graphe_aretes(graphe);
    libere_graphe_aretes(g);
    libere_matrice(mur, nbligne);

    IMG_Quit();
    SDL_Quit();

    return 0;
}
