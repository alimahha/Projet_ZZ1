#ifndef TAS_H
#define TAS_H

#define PARENT(i) ((i - 1) / 2)
#define GAUCHE(i) (2 * i + 1)
#define DROITE(i) (2 * i + 2)

typedef struct
{
    int *tableau;
    int taille;
    int capacite;
} TasMax;
int estVideTas(TasMax * t);
TasMax *creer_tas(int capacite);
int estPlein(TasMax *tas);
void monter(TasMax *tas, int i);
void descendre(TasMax *tas, int i);
int extraire_max(TasMax *tas);
int inserer_tas(TasMax *tas, int valeur);
void afficher_tas(TasMax *tas);
#endif