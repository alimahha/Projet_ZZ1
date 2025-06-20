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

file *creerFile()
{
    file *newfile = malloc(tailleof(file));
    if (!newfile)
    {
        return NULL;
    }
    newfile->tete = 0;
    newfile->queue = 0;
    newfile->taille = 0;
    return newfile;
}

int estVide(file* f)
{
    if (f->taille == 0)
    {
        return 1;
    }
    return 0;
}

int estPleine(file* f)
{
    if (f->taille == MAX)
    {
        return 1;
    }
    return 0;
}

void enfiler(file* f, int n){
    if (estPleine(f)){
        return;
    }
    f->tab[queue]=n;
    f->queue = (f->queue+1)%MAX;
    f->taille++;
}

int defiler(file* f){
    if (estVide(f)){
        return -1;
    }
    int val = f->tab[f->tete];
    f->tete=(f->tete+1)%MAX;
    f->taille--;
    return val;
}

void afficherFile(file* f) {
    printf("File : ");
    for (int i = 0; i < f->taille; i++) {
        int index = (f->debut + i) % MAX;
        printf("%d ", f->tab[index]);
    }
    printf("\n");
}

int main() {
    file* f = creerFile();

    enfiler(f, 10);
    enfiler(f, 20);
    enfiler(f, 30);
    afficherFile(f);  // File : 10 20 30

    defiler(f);
    afficherFile(f);  // File : 20 30

    enfiler(f, 40);
    enfiler(f, 50);
    enfiler(f, 60);   // Ajoute jusqu'à la capacité max
    afficherFile(f);  // File : 20 30 40 50 60

    enfiler(f, 70);   // Erreur : file pleine

    return 0;
}