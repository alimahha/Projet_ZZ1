#include <stdlib.h>
#include <stdio.h>
#include "graphe_aretes.h"
#include "partition.h"

// Fonction pour générer un graphe avec la deuxième représentation
graphe_aretes *generer_graphe_aretes(int n)
{
    int taille_max = n * (n - 1) / 2; // Nombre max d'arêtes possible (cas où toutes les arêtes sont reliées)
    arete *aretes = malloc(taille_max * sizeof(arete));
    int compteur = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            // 1 chance sur 10 de créer un lien entre deux noeuds
            if (rand() % 10 == 0)
            {
                aretes[compteur].a = i;
                aretes[compteur].b = j;
                compteur++;
            }
        }
    }

    aretes = realloc(aretes, compteur * sizeof(arete)); // On supprime la place mémoire non utilisée
    // on crée le graphe
    graphe_aretes *g = malloc(sizeof(graphe_aretes));
    g->nb_sommets = n;
    g->nb_aretes = compteur;
    g->aretes = aretes;
    return g;
}

// Même fonction que la précédente, mais pour la deuxième représentation
partition *trouver_composantes_aretes(graphe_aretes *g)
{
    partition *part = creer(g->nb_sommets);
    if (!part)
        return NULL;

    for (int i = 0; i < g->nb_aretes; i++)
    {
        fusion(part, g->aretes[i].a, g->aretes[i].b);
    }
    return part;
}

// Même fonction mais pour la deuxième représentation
void genere_graphe_aretes(graphe_aretes *g)
{
    FILE *f = fopen("graph_aretes.dot", "w");
    if (!f)
        return;

    fprintf(f, "graph G {\n");

    // On écrit tous les sommets
    for (int i = 0; i < g->nb_sommets; i++)
    {
        fprintf(f, "%d;\n", i);
    }

    // On écrit les arêtes
    for (int i = 0; i < g->nb_aretes; i++)
    {
        int a = g->aretes[i].a;
        int b = g->aretes[i].b;
        fprintf(f, "%d -- %d;\n", a, b);
    }

    fprintf(f, "}\n");
    fclose(f);
}

void libere_graphe_aretes(graphe_aretes *g)
{
    if (g)
    {
        free(g->aretes);
        free(g);
    }
}

void Fisher_Yates(arete *aretes, int nb_aretes)
{
    for (int i = nb_aretes - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        arete temp = aretes[i];
        aretes[i] = aretes[j];
        aretes[j] = temp;
    }
}

arete *Kruskal(graphe_aretes *g, int *nb_aretes_resultat)
{
    Fisher_Yates(g->aretes, g->nb_aretes);

    printf("\n--- Arêtes après mélange Fisher-Yates ---\n");
    for (int i = 0; i < g->nb_aretes; i++)
    {
        printf("  %d -- %d\n", g->aretes[i].a, g->aretes[i].b);
    }

    partition *part = creer(g->nb_sommets);
    if (!part)
        return NULL;

    arete *resultat = malloc((g->nb_sommets - 1) * sizeof(arete));
    if (!resultat)
    {
        libere_partition(part);
        return NULL;
    }

    int compteur = 0;
    int i = 0;

    while (i < g->nb_aretes && compteur < g->nb_sommets - 1)
    {
        int u = g->aretes[i].a;
        int v = g->aretes[i].b;

        if (pere(part, u) != pere(part, v))
        {
            resultat[compteur++] = g->aretes[i];
            fusion(part, u, v);
        }

        i++;
    }

    libere_partition(part);
    *nb_aretes_resultat = compteur;
    return resultat;
}