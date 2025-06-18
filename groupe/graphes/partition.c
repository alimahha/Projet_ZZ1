#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *parent;
    int *hauteur;
    int n;
} Partition;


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
    
    for (int i = 0; i < n; i++) {
        p->parent[i] = i;
        p->hauteur[i] = 0;
    }
    
    return p;
}
