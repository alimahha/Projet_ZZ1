#ifndef DFS_ADAPTE_H
#define DFS_ADAPTE_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <SDL2/SDL.h>
#include "algo.h"  // Vos autres headers existants
#include "../parcoursgraphe/Djikstra.h"

// Fonction pour trouver le noeud non visité le plus proche dans O
int trouver_plus_proche_dans_O(int **mur_connu, int **O, int **visite,
                               int pos_x, int pos_y, int nbligne, int nbcol,
                               int *proche_x, int *proche_y);

// Fonction pour se déplacer d'un pas vers une case cible
int se_deplacer_un_pas_vers_cible(int **mur_reel, int **mur_connu, int **compteur_traversees,
                                  int *pos_x, int *pos_y, int cible_x, int cible_y,
                                  int nbligne, int nbcol);

// Fonction principale du DFS adapté
int dfs_adapte_exploration(int **mur_reel, int **mur_connu, int **visite, 
                          int **compteur_traversees, int **O,
                          int nbligne, int nbcol, int x_dest, int y_dest,
                          int *pos_x, int *pos_y, SDL_Renderer *renderer);

// Fonction d'affichage avec compteur de traversées
void afficher_exploration_avec_compteur(int **mur_connu, int **visite, int **compteur_traversees,
                                       int nbligne, int nbcol, int x_start, int y_start,
                                       int x_dest, int y_dest, int pos_x, int pos_y,
                                       SDL_Renderer *renderer);

#endif // DFS_ADAPTE_H