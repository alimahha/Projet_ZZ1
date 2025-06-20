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

#endif