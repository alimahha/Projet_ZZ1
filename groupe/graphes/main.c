#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#include "partition.h"
#include "graphe_adjacence.h"
#include "graphe_aretes.h"

int main()
{
    srand(time(NULL));

    // Exemple : générer un graphe connexe sur une grille 8x8 pour créer un labyrinthe
    int lignes = 8, colonnes = 8;

    graphe_aretes *grille = genere_graphe_laby(lignes, colonnes);
    if (!grille) {
        fprintf(stderr, "Erreur de génération de la grille.\n");
        return 1;
    }

    // Appliquer Kruskal en place pour obtenir un arbre couvrant
    Kruskal_p(grille, &grille->nb_aretes,0.5);

    // Affichage du labyrinthe généré (graphe connexe sans cycle)
    printf("\n--- Arêtes du labyrinthe (arbre couvrant) ---\n");
    for (int i = 0; i < grille->nb_aretes; i++) {
        printf("  %d -- %d\n", grille->aretes[i].a, grille->aretes[i].b);
    }

    // Générer un fichier .dot pour visualiser si besoin
    genere_graphe_aretes(grille); // À adapter si cette fonction génère un .dot ou autre affichage

    // Libération
    libere_graphe_aretes(grille);

    return 0;
}

