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

/**
 * Fusionne les classes contenant les éléments x et y
 * Utilise l'union par rang (hauteur) pour maintenir des arbres équilibrés
 */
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

/**
 * Libère la mémoire allouée pour la partition
 */
void detruire_partition(Partition *p) {
    if (p) {
        free(p->parent);
        free(p->hauteur);
        free(p);
    }
}

/**
 * Fonction utilitaire pour afficher les classes (pour debug)
 */
void afficher_classes(Partition *p) {
    printf("Classes : ");
    
    // Pour chaque racine possible
    for (int racine = 0; racine < p->n; racine++) {
        if (p->parent[racine] == racine) { // Si c'est une racine
            printf("{");
            int premier = 1;
            for (int i = 0; i < p->n; i++) {
                if (recuperer_classe(p, i) == racine) {
                    if (!premier) printf(",");
                    printf("%d", i);
                    premier = 0;
                }
            }
            printf("} ");
        }
    }
    printf("\n");
}

/**
 * Fonction de test
 */
int main() {
    printf("=== Test Union-Find ===\n\n");
    
    // Créer une partition de {0,1,2,3,4,5,6,7,8,9,10}
    Partition *p = creer(11);
    
    printf("Après création:\n");
    afficher_classes(p);
    
    // Séquence d'opérations
    fusion(p, 0, 1);
    printf("Après fusion(0,1): ");
    afficher_classes(p);
    
    fusion(p, 2, 3);
    printf("Après fusion(2,3): ");
    afficher_classes(p);
    
    fusion(p, 10, 3);
    printf("Après fusion(10,3): ");
    afficher_classes(p);
    
    fusion(p, 5, 9);
    printf("Après fusion(5,9): ");
    afficher_classes(p);
    
    fusion(p, 4, 6);
    printf("Après fusion(4,6): ");
    afficher_classes(p);
    
    fusion(p, 8, 7);
    printf("Après fusion(8,7): ");
    afficher_classes(p);
    
    fusion(p, 9, 7);
    printf("Après fusion(9,7): ");
    afficher_classes(p);
    
    fusion(p, 6, 8);
    printf("Après fusion(6,8): ");
    afficher_classes(p);
    
    // Test des primitives
    printf("\n=== Tests ===\n");
    printf("Classe de 3: %d\n", recuperer_classe(p, 3));
    printf("Classe de 7: %d\n", recuperer_classe(p, 7));
    printf("3 et 7 dans la même classe? %s\n", 
           recuperer_classe(p, 3) == recuperer_classe(p, 7) ? "Oui" : "Non");
    
    detruire_partition(p);
    
    return 0;
}