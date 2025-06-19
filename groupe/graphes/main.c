#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#include "partition.h"
#include "graphe_adjacence.h"
#include "graphe_aretes.h"

// Pas besoin de redéclarer Kruskal ici : elle est déclarée dans graphe_aretes.h

int main() {
    srand(time(NULL));
    int n = 15;

    // 1. Graphe sous forme de matrice d'adjacence
    int **mat = matrice_adjacence(n);
    partition* part = trouver_composantes_adjacence(mat, n);

    if (part) {
        genere_graphe_adjacence(mat, n);
        genere_graphe_avec_composantes(part, n, "g1.dot");        
        libere_partition(part);
    }

    libere_matrice(mat, n);

    // 2. Graphe sous forme de liste d’arêtes
    graphe_aretes* g = generer_graphe_aretes(n);
    if (!g) {
        fprintf(stderr, "Erreur de génération du graphe.\n");
        return 1;
    }

    genere_graphe_aretes(g);  // .dot

    // Affichage des arêtes du graphe initial
    printf("\n--- Arêtes du graphe initial ---\n");
    for (int i = 0; i < g->nb_aretes; i++) {
        printf("  %d -- %d\n", g->aretes[i].a, g->aretes[i].b);
    }

    partition* part2 = trouver_composantes_aretes(g);
    if (part2) {
        genere_graphe_avec_composantes(part2, n, "g2.dot");
        libere_partition(part2);
    }

    // 3. Application de Kruskal
    partition *foret_part = NULL;
    int nb_res;
    arete* arbre_couvrant = Kruskal(g, &nb_res, &foret_part);

    if (!arbre_couvrant || !foret_part) {
        fprintf(stderr, "Erreur dans Kruskal.\n");
        libere_graphe_aretes(g);
        return 1;
    }

    printf("\n--- Arêtes de la forêt couvrante (résultat de Kruskal) ---\n");
    for (int i = 0; i < nb_res; i++) {
        printf("  %d -- %d\n", arbre_couvrant[i].a, arbre_couvrant[i].b);
    }

    // 4. Afficher les composantes connexes (arbres de la forêt)
    int *representants = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        representants[i] = pere(foret_part, i);
    }

    printf("\n--- Sommets regroupés par composante connexe (arbres de la forêt) ---\n");
    for (int racine = 0; racine < n; racine++) {
        int vide = 1;
        for (int i = 0; i < n; i++) {
            if (representants[i] == racine) {
                if (vide) {
                    printf("Arbre avec racine %d : ", racine);
                    vide = 0;
                }
                printf("%d ", i);
            }
        }
        if (!vide) printf("\n");
    }

    // Nettoyage
    free(representants);
    libere_partition(foret_part);
    free(arbre_couvrant);
    libere_graphe_aretes(g);

    return 0;
}
