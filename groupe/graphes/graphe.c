#include <stdlib.h>
#include <stdio.h>
#include <time.h>


int* creer(int n) {
    int* pere = malloc(n*sizeof(int));
    if (!pere){
        return NULL;
    }
    for (int i = 0; i < n; i++) {
        pere[i] = i;
    }
    return pere;
}

int pere(int *p, int x) {
    if (p[x] != x)
        p[x] = pere(p, p[x]);
    return p[x];
}

int hauteur(int* parent, int x) {
    if (parent[x] == x){
        return 0;
    }
    return 1 + hauteur(parent, parent[x]);
}

void fusion(int *p, int x, int y) {
    int racine_x = pere(p, x);
    int racine_y = pere(p, y);
    
    if (racine_x == racine_y) return;
    
    if (hauteur(p,racine_x) > hauteur(p,racine_y)) {
        p[racine_y] = racine_x;
    }else{
        p[racine_x] = racine_y;
    }
}

int **matrice_adjacence(int n) {
    srand(time(NULL));
    int **mat = malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        mat[i] = malloc(n * sizeof(int));
        for (int j = 0; j < n; j++) {
            if (i == j)
                mat[i][j] = 0;
            else if (j < i)
                mat[i][j] = mat[j][i];
            else
                mat[i][j] = rand() % 10 == 0 ? 1 : 0;
        }
    }
    return mat;
}


int *trouver_composantes_connexes(int **mat, int n) {
    int *p = creer(n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++)
            if (mat[i][j]){
                printf("%d-%d\n",i,j);
                fusion(p, i, j);
            }
    return p;
}

void genere_graphe(int **mat, int n) {
    FILE *f = fopen("graph.dot", "w");
    if (!f) return;
    fprintf(f, "graph G {\n");
    for (int i = 0; i < n; i++)
        fprintf(f, "%d;\n", i);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++)
            if (mat[i][j])
                fprintf(f, "%d -- %d;\n", i, j);
    fprintf(f, "}\n");
    fclose(f);
}

void genere_graphe_avec_composantes(int *p, int n) {
    FILE *f = fopen("graph_composantes.dot", "w");
    if (!f) return;
    fprintf(f, "digraph G {\n");
    for (int i = 0; i < n; i++)
        fprintf(f,
         "%d;\n", i);
    for (int i = 0; i < n; i++)
            fprintf(f, "%d -> %d;\n", i, p[i]);
    fprintf(f, "}\n");
    fclose(f);
}

void libere_matrice(int **mat, int n) {
    for (int i = 0; i < n; i++)
        free(mat[i]);
    free(mat);
}

int main() {
    int n = 15;
    int **mat = matrice_adjacence(n);
    int *comp = trouver_composantes_connexes(mat, n);
    genere_graphe(mat, n);
    genere_graphe_avec_composantes(comp, n);
    libere_matrice(mat, n);
    free(comp);
    return 0;
}
