#include <stdlib.h>
#include <stdio.h>
#include "graphe_adjacence.h"
#include "partition.h"

// Fonction pour créer la matrice d'adjacence
int **matrice_adjacence(int n) {
    int **mat = malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        mat[i] = malloc(n * sizeof(int));
        for (int j = 0; j < n; j++) {
            if (i == j)
                mat[i][j] = 0;
            else if (j < i)
                // utilisation de la symétrie
                mat[i][j] = mat[j][i];
            else
                mat[i][j] = rand() % 10 == 0 ? 1 : 0; // Chance d'avoir un 1 de 10%
        }
    }
    return mat;
}

// Fonction pour fusionner les noeuds en classes
partition* trouver_composantes_adjacence(int **mat, int n) {
    partition* part = creer(n);
    if (!part) return NULL;
    
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++)
            if (mat[i][j]) {
                fusion(part, i, j); // S'il y a un lien, alors on fusionne
            }
    return part;
}


// Fonction permettant de représenter la matrice d'adjacence en format dot
void genere_graphe_adjacence(int **mat, int n) {
    FILE *f = fopen("graph.dot", "w");
    if (!f) return;
    fprintf(f, "graph G {\n");
    // On commence par afficher tous les noeuds pour ne pas oublier ceux qui sont isolés
    for (int i = 0; i < n; i++)
        fprintf(f, "%d;\n", i);
    // on parcourt la matrice d'adjacence et on affiche les liens
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++)
            if (mat[i][j])
                fprintf(f, "%d -- %d;\n", i, j);
    fprintf(f, "}\n");
    fclose(f);
}


// Fonctions de libération de la mémoire
void libere_matrice(int **mat, int n) {
    for (int i = 0; i < n; i++)
        free(mat[i]);
    free(mat);
}
