#include <stdio.h>
#include <stdlib.h>
#include "tas.h"

int estVide(TasMax * t){
    return t->tableau == NULL;
}

Noeud creer_noeud(int cle) {
    Noeud n;
    n.cle = cle;
    return n;
}


TasMax *creer_tas(int capacite) {
    TasMax *tas = malloc(sizeof(TasMax));
    tas->tableau = malloc(capacite * sizeof(Noeud));
    tas->taille = 0;
    tas->capacite = capacite;
    return tas;
}


int est_plein(TasMax *tas) {
    return tas->taille == tas->capacite;
}
