#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "graphe_aretes.h"
// Directions (utilisées comme bits dans la matrice)
#define GAUCHE 1
#define HAUT 2
#define BAS 4
#define DROIT 8
// Fonctions
int **Creatematrix(graphe_aretes *g, int nbcol, int nbligne);
void afficheMatrice(graphe_aretes *g, int nbcol, int nbligne);
void afficheMatriceUTF8(graphe_aretes *g, int nbcol, int nbligne);
SDL_Rect *getrect(void);
SDL_Renderer* afficheSDL(graphe_aretes *g, int nbligne, int nbcol,SDL_Renderer *renderer,int w,int h);
SDL_Renderer* affichedroite(graphe_aretes *g, int nbcol, int nbligne,SDL_Renderer *renderer,int w, int h);

#endif // LABYRINTHE_H
