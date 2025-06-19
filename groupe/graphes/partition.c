#include "partition.h"
#include <stdlib.h>
#include <stdio.h>

// Fonction permettant de créer une partition
partition* creer(int n) {
    partition* part = malloc(sizeof(partition));
    if (!part) return NULL;
    
    part->parent = malloc(n * sizeof(int));
    part->hauteur = malloc(n * sizeof(int));
    
    if (!part->parent || !part->hauteur) {
        free(part->parent);
        free(part->hauteur);
        free(part);
        return NULL;
    }
    
    // Au départ, on considère que chaque noeud est parent de lui même et a une hauteur nulle
    for (int i = 0; i < n; i++) {
        part->parent[i] = i;
        part->hauteur[i] = 0;
    }
    return part;
}

// Fonction pour récupérer le père d'un noeud passé en paramètre
int pere(partition* part, int x) {
    if (part->parent[x] != x)
        part->parent[x] = pere(part, part->parent[x]); // appel récursif pour "remonter" les liens de parenté
    return part->parent[x];
}


// Fonction de fusions entre deux noeud
void fusion(partition* part, int x, int y) {
    // On commence par récupérer les parents de ces noeuds
    int racine_x = pere(part, x);
    int racine_y = pere(part, y);
    
    // S'ils sont égaux, cela signifie que les noeuds sont déjà dans la meme classe donc on ne fait rien
    if (racine_x == racine_y) return;
    
    // Conditions pour fusionner avec l'arbre le plus grand afin de ne pas augmenter la hauteur
    if (part->hauteur[racine_x] < part->hauteur[racine_y]) {
        part->parent[racine_x] = racine_y;
    } else if (part->hauteur[racine_x] > part->hauteur[racine_y]) {
        part->parent[racine_y] = racine_x;
    } else {
        // Si les hauteurs sont égales, on rattache la racine y à la racine x 
        part->parent[racine_y] = racine_x;
        part->hauteur[racine_x]++; // Dans ce cas là on est obligés d'incrémenter la hauteur
    }
}

void libere_partition(partition* part) {
    if (part) {
        free(part->parent);
        free(part->hauteur);
        free(part);
    }
}
void genere_graphe_avec_composantes(partition* part, int n, char* nom) {
    FILE *f = fopen(nom, "w");
    if (!f) return;
    fprintf(f, "digraph G {\n");
    // On affiche tous les sommets
    for (int i = 0; i < n; i++)
        fprintf(f, "%d;\n", i);
    // On affiche le sommet et son parent pour créer la visualisation des classes
    for (int i = 0; i < n; i++)
        fprintf(f, "%d -> %d;\n", i, part->parent[i]);
    fprintf(f, "}\n");
    fclose(f);
}