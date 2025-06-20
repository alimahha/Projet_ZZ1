#include <stdio.h>
#include <stdlib.h>
#include "tas.h"

int estVideTas(TasMax * t){
    return t->tableau == NULL;
}


TasMax *creer_tas(int capacite) {
    TasMax *tas = malloc(sizeof(TasMax));
    tas->tableau = malloc(capacite * sizeof(int));
    tas->taille = 0;
    tas->capacite = capacite;
    return tas;
}

int estPlein(TasMax *tas) {
    return tas->taille == tas->capacite;
}

void monter(TasMax *tas, int i) {
    while (i > 0 && tas->tableau[PARENT(i)] < tas->tableau[i]) {
        int temp = tas->tableau[i];
        tas->tableau[i] = tas->tableau[PARENT(i)];
        tas->tableau[PARENT(i)] = temp;
        i = PARENT(i);
    }
}

void descendre(TasMax *tas, int i) {
    int max_index = i;

    int gauche = GAUCHE(i);
    if (gauche < tas->taille && tas->tableau[gauche] > tas->tableau[max_index]) {
        max_index = gauche;
    }

    int droite = DROITE(i);
    if (droite < tas->taille && tas->tableau[droite] > tas->tableau[max_index]) {
        max_index = droite;
    }

    if (i != max_index) {
        int temp = tas->tableau[i];
        tas->tableau[i] = tas->tableau[max_index];
        tas->tableau[max_index] = temp;

        descendre(tas, max_index);
    }
}

int extraire_max(TasMax *tas) {
    if (estVideTas(tas)) {
        return -1;
    }

    int max = tas->tableau[0];
    tas->tableau[0] = tas->tableau[tas->taille - 1];
    tas->taille--;
    descendre(tas, 0);

    return max;
}

int inserer_tas(TasMax *tas, int valeur) {
    if (estPlein(tas)) {
        return 1;
    }

    tas->tableau[tas->taille] = valeur; 
    monter(tas, tas->taille);
    tas->taille++;
    return 0;
}

void afficher_tas(TasMax *tas) {
    printf("Tas (taille = %d) :\n", tas->taille);
    for (int i = 0; i < tas->taille; i++) {
        printf("%d ", tas->tableau[i]);
    }
    printf("\n");
}