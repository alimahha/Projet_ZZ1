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
    int nbcol=5,nbligne=5;
    int x1=0;
    int y1=0;
    int x2=4;
    int y2=4;
    graphe_aretes *g=genere_graphe_laby(nbcol,nbligne);
    Kruskal(g, &g->nb_aretes);
    genere_graphe_aretes(g);
    afficheMatriceUTF8(g,nbcol,nbligne,0,0);
    int **mur=Creatematrix(g,nbcol,nbligne);
    afficheMatriceUTF8(g,nbcol,nbligne,0,0);
    int **path=getpath(mur,nbligne,nbcol,x1,y1,x2,y2);
    afficheMatriceUTF8(g,nbcol,nbligne,0,0);
    afficheMatrice(g,nbcol,nbligne);
    affiche(path,nbcol,nbligne);
    return 0;
}