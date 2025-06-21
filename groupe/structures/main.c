#include "file.h"
#include "tas.h"
#include "abr.h"

int main()
{
    file *f = creerFile();
    TasMin *tas = creer_tas(10);

    enfiler(f, 10);
    enfiler(f, 20);
    enfiler(f, 30);
    afficherFile(f); // File : 10 20 30

    defiler(f);
    afficherFile(f); // File : 20 30

    enfiler(f, 40);
    enfiler(f, 50);
    enfiler(f, 60);  // Ajoute jusqu'à la capacité max
    afficherFile(f); // File : 20 30 40 50 60

    enfiler(f, 70); // Erreur : file pleine
    free(f);        // Libération de la file

    TasMin *tas = creer_tas(10);

    inserer_tas(tas, 45);
    inserer_tas(tas, 20);
    inserer_tas(tas, 35);
    inserer_tas(tas, 50);
    inserer_tas(tas, 10);
    inserer_tas(tas, 60);

    printf("\nAprès insertion :\n");
    afficher_tas(tas);

    int min = extraire_min(tas);
    printf("\nÉlément extrait (min) : %d\n", min);

    printf("\nAprès extraction :\n");
    afficher_tas(tas);

    liberer_tas(tas);

    return 0;
}
