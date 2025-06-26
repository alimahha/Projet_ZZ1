#include "algo.h"

extern int **chemin_precedent;
extern int **chemin_actuel;
extern int **chemin_optimal;
extern int taille_chemin_precedent;
extern int taille_chemin_actuel;
extern int chemin_optimal_trouve;

int main()
{
    srand(time(NULL));
    int nbligne = 10, nbcol = 10;

    // Génération du labyrinthe
    graphe_aretes *g = genere_graphe_laby(nbcol, nbligne);
    Kruskal_p(g, &g->nb_aretes, 0.3);
    int **mur = Creatematrix(g, nbcol, nbligne);
    ajouterPoidsTerrain(mur, nbligne, nbcol);

    int x_start = 0, y_start = 0;
    int x_dest = nbligne - 1, y_dest = nbcol - 1;

    // Initialisation des matrices
    int **mur_connu = malloc(nbligne * sizeof(int *));
    int **visite = malloc(nbligne * sizeof(int *));

    for (int i = 0; i < nbligne; i++)
    {
        mur_connu[i] = calloc(nbcol, sizeof(int));
        visite[i] = calloc(nbcol, sizeof(int));
    }

    copier_terrains(mur, mur_connu, nbligne, nbcol);

    // Initialisation SDL
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Exploration Labyrinthe - Détection Chemin Optimal",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          LARGEUR_FENETRE, HAUTEUR_FENETRE, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    int pos_x = x_start, pos_y = y_start;
    visite[x_start][y_start] = 1;

    SDL_Event e;
    int running = 1;
    int iteration = 0;

    while (running)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                running = 0;
        }

        // Redémarrer si destination atteinte
        if (pos_x == x_dest && pos_y == y_dest)
        {
            iteration++;

            // Enregistrer le chemin suivi
            enregistrer_chemin_suivi(mur, mur_connu, nbligne, nbcol, x_start, y_start, x_dest, y_dest);

            // Comparer avec le chemin précédent
            if (iteration >= 2 && chemin_precedent != NULL && chemin_actuel != NULL)
            {
                if (chemins_identiques(chemin_precedent, taille_chemin_precedent,
                                       chemin_actuel, taille_chemin_actuel))
                {
                    // Chemin optimal trouvé !
                    if (!chemin_optimal_trouve)
                    {
                        // Utiliser la bonne variable pour la taille
                        copier_chemin(chemin_actuel, taille_chemin_actuel, &chemin_optimal, &taille_chemin_precedent);
                        chemin_optimal_trouve = 1;
                    }
                }
            }

            // Sauvegarder le chemin actuel comme précédent
            if (chemin_actuel != NULL)
            {
                copier_chemin(chemin_actuel, taille_chemin_actuel, &chemin_precedent, &taille_chemin_precedent);
            }

            pos_x = x_start;
            pos_y = y_start;
            visite[x_start][y_start] = 1;

            // Afficher et passer au cycle suivant
            afficher_exploration_avec_optimal(mur_connu, visite, nbligne, nbcol,
                                              x_start, y_start, x_dest, y_dest,
                                              pos_x, pos_y, renderer);
            SDL_Delay(500); // Pause plus longue pour voir le résultat
            continue;
        }

        explorer_pour_chemin_optimal(mur, mur_connu, visite, nbligne, nbcol,
                                     x_dest, y_dest, &pos_x, &pos_y);

        afficher_exploration_avec_optimal(mur_connu, visite, nbligne, nbcol,
                                          x_start, y_start, x_dest, y_dest,
                                          pos_x, pos_y, renderer);
        SDL_Delay(200);
    }

    // Nettoyage
    for (int i = 0; i < nbligne; i++)
    {
        free(mur[i]);
        free(mur_connu[i]);
        free(visite[i]);
    }
    free(mur);
    free(mur_connu);
    free(visite);

    // Nettoyer les chemins
    if (chemin_precedent != NULL)
    {
        for (int i = 0; i < taille_chemin_precedent; i++)
        {
            free(chemin_precedent[i]);
        }
        free(chemin_precedent);
    }

    if (chemin_actuel != NULL)
    {
        for (int i = 0; i < taille_chemin_actuel; i++)
        {
            free(chemin_actuel[i]);
        }
        free(chemin_actuel);
    }

    if (chemin_optimal != NULL)
    {
        for (int i = 0; i < taille_chemin_precedent; i++)
        {
            free(chemin_optimal[i]);
        }
        free(chemin_optimal);
    }

    libere_graphe_aretes(g);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}