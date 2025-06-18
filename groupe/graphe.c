#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int **matrice_adjacence(int n) {
    srand(time(NULL));
    int **mat = malloc(n * sizeof(int *));
    if (!mat) return NULL;

    for (int i = 0; i < n; i++) {
        mat[i] = malloc(n * sizeof(int));
        if (!mat[i]) {
            for (int j = 0; j < i; j++) {
                free(mat[j]);
            }
            free(mat);
            return NULL;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                mat[i][j] = 0;
            } else if (j < i) {
                mat[i][j] = mat[j][i];
            } else {
                int r = rand() % 2;
                mat[i][j] = r;
            }
        }
    }

    return mat;
}

void afficher_matrice(int **mat, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

void genere_graphe(int ** mat, int n){
    FILE * fichier = fopen("graph.dot","w");
    if (!fichier){
        perror("Erreur lors de l'ouverture du fichier");
        return;
    }
    fprintf(fichier,"graph G{\n");
    for (int i=0; i < n; i++){
        int verif=0;
        for (int j=0; j < i; j++){
            if(mat[i][j]){
                fprintf(fichier,"%d -- %d;\n",i,j);
                verif = 1;
            }
            if (!verif){
                fprintf(fichier,"%d;\n",i);
            }
        }
    }
    fprintf(fichier,"}");
    fclose(fichier);
}

void libere_matrice(int ** mat, int n){
    for (int i = 0; i < n; i++){
        free(mat[i]);
    }
    free(mat);
}

int main(){
    int ** mat = matrice_adjacence(5);
    afficher_matrice(mat,5);
    genere_graphe(mat,5);
    libere_matrice(mat,5);
    return 0;
}