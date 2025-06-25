#include "algo2.h"

int main()
{
    srand(time(NULL));
    int nbligne = 10, nbcol = 10;

    graphe_aretes *g = genere_graphe_laby(nbcol, nbligne);
    Kruskal_p(g, &g->nb_aretes, 0.3);
    int **mur = Creatematrix(g, nbcol, nbligne);
    ajouterPoidsTerrain(mur, nbligne, nbcol);

    int x_start = rand() % nbligne, y_start = rand() % nbcol, x_dest, y_dest;
    do
    {
        x_dest = rand() % nbligne;
        y_dest = rand() % nbcol;
    } while (x_dest == x_start && y_dest == y_start);

    int **mur_connu = malloc(nbligne * sizeof(int *));
    int **visite = malloc(nbligne * sizeof(int *));
    int **compteur_traversees = malloc(nbligne * sizeof(int *));

    for (int i = 0; i < nbligne; i++)
    {
        mur_connu[i] = calloc(nbcol, sizeof(int));
        visite[i] = calloc(nbcol, sizeof(int));
        compteur_traversees[i] = calloc(nbcol, sizeof(int));
    }

    struct bst *O = NULL;
    copier_terrains(mur, mur_connu, nbligne, nbcol);

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("DFS ABR", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          LARGEUR_FENETRE, HAUTEUR_FENETRE, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    int pos_x = x_start, pos_y = y_start, exploration_terminee = 0, destination_x = -1, destination_y = -1;
    int just_arrived = 0;  // Variable pour gérer l'arrivée à destination
    compteur_traversees[x_start][y_start] = 1;
    O = bstInsert(O, coords_to_key(x_start, y_start, nbcol));

    SDL_Event e;
    int running = 1;

    while (running)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                running = 0;
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_SPACE)
            {
                x_start = rand() % nbligne;
                y_start = rand() % nbcol;
                do
                {
                    x_dest = rand() % nbligne;
                    y_dest = rand() % nbcol;
                } while (x_dest == x_start && y_dest == y_start);

                if (O != NULL)
                {
                    bstFree(O);
                    O = NULL;
                }

                for (int i = 0; i < nbligne; i++)
                {
                    for (int j = 0; j < nbcol; j++)
                    {
                        visite[i][j] = 0;
                        compteur_traversees[i][j] = 0;
                        mur_connu[i][j] = 0;
                    }
                }
                copier_terrains(mur, mur_connu, nbligne, nbcol);
                pos_x = x_start;
                pos_y = y_start;
                compteur_traversees[x_start][y_start] = 1;
                O = bstInsert(O, coords_to_key(x_start, y_start, nbcol));
                exploration_terminee = 0;
                just_arrived = 0;
            }
        }

        if (!exploration_terminee)
        {
            int resultat = dfs_adapte_exploration_abr(mur, mur_connu, visite, compteur_traversees, &O,
                                                      nbligne, nbcol, x_dest, y_dest, &pos_x, &pos_y, renderer);
            if (resultat == 1)
            {
                destination_x = pos_x;
                destination_y = pos_y;
                exploration_terminee = 1;
                just_arrived = 1;  // Marquer qu'on vient d'arriver
            }
            else if (resultat == -1)
            {
                exploration_terminee = 1;
            }
        }
        else
        {
            if (just_arrived)
            {
                // Montrer le personnage sur la destination pendant un cycle
                just_arrived = 0;
            }
            else if (pos_x == destination_x && pos_y == destination_y)
            {
                pos_x = x_start;
                pos_y = y_start;

                afficher_exploration_avec_compteur(mur_connu, visite, compteur_traversees, nbligne, nbcol,
                                                   x_start, y_start, x_dest, y_dest, pos_x, pos_y, renderer);
                SDL_Delay(500);
                continue;
            }
            else
            {
                int **visite_temp = malloc(nbligne * sizeof(int *));
                for (int i = 0; i < nbligne; i++)
                {
                    visite_temp[i] = calloc(nbcol, sizeof(int));
                }
                visite_temp[pos_x][pos_y] = 1;

                explorer_pour_chemin_optimal(mur, mur_connu, visite_temp, nbligne, nbcol,
                                             destination_x, destination_y, &pos_x, &pos_y);

                for (int i = 0; i < nbligne; i++)
                {
                    free(visite_temp[i]);
                }
                free(visite_temp);
                SDL_Delay(500);
            }
        }

        afficher_exploration_avec_compteur(mur_connu, visite, compteur_traversees, nbligne, nbcol,
                                           x_start, y_start, x_dest, y_dest, pos_x, pos_y, renderer);

        if (!exploration_terminee)
            SDL_Delay(150);
    }

    for (int i = 0; i < nbligne; i++)
    {
        free(mur[i]);
        free(mur_connu[i]);
        free(visite[i]);
        free(compteur_traversees[i]);
    }
    free(mur);
    free(mur_connu);
    free(visite);
    free(compteur_traversees);

    if (O != NULL)
        bstFree(O);

    libere_graphe_aretes(g);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}