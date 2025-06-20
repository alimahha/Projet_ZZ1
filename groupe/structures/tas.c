#include <stdio.h>
#include <stdlib.h>
#include "tas.h" // On suppose que PARENT(i), GAUCHE(i), DROITE(i) sont définis ici

int estVideTas(TasMin *t)
{
    return t->tableau == NULL || t->taille == 0;
}

TasMin *creer_tas(int capacite)
{
    TasMin *tas = malloc(sizeof(TasMin));
    tas->tableau = malloc(capacite * sizeof(int));
    tas->taille = 0;
    tas->capacite = capacite;
    return tas;
}

int estPlein(TasMin *tas)
{
    return tas->taille == tas->capacite;
}

void monter(TasMin *tas, int i)
{
    while (i > 0 && tas->tableau[PARENT(i)] > tas->tableau[i])
    {
        int temp = tas->tableau[i];
        tas->tableau[i] = tas->tableau[PARENT(i)];
        tas->tableau[PARENT(i)] = temp;
        i = PARENT(i);
    }
}

void descendre(TasMin *tas, int i)
{
    int min_index = i;

    int gauche = LEFT(i);
    if (gauche < tas->taille && tas->tableau[gauche] < tas->tableau[min_index])
    {
        min_index = gauche;
    }

    int droite = RIGHT(i);
    if (droite < tas->taille && tas->tableau[droite] < tas->tableau[min_index])
    {
        min_index = droite;
    }

    if (i != min_index)
    {
        int temp = tas->tableau[i];
        tas->tableau[i] = tas->tableau[min_index];
        tas->tableau[min_index] = temp;

        descendre(tas, min_index);
    }
}

int extraire_min(TasMin *tas)
{
    if (estVideTas(tas))
    {
        return -1;
    }

    int min = tas->tableau[0];
    tas->tableau[0] = tas->tableau[tas->taille - 1];
    tas->taille--;
    descendre(tas, 0);

    return min;
}

int inserer_tas(TasMin *tas, int valeur)
{
    if (estPlein(tas))
    {
        return 1;
    }

    tas->tableau[tas->taille] = valeur;
    monter(tas, tas->taille);
    tas->taille++;
    return 0;
}

void afficher_tas(TasMin *tas)
{
    printf("Tas min (taille = %d) :\n", tas->taille);
    for (int i = 0; i < tas->taille; i++)
    {
        printf("%d ", tas->tableau[i]);
    }
    printf("\n");
}

void liberer_tas(TasMin *tas)
{
    if (tas != NULL)
    {
        free(tas->tableau);
        free(tas);
    }
}
