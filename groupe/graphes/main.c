#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#include "partition.h"
#include "graphe_adjacence.h"
#include "graphe_aretes.h"
#include "affichage.h"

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
    {
        printf("  %d -- %d\n", g->aretes[i].a, g->aretes[i].b);
    }

    int nb_res = 0;
    arete *arbre_couvrant = Kruskal(g, &nb_res);

    

    printf("\n--- Arêtes de l’arbre (ou forêt) couvrant résultant de Kruskal ---\n");
    for (int i = 0; i < nb_res; i++)
    {
        printf("  %d -- %d\n", arbre_couvrant[i].a, arbre_couvrant[i].b);
    }

    int x = 7;
    int y = 7;
    graphe_aretes *graphe = genere_graphe_laby(x, y);
    

    arete *ac_laby = Kruskal(graphe, &graphe->nb_aretes);

    free(graphe->aretes);
    graphe->aretes = ac_laby;

    genere_graphe_aretes(graphe);

    SDL_Window *windowtiles = SDL_CreateWindow("labyrinthe_tuiles", 100, 100, 500, 500, 0);
    SDL_Renderer *renderertiles = SDL_CreateRenderer(windowtiles, -1, SDL_RENDERER_ACCELERATED);

    SDL_Window *windowdroite = SDL_CreateWindow("labyrinthe_droites", 650, 100, 500, 500, 0);
    SDL_Renderer *rendererdroite = SDL_CreateRenderer(windowdroite, -1, SDL_RENDERER_ACCELERATED);

    afficheMatriceUTF8(graphe, x, y);

    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;

    while (program_on)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                program_on = SDL_FALSE;
        }

        int wtiles, htiles, wdroite, hdroite;
        SDL_GetWindowSize(windowtiles, &wtiles, &htiles);
        SDL_GetWindowSize(windowdroite, &wdroite, &hdroite);

        renderertiles = afficheSDL(graphe, x, y, renderertiles, wtiles, htiles);
        rendererdroite = affichedroite(graphe, x, y, rendererdroite, wdroite, hdroite);

        SDL_RenderPresent(renderertiles);
        SDL_RenderPresent(rendererdroite);

        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderertiles);
    SDL_DestroyWindow(windowtiles);
    SDL_DestroyRenderer(rendererdroite);
    SDL_DestroyWindow(windowdroite);

    libere_graphe_aretes(graphe);
    free(arbre_couvrant);
    libere_graphe_aretes(g);

    IMG_Quit();
    SDL_Quit();

    return 0;
}

