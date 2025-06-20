#ifndef BFS
#define BFS
#include "../structures/file.h"
#include "../graphes/graphe_aretes.h"
#include "../graphes/affichage.h"
void bfsrec(int **mur,int **dist,int **visited,int nbcol,int nbligne,file *f);
int **createdist(int **mur,int nbligne,int nbcol,int startx,int starty);
int **getpath(int **mur, int nbligne, int nbcol, int x1, int y1, int x2, int y2);
#endif 