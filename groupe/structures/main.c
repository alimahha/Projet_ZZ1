#include "file.h"
#include "tas.h"
#include "abr.h"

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