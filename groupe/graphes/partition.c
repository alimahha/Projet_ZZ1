#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *parent;    // parent[i] = indice du parent de l'élément i
    int *hauteur;   // hauteur[i] = hauteur de l'arbre si i est racine
    int n;          // nombre d'éléments
} Partition;

/**
 * Crée une partition de {0, 1, ..., n-1} où chaque élément est seul dans sa classe
 */
Partition* creer(int n) {
    Partition *p = malloc(sizeof(Partition));
    if (!p) return NULL;
    
    p->n = n;
    p->parent = malloc(n * sizeof(int));
    p->hauteur = malloc(n * sizeof(int));
    
    if (!p->parent || !p->hauteur) {
        free(p->parent);
        free(p->hauteur);
        free(p);
        return NULL;
    }
    
    // Chaque élément est sa propre racine au début
    for (int i = 0; i < n; i++) {
        p->parent[i] = i;
        p->hauteur[i] = 0;
    }
    
    return p;
}

/**
 * Trouve la racine (étiquette de classe) d'un élément
 * Utilise la compression de chemin pour optimiser les futurs accès
 */
int recuperer_classe(Partition *p, int x) {
    if (x < 0 || x >= p->n) return -1;
    
    if (p->parent[x] != x) {
        // Compression de chemin : fait pointer directement vers la racine
        p->parent[x] = recuperer_classe(p, p->parent[x]);
    }
    return p->parent[x];
}

void fusion(Partition *p, int x, int y) {
    if (x < 0 || x >= p->n || y < 0 || y >= p->n) return;
    
    int racine_x = recuperer_classe(p, x);
    int racine_y = recuperer_classe(p, y);
    
    // Si déjà dans la même classe, rien à faire
    if (racine_x == racine_y) return;
    
    // Union par rang : attacher l'arbre de plus petite hauteur
    // sous la racine de l'arbre de plus grande hauteur
    if (p->hauteur[racine_x] < p->hauteur[racine_y]) {
        p->parent[racine_x] = racine_y;
    } else if (p->hauteur[racine_x] > p->hauteur[racine_y]) {
        p->parent[racine_y] = racine_x;
    } else {
        // Même hauteur : on choisit arbitrairement et on augmente la hauteur
        p->parent[racine_y] = racine_x;
        p->hauteur[racine_x]++;
    }
}

void lister_classe(Partition *p, int etiquette, int **elements, int *taille) {
    if (etiquette < 0 || etiquette >= p->n) {
        *elements = NULL;
        *taille = 0;
        return;
    }
    
    // Compter d'abord le nombre d'éléments dans la classe
    int count = 0;
    for (int i = 0; i < p->n; i++) {
        if (recuperer_classe(p, i) == etiquette) {
            count++;
        }
    }
    
    // Allouer le tableau et le remplir
    *elements = malloc(count * sizeof(int));
    *taille = count;
    
    if (!*elements) {
        *taille = 0;
        return;
    }
    
    int index = 0;
    for (int i = 0; i < p->n; i++) {
        if (recuperer_classe(p, i) == etiquette) {
            (*elements)[index] = i;
            index++;
        }
    }
}