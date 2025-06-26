#ifndef ALGO_H
#define ALGO_H

#define LARGEUR_FENETRE 600
#define HAUTEUR_FENETRE 600

#include "../parcoursgraphe/Djikstra.h"

// Extern declarations (not definitions)
extern int **chemin_precedent;
extern int **chemin_actuel;
extern int **chemin_optimal;
extern int taille_chemin_precedent;
extern int taille_chemin_actuel;
extern int chemin_optimal_trouve;

// Function declarations
int **chemin_dijkstra2(int **mur, int nbligne, int nbcol, int x1, int y1, int x2, int y2);
void copier_terrains(int **mur_source, int **mur_dest, int nbligne, int nbcol);
void afficher_exploration_avec_optimal(int **mur_connu, int **visite, int nbligne, int nbcol,
                                       int x_start, int y_start, int x_dest, int y_dest,
                                       int pos_x, int pos_y, SDL_Renderer *renderer);
int explorer_pour_chemin_optimal(int **mur_reel, int **mur_connu, int **visite,
                                 int nbligne, int nbcol, int x_dest, int y_dest,
                                 int *pos_x, int *pos_y);
int explorer_une_iteration(int **mur_reel, int **mur_connu, int **visite,
                           int nbligne, int nbcol, int x_dest, int y_dest,
                           car *mycar);
int chemins_identiques(int **chemin1, int taille1, int **chemin2, int taille2);
void copier_chemin(int **source, int taille_source, int ***destination, int *taille_dest);
void enregistrer_chemin_suivi(int **mur_reel, int **mur_connu, int nbligne, int nbcol,
                              int x_start, int y_start, int x_dest, int y_dest);

#endif