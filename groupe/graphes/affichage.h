#ifndef AFFICHAGE
#define AFFICHAGE

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "graphe_aretes.h"
#include "../jeu/jeu.h"
// Définition des directions (murs)
#define HAUT 2
#define BAS 4
#define DROIT 8
#define GAUCHE 1
#define ROUTE 0
#define HERBE 16
#define EAU 32

// Fonctions
int **Creatematrix(graphe_aretes *g, int nbcol, int nbligne);
void afficheMatrice(graphe_aretes *g, int nbcol, int nbligne);
void afficheMatriceUTF8(int **matrice, int nbcol, int nbligne, int playerx, int playery,int botx1,int boty1,int botx2,int boty2,int bankx1,int banky1,int bankx2,int banky2,int basex1,int basey1,int basex2,int basey2);
void affichemat(int **matrice, int nbligne, int nbcol);
SDL_Rect *getrect(void);

SDL_Renderer *affichecar(int nbcol, int nbligne, SDL_Renderer *renderer, int w, int h, int car_x, int car_y, int offset[2], SDL_Texture *current_car);
SDL_Renderer *afficheSDL(int **tab, int nbcol, int nbligne, SDL_Renderer *renderer, int w, int h);
SDL_Renderer *affichedroite(int **tab,int **dist, int nbcol, int nbligne, SDL_Renderer *renderer, int w, int h);
void ajouterPoidsTerrain(int **mur, int nbligne, int nbcol);
void drawline(SDL_Renderer *renderer, int x1, int y1, int x2, int y2, int thickness);
SDL_Renderer *affichedroiteDijkstra(graphe_aretes *g, int nbcol, int nbligne, SDL_Renderer *renderer, int w, int h,
                             int startx, int starty, int endx, int endy, int **path);
void affiche_matrice(int **matrice, int nbligne, int nbcol);
SDL_Renderer *torche(car *mycar, int dist, SDL_Renderer *renderer, int nbligne, int nbcol, int widthrenderer, int heightrenderer);
#endif 
