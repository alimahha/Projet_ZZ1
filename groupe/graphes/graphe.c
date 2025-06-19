#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Structure de partition
typedef struct
{
    int *parent;
    int *hauteur;
} partition;

// Structure d'arête
typedef struct
{
    int a;
    int b;
} arete;

// Structure stockant un graphe
typedef struct
{
    int nb_sommets;
    int nb_aretes;
    arete *aretes;
} graphe_aretes;

// Fonction permettant de créer une partition
partition *creer(int n)
{
    partition *part = malloc(sizeof(partition));
    if (!part)
        return NULL;

    part->parent = malloc(n * sizeof(int));
    part->hauteur = malloc(n * sizeof(int));

    if (!part->parent || !part->hauteur)
    {
        free(part->parent);
        free(part->hauteur);
        free(part);
        return NULL;
    }

    // Au départ, on considère que chaque noeud est parent de lui même et a une hauteur nulle
    for (int i = 0; i < n; i++)
    {
        part->parent[i] = i;
        part->hauteur[i] = 0;
    }
    return part;
}

// Fonction pour récupérer le père d'un noeud passé en paramètre
int pere(partition *part, int x)
{
    if (part->parent[x] != x)
        part->parent[x] = pere(part, part->parent[x]); // appel récursif pour "remonter" les liens de parenté
    return part->parent[x];
}

// Fonction de fusions entre deux noeud
void fusion(partition *part, int x, int y)
{
    // On commence par récupérer les parents de ces noeuds
    int racine_x = pere(part, x);
    int racine_y = pere(part, y);

    // S'ils sont égaux, cela signifie que les noeuds sont déjà dans la meme classe donc on ne fait rien
    if (racine_x == racine_y)
        return;

    // Conditions pour fusionner avec l'arbre le plus grand afin de ne pas augmenter la hauteur
    if (part->hauteur[racine_x] < part->hauteur[racine_y])
    {
        part->parent[racine_x] = racine_y;
    }
    else if (part->hauteur[racine_x] > part->hauteur[racine_y])
    {
        part->parent[racine_y] = racine_x;
    }
    else
    {
        // Si les hauteurs sont égales, on rattache la racine y à la racine x
        part->parent[racine_y] = racine_x;
        part->hauteur[racine_x]++; // Dans ce cas là on est obligés d'incrémenter la hauteur
    }
}

// Fonction pour créer la matrice d'adjacence
int **matrice_adjacence(int n)
{
    int **mat = malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++)
    {
        mat[i] = malloc(n * sizeof(int));
        for (int j = 0; j < n; j++)
        {
            if (i == j)
                mat[i][j] = 0;
            else if (j < i)
                // utilisation de la symétrie
                mat[i][j] = mat[j][i];
            else
                mat[i][j] = rand() % 10 == 0 ? 1 : 0; // Chance d'avoir un 1 de 10%
        }
    }
    return mat;
}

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

// Fonction pour fusionner les noeuds en classes
partition *trouver_composantes_adjacence(int **mat, int n)
{
    partition *part = creer(n);
    if (!part)
        return NULL;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++)
            if (mat[i][j])
            {
                fusion(part, i, j); // S'il y a un lien, alors on fusionne
            }
    return part;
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

// Fonction permettant de représenter la matrice d'adjacence en format dot
void genere_graphe_adjacence(int **mat, int n)
{
    FILE *f = fopen("graph.dot", "w");
    if (!f)
        return;
    fprintf(f, "graph G {\n");
    // On commence par afficher tous les noeuds pour ne pas oublier ceux qui sont isolés
    for (int i = 0; i < n; i++)
        fprintf(f, "%d;\n", i);
    // on parcourt la matrice d'adjacence et on affiche les liens
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++)
            if (mat[i][j])
                fprintf(f, "%d -- %d;\n", i, j);
    fprintf(f, "}\n");
    fclose(f);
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

// Fonction qui crée un graphe dirigé des composantes connexes du graphe
void genere_graphe_avec_composantes(partition *part, int n, char *nom)
{
    FILE *f = fopen(nom, "w");
    if (!f)
        return;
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

// Fonctions de libération de la mémoire
void libere_matrice(int **mat, int n)
{
    for (int i = 0; i < n; i++)
        free(mat[i]);
    free(mat);
}

void libere_partition(partition *part)
{
    if (part)
    {
        free(part->parent);
        free(part->hauteur);
        free(part);
    }
}

void libere_graphe_aretes(graphe_aretes *g)
{
    if (g)
    {
        free(g->aretes);
        free(g);
    }
}

int main()
{
    srand(time(NULL));
    int n = 15;
    // Avec matrice d'adjacence
    int **mat = matrice_adjacence(n);
    partition *part = trouver_composantes_adjacence(mat, n);

    if (part)
    {
        genere_graphe_adjacence(mat, n);
        genere_graphe_avec_composantes(part, n, "g1.dot");
        libere_partition(part);
    }

    libere_matrice(mat, n);

    // Avec liste d'arêtes
    graphe_aretes *g = generer_graphe_aretes(n);
    if (g)
    {
        genere_graphe_aretes(g);
    }
    partition *part2 = trouver_composantes_aretes(g);
    if (part2)
    {
        genere_graphe_avec_composantes(part2, n, "g2.dot");
        libere_partition(part2);
    }
    libere_graphe_aretes(g);
    return 0;
}
