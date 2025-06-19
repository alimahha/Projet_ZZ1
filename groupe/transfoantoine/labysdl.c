#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int a;
    int b;
} arete;

typedef struct
{
    int nb_sommets;
    int nb_aretes;
    arete *aretes;
} graphe_aretes;

// MUR DROIT : 8, BAS : 4, HAUT : 2, GAUCHE : 1
int **Creatematrix(graphe_aretes *g, int nbcol, int nbligne)
{
    int **tab = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++)
    {
        tab[i] = malloc(nbcol * sizeof(int));
        for (int j = 0; j < nbcol; j++)
        {
            tab[i][j] = 0;
        }
    }

    // BORDURE GAUCHE ET DROITE
    for (int i = 0; i < nbligne; i++)
    {
        tab[i][0] += 1;
        tab[i][nbcol - 1] += 8;
    }

    // BORDURE HAUT ET BAS
    for (int i = 0; i < nbcol; i++)
    {
        tab[0][i] += 2;
        tab[nbligne - 1][i] += 4;
    }

    for (int i = 0; i < g->nb_aretes; i++)
    {
        if (g->aretes[i].b == g->aretes[i].a + 1)
        {
            // mur vertical
            tab[g->aretes[i].a / nbcol][g->aretes[i].a % nbcol] += 8;
            tab[g->aretes[i].b / nbcol][g->aretes[i].b % nbcol] += 1;
        }
        else
        {
            // mur horizontal
            tab[g->aretes[i].a / nbcol][g->aretes[i].a % nbcol] += 4;
            tab[g->aretes[i].b / nbcol][g->aretes[i].b % nbcol] += 2;
        }
    }

    return tab;
}

void afficheMatriceUTF8(int **matrice, int nbcol, int nbligne)
{
    for (int i = 0; i < nbligne; i++)
    {
        // Ligne du haut (murs hauts)
        for (int j = 0; j < nbcol; j++)
        {
            printf("┌");
            if (matrice[i][j] & 2) // SI LE BIT 2 A EST A 1 ALORS ON A UN MUR HAUT
            {
                printf("───");
            }
            else
            {
                printf("   ");
            }
            printf("┐");
        }
        printf("\n");

        // Ligne du milieu (mur gauche, espace, mur droit)
        for (int j = 0; j < nbcol; j++)
        {
            if (matrice[i][j] & 1) // SI LE BIT DE POIDS FAIBLE EST A EST A 1 ALORS ON A UN GAUCHE
            {
                printf("│");
            }
            else
            {
                printf(" ");
            }

            printf("   ");

            if (matrice[i][j] & 8)
            {
                printf("│");
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");

        // Ligne du bas (murs bas)
        for (int j = 0; j < nbcol; j++)
        {
            printf("└");
            if (matrice[i][j] & 4)
            {
                printf("───");
            }
            else
            {
                printf("   ");
            }
            printf("┘");
        }
        printf("\n");
    }
}

int main()
{
    int nbcol = 3;
    int nbligne = 3;

    graphe_aretes g;
    g.nb_sommets = 9;
    g.nb_aretes = 2;
    g.aretes = malloc(g.nb_aretes * sizeof(arete));
    g.aretes[0].a = 1;
    g.aretes[0].b = 2;
    g.aretes[1].a = 4;
    g.aretes[1].b = 7;

    int **matrice = Creatematrix(&g, nbcol, nbligne);
    afficheMatriceUTF8(matrice, nbcol, nbligne);

    // Libération
    for (int i = 0; i < nbligne; i++)
    {
        free(matrice[i]);
    }
    free(matrice);
    free(g.aretes);

    return 0;
}
