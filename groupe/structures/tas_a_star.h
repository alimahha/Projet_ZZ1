#ifndef TAS_A_STAR_H
#define TAS_A_STAR_H

typedef struct {
    int *tableau;    // Contient les indices des cases
    int taille;
    int capacite;
} TasMin;

#define PARENT(i) ((i - 1) / 2)
#define LEFT(i)   (2 * i + 1)
#define RIGHT(i)  (2 * i + 2)

TasMin *creer_tas(int capacite);
void liberer_tas(TasMin *tas);
int estVideTas(TasMin *t);
int estPlein(TasMin *tas);
int inserer_tas(TasMin *tas, int valeur, int *fscore);
int extraire_min(TasMin *tas, int *fscore);
void afficher_tas(TasMin *tas);
void monter(TasMin *tas, int i, int *fscore);
void descendre(TasMin *tas, int i, int *fscore);

#endif
