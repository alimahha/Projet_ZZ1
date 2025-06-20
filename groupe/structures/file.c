#include <stdlib.h>
#include <stdio.h>

#define MAX 50

typedef struct file
{
    int *tab[MAX];
    int tete;
    int queue;
    int taille;
} file;
