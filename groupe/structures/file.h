#ifndef FILE_H
#define FILE_H

#include <stdlib.h>
#include <stdio.h>

#define MAX 50

typedef struct file {
    int tab[MAX];
    int tete;
    int queue;
    int taille;
} file;

file *creerFile();
int estVide(file *f);
int estPleine(file *f);
void enfiler(file *f, int n);
int defiler(file *f);
void afficherFile(file *f);

#endif
