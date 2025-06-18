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

int main(){
    int ** mat = matrice_adjacence(5);
    afficher_matrice(mat,5);
    return 0;
}