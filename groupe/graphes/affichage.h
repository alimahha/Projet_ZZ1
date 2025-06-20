#ifndef AFFICHAGE
#define AFFICHAGE

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>

// Définition des directions (murs)
#define HAUT 2
#define BAS 4
#define DROIT 8
#define GAUCHE 1

// Structure pour représenter une arête
typedef struct
{
    int a;
    int b;
} arete;

// Structure pour représenter un graphe sous forme de liste d’arêtes
typedef struct
{
    int nb_sommets;
    int nb_aretes;
    arete *aretes;
} graphe_aretes;

// Fonctions
int **Creatematrix(graphe_aretes *g, int nbcol, int nbligne);
void afficheMatrice(graphe_aretes *g, int nbcol, int nbligne);
void afficheMatriceUTF8(graphe_aretes *g, int nbcol, int nbligne);

SDL_Rect *getrect(void);

SDL_Renderer *afficheSDL(graphe_aretes *g, int nbcol, int nbligne, SDL_Renderer *renderer, int w, int h);
SDL_Renderer *affichedroite(graphe_aretes *g, int nbcol, int nbligne, SDL_Renderer *renderer, int w, int h);

#endif 
