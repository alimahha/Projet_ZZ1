#include "bfs.h"
void bfsrec(int **mur,int **dist,int **visited,int nbcol,int nbligne,file *f){ //Mur est le tableau des murs,dist est le tableau que l'on creer,visited est le tableau qui sait si un noeud a deja ete visité,f file des noeuds a regarder
    if (estVide(f)){
        return;
    }
    int x=defiler(f);
    visited[x/nbcol][x%nbcol]=1;
    int i=x/nbcol;
    int j=x%nbcol;
    if (!(mur[i][j] & 1) && visited[i][j-1]==0){ //si le point n'a pas de mur gauche et donc un passage a gauche
        dist[i][j-1]=dist[i][j]+1;
        enfiler(f,x-1);
    }
    if (!(mur[i][j] & 8) && visited[i][j+1]==0){ //si le point n'a pas de mur droit et donc un passage a droit
        dist[i][j+1]=dist[i][j]+1;
        enfiler(f,x+1);
    }
    if (!(mur[i][j] & 4) && visited[i+1][j]==0){ //si le point n'a pas de mur bas et donc un passage a bas
        dist[i+1][j]=dist[i][j]+1;
        enfiler(f,x+nbcol);
    }
    if (!(mur[i][j] & 2) && visited[i-1][j]==0){ //si le point n'a pas de mur haut et donc un passage a haut
        dist[i-1][j]=dist[i][j]+1;
        enfiler(f,x-nbcol);
    }
    bfsrec(mur,dist,visited,nbcol,nbligne,f);
}

int **createdist(int **mur,int nbligne,int nbcol,int startx,int starty){
    int **dist=malloc(nbcol*sizeof(int *));
    int **visited=malloc(nbligne*sizeof(int *));

    for (int i=0;i<nbligne;i++){
        dist[i]=malloc(nbcol*sizeof(int));
        visited[i]=malloc(nbcol*sizeof(int));
        for(int j=0;j<nbcol;j++){
            dist[i][j]=0;
            visited[i][j]=0;
        }
    }
    file *f=creerFile();
    enfiler(f,startx*nbcol+starty);
    bfs(mur,dist,visited,nbcol,nbligne,f);
    affichematrix(dist,nbcol,nbligne);
    for(int i=0;i<nbligne;i++){
        free(visited[i]);
    }
    free(visited);
    return dist;
}



int **getpath(int **mur,int nbligne,int nbcol,int x1,int y1,int x2,int y2){
    int **dist=createdist(mur,nbligne,nbcol,x1,y1);
    int **path=malloc(nbligne*sizeof(int*));
    for (int i=0;i<nbligne;i++){
        path[i]=malloc(nbcol*sizeof(int));
        for (int j=0;j<nbcol;j++){
            path[i][j]=0;
        }
    }
    while(dist[x2][y2]!=0){
        path[x2][y2]=1;
        if()// Quel est le plus petit voisin de dist[x2][y2]? 
    }
    for(int i=0;i<nbligne;i++){
        free(dist[i]);
    }
    free(dist);
    return path;
}