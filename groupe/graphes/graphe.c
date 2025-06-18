#include <stdlib.h>
#include <stdio.h>
#include <time.h>

typedef struct {
    int *parent;
    int *hauteur;
    int n;
} Partition;

Partition *creer(int n) {
    Partition *p = malloc(sizeof(Partition));
    p->n = n;
    p->parent = malloc(n * sizeof(int));
    p->hauteur = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        p->parent[i] = i;
        p->hauteur[i] = 0;
    }
    return p;
}

int recuperer_classe(Partition *p, int x) {
    if (p->parent[x] != x)
        p->parent[x] = recuperer_classe(p, p->parent[x]);
    return p->parent[x];
}

void fusion(Partition *p, int x, int y) {
    if (x < 0 || x >= p->n || y < 0 || y >= p->n) return;
    
    int racine_x = recuperer_classe(p, x);
    int racine_y = recuperer_classe(p, y);
    
    if (racine_x == racine_y) return;
    
    if (p->hauteur[racine_x] < p->hauteur[racine_y]) {
        p->parent[racine_x] = racine_y;
    } else if (p->hauteur[racine_x] > p->hauteur[racine_y]) {
        p->parent[racine_y] = racine_x;
    } else {
        p->parent[racine_y] = racine_x;
        p->hauteur[racine_x]++;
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

Partition *trouver_composantes_connexes(int **mat, int n) {
    Partition *p = creer(n);
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (mat[i][j])
                fusion(p, i, j);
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

void genere_graphe_avec_composantes(Partition *p, int n) {
    FILE *f = fopen("graph_composantes.dot", "w");
    if (!f) return;
    fprintf(f, "digraph G {\n");
    for (int i = 0; i < n; i++)
        fprintf(f, "%d;\n", i);
    for (int i = 0; i < n; i++)
            fprintf(f, "%d -> %d;\n", i, p->parent[i]);
    fprintf(f, "}\n");
    fclose(f);
}

void libere_matrice(int **mat, int n) {
    for (int i = 0; i < n; i++)
        free(mat[i]);
    free(mat);
}

void detruire_partition(Partition *p) {
    free(p->parent);
    free(p->hauteur);
    free(p);
}

int main() {
    int n = 15;
    int **mat = matrice_adjacence(n);
    Partition *comp = trouver_composantes_connexes(mat, n);
    genere_graphe(mat, n);
    genere_graphe_avec_composantes(comp, n);
    libere_matrice(mat, n);
    detruire_partition(comp);
    return 0;
}
