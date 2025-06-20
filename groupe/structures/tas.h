
#ifndef TAS_H
#define TAS_H

#define PARENT(i) (((i) - 1) / 2)
#define LEFT(i) (2 * (i) + 1)
#define RIGHT(i) (2 * (i) + 2)

typedef struct
{
    int *tableau;
    int taille;
    int capacite;
} TasMin;

int estVideTas(TasMin *t);
TasMin *creer_tas(int capacite);
int estPlein(TasMin *tas);
void monter(TasMin *tas, int i);
void descendre(TasMin *tas, int i);
int extraire_min(TasMin *tas);
int inserer_tas(TasMin *tas, int valeur);
void afficher_tas(TasMin *tas);
void liberer_tas(TasMin *tas);

#endif
