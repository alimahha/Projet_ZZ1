#include <stdio.h>
#include "a_star.h"

#define LIGNES 5
#define COLONNES 5

int main() {
    srand(time(NULL));
    int nbcol = 20;
    int nbligne = 20;

    // Génération du graphe labyrinthique
    graphe_aretes *g = genere_graphe_laby(nbcol, nbligne);
    Kruskal_p(g,&g->nb_aretes,0.4);
    genere_graphe_aretes(g);

    // Création de la matrice de murs et terrains
    int **mur = Creatematrix(g, nbcol, nbligne);

    // Ajout des poids terrains (ROUTE, HERBE, EAU, etc.)
    ajouterPoidsTerrain(mur, nbligne, nbcol);

    // Affichage matrice murs + poids terrains
    printf("\nMatrice des murs et terrains :\n");
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            printf("%3d ", mur[i][j]);
        }
        printf("\n");
    }

    // Coordonnées du départ et de l'arrivée
    int x_start = 0, y_start = 0;
    int x_goal = 10, y_goal = 7;

    // Calcul du chemin avec A*
    int **path1 = a_star(mur, nbligne, nbcol, x_start, y_start, x_goal, y_goal,heuristique_euclidienne);
    int **path2 = a_star(mur, nbligne, nbcol, x_start, y_start, x_goal, y_goal,heuristique_manhattan);
    int **path3 = a_star(mur, nbligne, nbcol, x_start, y_start, x_goal, y_goal,heuristique_tchebychev);

/*
    // Affichage du chemin trouvé
    printf("\nChemin A* de (%d,%d) à (%d,%d) :\n", x_start, y_start, x_goal, y_goal);
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            if (path[i][j] == 1)
                printf("  * ");
            else
                printf("  . ");
        }
        printf("\n");
    }
    */

    afficheMatriceUTF8(g,nbcol,nbligne,x_start,y_start,x_goal,y_goal,path1);
    afficheMatriceUTF8(g,nbcol,nbligne,x_start,y_start,x_goal,y_goal,path2);
    afficheMatriceUTF8(g,nbcol,nbligne,x_start,y_start,x_goal,y_goal,path3);


    // Libération mémoire
    for (int i = 0; i < nbligne; i++) {
        free(mur[i]);
        free(path1[i]);
        free(path2[i]);
        free(path3[i]);
    }
    free(mur);
    free(path1);
    free(path2);
    free(path3);

    libere_graphe_aretes(g);

    return 0;
}
