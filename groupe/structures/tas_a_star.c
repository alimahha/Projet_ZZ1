#include <stdio.h>
#include <stdlib.h>
#include "tas_a_star.h"

int estVideTas(TasMin *t) {
    return t->taille == 0;
}

int estPlein(TasMin *tas) {
    return tas->taille == tas->capacite;
}

TasMin *creer_tas(int capacite) {
    TasMin *tas = malloc(sizeof(TasMin));
    tas->tableau = malloc(capacite * sizeof(int));
    tas->taille = 0;
    tas->capacite = capacite;
    return tas;
}

void liberer_tas(TasMin *tas) {
    if (tas != NULL) {
        free(tas->tableau);
        free(tas);
    }
}

void monter(TasMin *tas, int i, int *fscore) {
    while (i > 0 && fscore[tas->tableau[i]] < fscore[tas->tableau[PARENT(i)]]) {
        int tmp = tas->tableau[i];
        tas->tableau[i] = tas->tableau[PARENT(i)];
        tas->tableau[PARENT(i)] = tmp;
        i = PARENT(i);
    }
}

void descendre(TasMin *tas, int i, int *fscore) {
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
        descendre(tas, min_index, fscore);
    }
}

int inserer_tas(TasMin *tas, int valeur, int *fscore) {
    if (estPlein(tas)) return 1;

    tas->tableau[tas->taille] = valeur;
    monter(tas, tas->taille, fscore);
    tas->taille++;
    return 0;
}

int extraire_min(TasMin *tas, int *fscore) {
    if (estVideTas(tas)) return -1;

    int min = tas->tableau[0];
    tas->tableau[0] = tas->tableau[tas->taille - 1];
    tas->taille--;
    descendre(tas, 0, fscore);
    return min;
}

void afficher_tas(TasMin *tas) {
    printf("Tas (taille = %d) : ", tas->taille);
    for (int i = 0; i < tas->taille; i++)
        printf("%d ", tas->tableau[i]);
    printf("\n");
}
