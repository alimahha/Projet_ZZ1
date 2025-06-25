#ifndef ALGO2_H
#define ALGO2_H

#include "algo.h"
#include "../structures/abr.h"

int coords_to_key(int x, int y, int nbcol);
void key_to_coords(int key, int nbcol, int *x, int *y);

int est_dans_O(struct bst *O, int x, int y, int nbcol);

void parcourir_O_helper(struct bst *node, int **dist, int nbcol, int nbligne,
                        int *min_dist, int *proche_x, int *proche_y, int *trouve);

int trouver_plus_proche_dans_O_abr(int **mur_connu, struct bst *O,
                                   int pos_x, int pos_y, int nbligne, int nbcol,
                                   int *proche_x, int *proche_y);

int se_deplacer_un_pas_vers_cible(int **mur_reel, int **mur_connu, int **compteur_traversees,
                                  int *pos_x, int *pos_y, int cible_x, int cible_y,
                                  int nbligne, int nbcol);

int dfs_adapte_exploration_abr(int **mur_reel, int **mur_connu, int **visite, int **compteur_traversees,
                               struct bst **O, int nbligne, int nbcol, int x_dest, int y_dest,
                               int *pos_x, int *pos_y, SDL_Renderer *renderer);

void afficher_exploration_avec_compteur(int **mur_connu, int **visite, int **compteur_traversees,
                                        int nbligne, int nbcol, int x_start, int y_start,
                                        int x_dest, int y_dest, int pos_x, int pos_y,
                                        SDL_Renderer *renderer);
int effectuer_mouvement_voiture(int **mur_reel, int **mur_connu, int **visite,
                                int **compteur_traversees, struct bst **O,
                                int nbligne, int nbcol, int x_dest, int y_dest,
                                int *pos_x, int *pos_y);
#endif