#include <stdlib.h>
#include <time.h>

#include "partition.h"
#include "graphe_adjacence.h"
#include "graphe_aretes.h"

int main() {
    srand(time(NULL));
    int n = 15;
    // Avec matrice d'adjacence
    int **mat = matrice_adjacence(n);
    partition* part = trouver_composantes_adjacence(mat, n);
    
    if (part) {
        genere_graphe_adjacence(mat, n);
        genere_graphe_avec_composantes(part, n,"g1.dot");        
        libere_partition(part);
    }
    
    libere_matrice(mat, n);

    // Avec liste d'arêtes
    graphe_aretes* g = generer_graphe_aretes(n);
    if (g){
    	genere_graphe_aretes(g);
    	}
    partition* part2 = trouver_composantes_aretes(g);
    if (part2) {
        genere_graphe_avec_composantes(part2, n,"g2.dot");
        libere_partition(part2);
    }
    libere_graphe_aretes(g);
    return 0;
}