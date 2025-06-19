#ifndef PARTITION_H
#define PARTITION_H

typedef struct
{
    int *parent;
    int *hauteur;
} partition;

partition *creer(int n);
int pere(partition *part, int x);
void fusion(partition *part, int x, int y);
void libere_partition(partition *part);
void genere_graphe_avec_composantes(partition *part, int n, char *nom);
#endif
