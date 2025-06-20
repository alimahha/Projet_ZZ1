#include "bfs.h"

void affiche(int **t,int nbcol,int nbligne){
    for (int i=0;i<nbligne;i++){
        for (int j=0;j<nbcol;j++){
            printf("%d ",t[i][j]);
        }
        puts("");
    }
}

int main(){
    int nbcol=10,nbligne=10;
    int x1=0;
    int y1=0;
    int x2=9;
    int y2=9;
    graphe_aretes *g=genere_graphe_laby(nbcol,nbligne);
    Kruskal(g, &g->nb_aretes);
    genere_graphe_aretes(g);
    int **mur=Creatematrix(g,nbcol,nbligne);
    int **path=getpath(mur,nbligne,nbcol,x1,y1,x2,y2);
    afficheMatriceUTF8(g,nbcol,nbligne,x1,y1,x2,y2,path);
    affiche(path,nbcol,nbligne);
    return 0;
}