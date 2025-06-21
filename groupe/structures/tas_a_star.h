#ifndef TAS_A_STAR_H
#define TAS_A_STAR_H
#include "tas.h"

typedef struct {
    int *tableau;    // Contient les indices des cases
    int taille;
    int capacite;
} TasMinA;

TasMinA *creer_tasA(int capacite);
void liberer_tasA(TasMinA *tas);
int estVideTasA(TasMinA *t);
int estPleinA(TasMinA *tas);
int inserer_tasA(TasMinA *tas, int valeur, int *fscore);
int extraire_minA(TasMinA *tas, int *fscore);
void afficher_tasA(TasMinA *tas);
void monterA(TasMinA *tas, int i, int *fscore);
void descendreA(TasMinA *tas, int i, int *fscore);

#endif
