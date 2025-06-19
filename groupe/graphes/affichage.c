#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define HAUT 2
#define BAS 4
#define DROIT 8
#define GAUCHE 1
typedef struct
{
    int a;
    int b;
} arete;

typedef struct
{
    int nb_sommets;
    int nb_aretes;
    arete *aretes;
} graphe_aretes;

// PASSAGE DROIT : 8, BAS : 4, HAUT : 2, GAUCHE : 1
int **Creatematrix(graphe_aretes *g, int nbcol, int nbligne)
{
    int **tab = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++)
    {
        tab[i] = malloc(nbcol * sizeof(int));
        for (int j = 0; j < nbcol; j++)
        {
            tab[i][j] = 15;
        }
    }

    for (int i = 0; i < g->nb_aretes; i++)
    {
        if (g->aretes[i].b == g->aretes[i].a + 1)
        {
            // mur vertical
            tab[g->aretes[i].a / nbcol][g->aretes[i].a % nbcol] -= 8;
            tab[g->aretes[i].b / nbcol][g->aretes[i].b % nbcol] -= 1;
        }
        else
        {
            // mur horizontal
            tab[g->aretes[i].a / nbcol][g->aretes[i].a % nbcol] -= 4;
            tab[g->aretes[i].b / nbcol][g->aretes[i].b % nbcol] -= 2;
        }
    }

    return tab;
}

void afficheMatrice(graphe_aretes *g, int nbcol, int nbligne)
{
    printf("Matrice des murs :\n");
    int **matrice = Creatematrix(g, nbcol, nbligne);
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            printf("%2d ", matrice[i][j]);
        }
        printf("\n");
    }
}

void afficheMatriceUTF8(graphe_aretes *g, int nbcol, int nbligne)
{
    int **matrice = Creatematrix(g, nbcol, nbligne);
    for (int i = 0; i < nbligne; i++)
    {
        // Ligne du haut (murs hauts)
        for (int j = 0; j < nbcol; j++)
        {
            printf("┌");
            if (matrice[i][j] & HAUT) // SI LE BIT 2 A EST A 1 ALORS ON A UN MUR HAUT
            {
                printf("───");
            }
            else
            {
                printf("   ");
            }
            printf("┐");
        }
        printf("\n");

        // Ligne du milieu (mur gauche, espace, mur droit)
        for (int j = 0; j < nbcol; j++)
        {
            if (matrice[i][j] & GAUCHE) // SI LE BIT DE POIDS FAIBLE EST A EST A 1 ALORS ON A UN GAUCHE
            {
                printf("│");
            }
            else
            {
                printf(" ");
            }

            printf("   ");

            if (matrice[i][j] & DROIT)
            {
                printf("│");
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");

        // Ligne du bas (murs bas)
        for (int j = 0; j < nbcol; j++)
        {
            printf("└");
            if (matrice[i][j] & BAS)
            {
                printf("───");
            }
            else
            {
                printf("   ");
            }
            printf("┘");
        }
        printf("\n");
    }
}

SDL_Rect *getrect()
{
    SDL_Rect *r;
    r = malloc(16 * sizeof(SDL_Rect));
    r[0] = (SDL_Rect){34, 136, 16, 16};
    r[1] = (SDL_Rect){17, 136, 16, 16};
    r[2] = (SDL_Rect){34, 119, 16, 16};
    r[3] = (SDL_Rect){17, 119, 16, 16};
    r[4] = (SDL_Rect){34, 153, 16, 16};
    r[5] = (SDL_Rect){17, 153, 16, 16};
    r[6] = (SDL_Rect){34, 102, 16, 16};
    r[7] = (SDL_Rect){17, 102, 16, 16};
    r[8] = (SDL_Rect){51, 136, 16, 16};
    r[9] = (SDL_Rect){0, 136, 16, 16};
    r[10] = (SDL_Rect){51, 119, 16, 16};
    r[11] = (SDL_Rect){0, 119, 16, 16};
    r[12] = (SDL_Rect){51, 153, 16, 16};
    r[13] = (SDL_Rect){0, 153, 16, 16};
    r[14] = (SDL_Rect){51, 102, 16, 16};
    r[15] = (SDL_Rect){0, 102, 16, 16};
    return r;
}

void afficheSDL(graphe_aretes *g, int nbligne, int nbcol)
{
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);
    srand(time(NULL));

    SDL_DisplayMode dm;
    SDL_GetCurrentDisplayMode(0, &dm);
    printf("Résolution écran : %d x %d\n", dm.w, dm.h);

    int **tab = Creatematrix(g, nbcol, nbligne);
    SDL_Window *window = SDL_CreateWindow("labyrinthe", 100, 100, 1000, 1000, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    SDL_Texture *map = IMG_LoadTexture(renderer, "tilemap.png");
    SDL_Rect *tabrect = getrect();
    int between = 1000 / nbcol;
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            SDL_Rect dest = (SDL_Rect){j * between, i * between, between, between};
            SDL_RenderCopy(renderer, map, &tabrect[tab[i][j]], &dest);
        }
    }
    SDL_RenderPresent(renderer);
    SDL_Delay(8000);
}

void affichedroite(graphe_aretes *g, int nbcol, int nbligne)
{
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);
    srand(time(NULL));
    int **tab = Creatematrix(g, nbcol, nbligne);
    SDL_Window *window = SDL_CreateWindow("labyrinthe", 100, 100, 1000, 1000, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    int between = 1000 / nbcol;
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            if (tab[i][j] & GAUCHE)
            { // GAUCHE = 1
                SDL_RenderDrawLine(renderer, j * between, i * between, j * between, (i + 1) * between);
            }
            if (tab[i][j] & HAUT)
            { // HAUT = 2
                SDL_RenderDrawLine(renderer, j * between, i * between, (j + 1) * between, i * between);
            }
            if (tab[i][j] & BAS)
            { // BAS = 4
                SDL_RenderDrawLine(renderer, j * between, (i + 1) * between, (j + 1) * between, (i + 1) * between);
            }
            if (tab[i][j] & DROIT)
            { // DROIT = 8
                SDL_RenderDrawLine(renderer, (j + 1) * between, i * between, (j + 1) * between, (i + 1) * between);
            }
        }
    }
    SDL_RenderPresent(renderer);
    SDL_Delay(8000);
}
