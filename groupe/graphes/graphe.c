#include <stdlib.h>
#include <stdio.h>
#include <time.h>

typedef struct {
    int* parent;
    int* hauteur;
} partition;

typedef struct {
    int a;
    int b;
} arete;

typedef struct {
    int nb_sommets;
    int nb_aretes;
    arete* aretes;
} graphe_aretes;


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
    
    for (int i = 0; i < n; i++) {
        part->parent[i] = i;  // parent[i] = i
        part->hauteur[i] = 0; // hauteur[i] = 0
    }
    return part;
}

int pere(partition* part, int x) {
    if (part->parent[x] != x)
        part->parent[x] = pere(part, part->parent[x]); // compression de chemin
    return part->parent[x];
}

void fusion(partition* part, int x, int y) {
    int racine_x = pere(part, x);
    int racine_y = pere(part, y);
    
    if (racine_x == racine_y) return;
    
    // Union par hauteur
    if (part->hauteur[racine_x] < part->hauteur[racine_y]) {
        part->parent[racine_x] = racine_y;
    } else if (part->hauteur[racine_x] > part->hauteur[racine_y]) {
        part->parent[racine_y] = racine_x;
    } else {
        part->parent[racine_y] = racine_x;
        part->hauteur[racine_x]++; // augmente la hauteur seulement si égales
    }
}

int **matrice_adjacence(int n) {
    srand(time(NULL));
    int **mat = malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        mat[i] = malloc(n * sizeof(int));
        for (int j = 0; j < n; j++) {
            if (i == j)
                mat[i][j] = 0;
            else if (j < i)
                mat[i][j] = mat[j][i];
            else
                mat[i][j] = rand() % 10 == 0 ? 1 : 0;
        }
    }
    return mat;
}

graphe_aretes* generer_graphe_aretes(int n) {
    srand(time(NULL));
    int taille_max = n * (n - 1) / 2;
    arete* aretes = malloc(taille_max * sizeof(arete));
    int compteur = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (rand() % 10 == 0) {
                aretes[compteur].a = i;
                aretes[compteur].b = j;
                compteur++;
            }
        }
    }

    aretes = realloc(aretes, compteur * sizeof(arete));
    graphe_aretes* g = malloc(sizeof(graphe_aretes));
    g->nb_sommets = n;
    g->nb_aretes = compteur;
    g->aretes = aretes;
    return g;
}

partition* trouver_composantes_adjacence(int **mat, int n) {
    partition* part = creer(n);
    if (!part) return NULL;
    
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++)
            if (mat[i][j]) {
                fusion(part, i, j);
            }
    return part;
}

partition* trouver_composantes_aretes(graphe_aretes* g) {
    partition* part = creer(g->nb_sommets);
    if (!part) return NULL;

    for (int i = 0; i < g->nb_aretes; i++) {
        fusion(part, g->aretes[i].a, g->aretes[i].b);
    }
    return part;
}


void genere_graphe_adjacence(int **mat, int n) {
    FILE *f = fopen("graph.dot", "w");
    if (!f) return;
    fprintf(f, "graph G {\n");
    for (int i = 0; i < n; i++)
        fprintf(f, "%d;\n", i);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++)
            if (mat[i][j])
                fprintf(f, "%d -- %d;\n", i, j);
    fprintf(f, "}\n");
    fclose(f);
}

void genere_graphe_aretes(graphe_aretes* g) {
    FILE* f = fopen("graph_aretes.dot", "w");
    if (!f) return;

    fprintf(f, "graph G {\n");

    // On écrit tous les sommets
    for (int i = 0; i < g->nb_sommets; i++) {
        fprintf(f, "%d;\n", i);
    }

    // On écrit les arêtes
    for (int i = 0; i < g->nb_aretes; i++) {
        int a = g->aretes[i].a;
        int b = g->aretes[i].b;
        fprintf(f, "%d -- %d;\n", a, b);
    }

    fprintf(f, "}\n");
    fclose(f);
}

void genere_graphe_avec_composantes(partition* part, int n) {
    FILE *f = fopen("graph_composantes.dot", "w");
    if (!f) return;
    fprintf(f, "digraph G {\n");
    for (int i = 0; i < n; i++)
        fprintf(f, "%d;\n", i);
    for (int i = 0; i < n; i++)
        fprintf(f, "%d -> %d;\n", i, part->parent[i]);
    fprintf(f, "}\n");
    fclose(f);
}


void libere_matrice(int **mat, int n) {
    for (int i = 0; i < n; i++)
        free(mat[i]);
    free(mat);
}

void libere_partition(partition* part) {
    if (part) {
        free(part->parent);
        free(part->hauteur);
        free(part);
    }
}

void libere_graphe_aretes(graphe_aretes* g) {
    if (g) {
        free(g->aretes);
        free(g);
    }
}

int main() {
    int n = 15;
    int **mat = matrice_adjacence(n);
    partition* part = trouver_composantes_adjacence(mat, n);
    
    if (part) {
        genere_graphe_adjacence(mat, n);
        genere_graphe_avec_composantes(part, n);        
        libere_partition(part);
    }
    
    libere_matrice(mat, n);
    return 0;
}