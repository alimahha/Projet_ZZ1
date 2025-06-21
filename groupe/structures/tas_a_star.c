#include <stdio.h>
#include <stdlib.h>
#include "tas_a_star.h"

int estVideTasA(TasMinA *t) {
    return t->taille == 0;
}

int estPleinA(TasMinA *tas) {
    return tas->taille == tas->capacite;
}

TasMinA *creer_tasA(int capacite) {
    TasMinA *tas = malloc(sizeof(TasMinA));
    tas->tableau = malloc(capacite * sizeof(int));
    tas->taille = 0;
    tas->capacite = capacite;
    return tas;
}

void liberer_tasA(TasMinA *tas) {
    if (tas != NULL) {
        free(tas->tableau);
        free(tas);
    }
}

void monterA(TasMinA *tas, int i, int *fscore) {
    while (i > 0 && fscore[tas->tableau[i]] < fscore[tas->tableau[PARENT(i)]]) {
        int tmp = tas->tableau[i];
        tas->tableau[i] = tas->tableau[PARENT(i)];
        tas->tableau[PARENT(i)] = tmp;
        i = PARENT(i);
    }
}

void descendreA(TasMinA *tas, int i, int *fscore) {
    int min_index = i;

    int gauche = LEFT(i);
    if (gauche < tas->taille && fscore[tas->tableau[gauche]] < fscore[tas->tableau[min_index]])
        min_index = gauche;

    int droite = RIGHT(i);
    if (droite < tas->taille && fscore[tas->tableau[droite]] < fscore[tas->tableau[min_index]])
        min_index = droite;

    if (min_index != i) {
        int tmp = tas->tableau[i];
        tas->tableau[i] = tas->tableau[min_index];
        tas->tableau[min_index] = tmp;
        descendreA(tas, min_index, fscore);
    }
}

int inserer_tasA(TasMinA *tas, int valeur, int *fscore) {
    if (estPleinA(tas)) return 1;

    tas->tableau[tas->taille] = valeur;
    monterA(tas, tas->taille, fscore);
    tas->taille++;
    return 0;
}

int extraire_minA(TasMinA *tas, int *fscore) {
    if (estVideTasA(tas)) return -1;

    int min = tas->tableau[0];
    tas->tableau[0] = tas->tableau[tas->taille - 1];
    tas->taille--;
    descendreA(tas, 0, fscore);
    return min;
}

void afficher_tasA(TasMinA *tas) {
    printf("Tas (taille = %d) : ", tas->taille);
    for (int i = 0; i < tas->taille; i++)
        printf("%d ", tas->tableau[i]);
    printf("\n");
}
