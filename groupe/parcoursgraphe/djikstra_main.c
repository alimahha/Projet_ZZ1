#include "Djikstra.h"
#include <time.h>
#define LARGEUR_FENETRE 600
#define HAUTEUR_FENETRE 600

// Fonction pour comparer deux trajets
int comparer_trajets(int **trajet1, int **trajet2, int nbligne, int nbcol)
{
    if (trajet1 == NULL || trajet2 == NULL)
        return 0; // Trajets différents si l'un est NULL
    
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            if (trajet1[i][j] != trajet2[i][j])
                return 0; // Trajets différents
        }
    }
    return 1; // Trajets identiques
}

// Fonction pour copier un trajet
void copier_trajet(int **source, int **destination, int nbligne, int nbcol)
{
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            destination[i][j] = source[i][j];
        }
    }
}

// Fonction chemin_dijkstra2 (0 = départ, numérotation croissante vers destination)
int **chemin_dijkstra2(int **mur, int nbligne, int nbcol, int x1, int y1, int x2, int y2)
{
    // Calculer les distances depuis le point de départ
    int **dist = dijkstra(mur, nbligne, nbcol, x1, y1);
    
    // Allouer la matrice de chemin
    int **path = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++)
    {
        path[i] = malloc(nbcol * sizeof(int));
        for (int j = 0; j < nbcol; j++)
        {
            path[i][j] = -1; // initialisation à -1 (pas sur le chemin)
        }
    }

    // Vérifier si un chemin existe
    if (dist[x2][y2] == INF)
    {
        printf("Aucun chemin possible de (%d,%d) vers (%d,%d)\n", x1, y1, x2, y2);
        for (int i = 0; i < nbligne; i++)
            free(dist[i]);
        free(dist);
        return path;
    }

    // Reconstruction du chemin en remontant depuis la destination
    int current_x = x2, current_y = y2;
    int step_number = 0;
    
    // D'abord, compter la longueur du chemin
    int longueur = 0;
    int temp_x = x2, temp_y = y2;
    
    while (!(temp_x == x1 && temp_y == y1))
    {
        longueur++;
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        int murs_dir[] = {HAUT, BAS, GAUCHE, DROIT};
        int found = 0;

        for (int d = 0; d < 4; d++)
        {
            int nx = temp_x + dx[d];
            int ny = temp_y + dy[d];

            if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol)
            {
                // Vérifier si on peut aller vers cette case (pas de mur)
                if (!(mur[temp_x][temp_y] & murs_dir[d]))
                {
                    // Vérifier si c'est sur le chemin optimal (distance plus petite)
                    if (dist[nx][ny] < dist[temp_x][temp_y] && dist[nx][ny] != INF)
                    {
                        temp_x = nx;
                        temp_y = ny;
                        found = 1;
                        break;
                    }
                }
            }
        }
        if (!found)
        {
            printf("Erreur dans la reconstruction du chemin\n");
            break;
        }
    }

    // Maintenant reconstruire le chemin avec les bons numéros
    current_x = x2;
    current_y = y2;
    step_number = longueur;
    path[current_x][current_y] = step_number;

    while (!(current_x == x1 && current_y == y1))
    {
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        int murs_dir[] = {HAUT, BAS, GAUCHE, DROIT};
        int found = 0;

        for (int d = 0; d < 4; d++)
        {
            int nx = current_x + dx[d];
            int ny = current_y + dy[d];

            if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol)
            {
                // Vérifier si on peut aller vers cette case (pas de mur)
                if (!(mur[current_x][current_y] & murs_dir[d]))
                {
                    // Vérifier si c'est sur le chemin optimal
                    if (dist[nx][ny] < dist[current_x][current_y] && dist[nx][ny] != INF)
                    {
                        current_x = nx;
                        current_y = ny;
                        step_number--;
                        path[current_x][current_y] = step_number;
                        found = 1;
                        break;
                    }
                }
            }
        }
        if (!found)
            break;
    }

    // S'assurer que le point de départ est à 0
    path[x1][y1] = 0;

    // Libérer la matrice des distances
    for (int i = 0; i < nbligne; i++)
        free(dist[i]);
    free(dist);
    
    return path;
}

// Fonction pour vérifier si on a trouvé le chemin optimal
int chemin_optimal_trouve(int **mur_connu, int **mur_reel, int nbligne, int nbcol,
                          int x_start, int y_start, int x_dest, int y_dest)
{
    // Calculer la distance avec la connaissance actuelle
    int **dist_connu = dijkstra(mur_connu, nbligne, nbcol, x_start, y_start);
    int distance_connue = dist_connu[x_dest][y_dest];

    // Libérer la mémoire
    for (int i = 0; i < nbligne; i++)
        free(dist_connu[i]);
    free(dist_connu);

    // Calculer la vraie distance optimale
    int **dist_reel = dijkstra(mur_reel, nbligne, nbcol, x_start, y_start);
    int distance_optimale = dist_reel[x_dest][y_dest];

    // Libérer la mémoire
    for (int i = 0; i < nbligne; i++)
        free(dist_reel[i]);
    free(dist_reel);

    // Retourner si les distances sont égales
    return (distance_connue == distance_optimale);
}

void afficher_exploration_optimale(int **mur_connu, int **mur_reel,
                                   int **visite,
                                   int nbligne, int nbcol,
                                   int x_start, int y_start,
                                   int x_dest, int y_dest,
                                   int pos_x, int pos_y,
                                   SDL_Renderer *renderer,
                                   int w, int h,
                                   int run_number, int optimal_found)
{
    // Supprimer les warnings pour les paramètres non utilisés
    (void)mur_reel;
    (void)run_number;
    
    int cell_w = w / nbcol;
    int cell_h = h / nbligne;

    // 1) Fond blanc
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    // 2) Grille
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    for (int i = 0; i <= nbligne; i++)
    {
        SDL_RenderDrawLine(renderer, 0, i * cell_h, w, i * cell_h);
    }
    for (int j = 0; j <= nbcol; j++)
    {
        SDL_RenderDrawLine(renderer, j * cell_w, 0, j * cell_w, h);
    }

    // 3) Cases visitées en bleu clair
    SDL_SetRenderDrawColor(renderer, 173, 216, 230, 255);
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            if (visite[i][j])
            {
                SDL_Rect r = {j * cell_w + 1, i * cell_h + 1, cell_w - 2, cell_h - 2};
                SDL_RenderFillRect(renderer, &r);
            }
        }
    }

    // 4) Afficher le chemin optimal connu en vert clair (si trouvé)
    if (optimal_found)
    {
        SDL_SetRenderDrawColor(renderer, 144, 238, 144, 255);
        int **path = chemin_dijkstra2(mur_connu, nbligne, nbcol, x_start, y_start, x_dest, y_dest);
        if (path[x_dest][y_dest] >= 0)
        {
            for (int i = 0; i < nbligne; i++)
            {
                for (int j = 0; j < nbcol; j++)
                {
                    if (path[i][j] >= 0)
                    {
                        SDL_Rect r = {j * cell_w + 1, i * cell_h + 1, cell_w - 2, cell_h - 2};
                        SDL_RenderFillRect(renderer, &r);
                    }
                }
            }
        }
        for (int i = 0; i < nbligne; i++)
            free(path[i]);
        free(path);
    }

    // 5) Point de départ en vert foncé
    SDL_SetRenderDrawColor(renderer, 0, 128, 0, 255);
    SDL_Rect rs = {y_start * cell_w + 1, x_start * cell_h + 1, cell_w - 2, cell_h - 2};
    SDL_RenderFillRect(renderer, &rs);

    // 6) Point d'arrivée en rouge
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_Rect rd = {y_dest * cell_w + 1, x_dest * cell_h + 1, cell_w - 2, cell_h - 2};
    SDL_RenderFillRect(renderer, &rd);

    // 7) Position actuelle du personnage en jaune
    SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
    SDL_Rect rc = {pos_y * cell_w + cell_w / 4, pos_x * cell_h + cell_h / 4, cell_w / 2, cell_h / 2};
    SDL_RenderFillRect(renderer, &rc);

    // 8) Murs connus en noir épais
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            int x0 = j * cell_w, y0 = i * cell_h;
            if (mur_connu[i][j] & GAUCHE)
                drawline(renderer, x0, y0, x0, y0 + cell_h, 4);
            if (mur_connu[i][j] & HAUT)
                drawline(renderer, x0, y0, x0 + cell_w, y0, 4);
            if (mur_connu[i][j] & BAS)
                drawline(renderer, x0, y0 + cell_h, x0 + cell_w, y0 + cell_h, 4);
            if (mur_connu[i][j] & DROIT)
                drawline(renderer, x0 + cell_w, y0, x0 + cell_w, y0 + cell_h, 4);
        }
    }

    SDL_RenderPresent(renderer);
}

int explorer_pour_chemin_optimal(int **mur_reel,
                                 int **mur_connu,
                                 int **visite,
                                 int nbligne, int nbcol,
                                 int x_dest, int y_dest,
                                 int *pos_x, int *pos_y)
{
    if (*pos_x == x_dest && *pos_y == y_dest)
        return 1; // Destination atteinte

    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};
    int murs_dir[4] = {HAUT, BAS, GAUCHE, DROIT};
    int opp[4] = {BAS, HAUT, DROIT, GAUCHE};

    // Variables pour détecter si on découvre de nouveaux murs
    int nouveaux_murs_decouverts = 0;
    int tentatives_max = 5; // Réduire le nombre de tentatives
    
    for (int tentative = 0; tentative < tentatives_max; tentative++)
    {
        // Calculer le chemin avec la connaissance actuelle
        int **path = chemin_dijkstra2(mur_connu, nbligne, nbcol,
                                     *pos_x, *pos_y, x_dest, y_dest);

        // Vérifier si un chemin existe
        if (path[x_dest][y_dest] == -1)
        {
            printf("Pas de chemin connu depuis (%d,%d) vers (%d,%d)\n", 
                   *pos_x, *pos_y, x_dest, y_dest);
            for (int i = 0; i < nbligne; i++)
                free(path[i]);
            free(path);
            return -1;
        }

        // Trouver la prochaine case selon le chemin optimal
        int current_step = path[*pos_x][*pos_y];
        int next_step = current_step + 1;
        int mouvement_effectue = 0;
        
        printf("Position actuelle: (%d,%d), step=%d, cherche step=%d\n", 
               *pos_x, *pos_y, current_step, next_step);

        // Chercher la prochaine case à visiter
        for (int d = 0; d < 4; d++)
        {
            int nx = *pos_x + dx[d];
            int ny = *pos_y + dy[d];

            // Vérifier les limites
            if (nx < 0 || nx >= nbligne || ny < 0 || ny >= nbcol)
                continue;

            // Vérifier si c'est la prochaine case du chemin
            if (path[nx][ny] == next_step)
            {
                printf("Tentative de mouvement vers (%d,%d), direction=%d\n", nx, ny, d);
                
                // Vérifier s'il y a un mur réel
                if (mur_reel[*pos_x][*pos_y] & murs_dir[d])
                {
                    printf("Mur découvert en direction %d depuis (%d,%d)\n", d, *pos_x, *pos_y);
                    
                    // Marquer le mur comme connu
                    mur_connu[*pos_x][*pos_y] |= murs_dir[d];
                    if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol)
                        mur_connu[nx][ny] |= opp[d];
                    
                    nouveaux_murs_decouverts = 1;
                    break; // Sortir de la boucle pour recalculer le chemin
                }
                else
                {
                    // Pas de mur, on peut se déplacer
                    printf("Déplacement réussi vers (%d,%d)\n", nx, ny);
                    *pos_x = nx;
                    *pos_y = ny;
                    visite[nx][ny] = 1;
                    mouvement_effectue = 1;
                    
                    // Libérer la mémoire et retourner succès
                    for (int i = 0; i < nbligne; i++)
                        free(path[i]);
                    free(path);
                    return 0;
                }
            }
        }

        // Libérer la mémoire du chemin
        for (int i = 0; i < nbligne; i++)
            free(path[i]);
        free(path);

        // Si on a découvert de nouveaux murs, on recalcule
        if (nouveaux_murs_decouverts)
        {
            printf("Nouveaux murs découverts, recalcul du chemin...\n");
            nouveaux_murs_decouverts = 0;
            continue; // Recalculer avec la nouvelle connaissance
        }
        else
        {
            // Aucun mouvement possible et aucun nouveau mur découvert
            printf("Aucun mouvement possible depuis (%d,%d)\n", *pos_x, *pos_y);
            break;
        }
    }

    printf("Exploration bloquée après %d tentatives\n", tentatives_max);
    return -1;
}

int main()
{
    int nbligne = LIGNES, nbcol = COLONNES;
    graphe_aretes *g = genere_graphe_laby(nbcol, nbligne);
    Kruskal_p(g, &g->nb_aretes,0.4);
    genere_graphe_aretes(g);
    int **mur = Creatematrix(g, nbcol, nbligne);
    ajouterPoidsTerrain(mur, nbligne, nbcol);

    srand(time(NULL));
    int x_start = rand() % nbligne;
    int y_start = rand() % nbcol;
    int x_dest, y_dest;
    do
    {
        x_dest = rand() % nbligne;
        y_dest = rand() % nbcol;
    } while (x_dest == x_start && y_dest == y_start);

    int **mur_connu = malloc(nbligne * sizeof(int *));
    int **visite = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++)
    {
        mur_connu[i] = calloc(nbcol, sizeof(int));
        visite[i] = calloc(nbcol, sizeof(int));
    }

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        fprintf(stderr, "Erreur SDL_Init: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    SDL_Window *window = SDL_CreateWindow("Recherche Chemin Optimal",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          LARGEUR_FENETRE, HAUTEUR_FENETRE, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // Variables pour stocker les trajets précédents
    int **trajet_precedent = malloc(nbligne * sizeof(int *));
    int **trajet_avant_precedent = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++)
    {
        trajet_precedent[i] = malloc(nbcol * sizeof(int));
        trajet_avant_precedent[i] = malloc(nbcol * sizeof(int));
        for (int j = 0; j < nbcol; j++)
        {
            trajet_precedent[i][j] = -1;
            trajet_avant_precedent[i][j] = -1;
        }
    }

    int pos_x = x_start, pos_y = y_start;
    int run_number = 1;
    int optimal_found = 0;
    int tentatives_blocage = 0; // Compteur pour les blocages consécutifs
    const int MAX_TENTATIVES_BLOCAGE = 3; // Maximum de blocages avant d'abandonner
    visite[x_start][y_start] = 1;

    SDL_Event e;
    int running = 1;

    printf("=== RECHERCHE DU CHEMIN OPTIMAL ===\n");
    printf("Départ : (%d,%d)\nArrivée : (%d,%d)\n", x_start, y_start, x_dest, y_dest);
    printf("Run %d - Début de l'exploration\n", run_number);

    while (running && !optimal_found)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                running = 0;
        }

        int resultat = explorer_pour_chemin_optimal(
            mur, mur_connu, visite,
            nbligne, nbcol,
            x_dest, y_dest,
            &pos_x, &pos_y);

        if (resultat == 1)
        {
            // Destination atteinte - Réinitialiser le compteur de blocages
            tentatives_blocage = 0;
            
            printf("Run %d - Destination atteinte! Position: (%d, %d)\n", run_number, pos_x, pos_y);

            // Calculer le trajet actuel
            int **trajet_actuel = chemin_dijkstra2(mur_connu, nbligne, nbcol, x_start, y_start, x_dest, y_dest);

            // Vérifier si on a le même trajet que les deux précédents
            if (run_number >= 3 && 
                comparer_trajets(trajet_actuel, trajet_precedent, nbligne, nbcol) &&
                comparer_trajets(trajet_precedent, trajet_avant_precedent, nbligne, nbcol))
            {
                optimal_found = 1;
                printf("*** MEME TRAJET DETECTE DEUX FOIS CONSECUTIVES! ***\n");
                printf("*** CHEMIN OPTIMAL TROUVE! ***\n");
                printf("Nombre de runs nécessaires : %d\n", run_number);
                
                // Libérer le trajet actuel
                for (int i = 0; i < nbligne; i++) free(trajet_actuel[i]);
                free(trajet_actuel);
            }
            else
            {
                // Vérifier si on a trouvé le chemin optimal par comparaison de distances
                if (chemin_optimal_trouve(mur_connu, mur, nbligne, nbcol, x_start, y_start, x_dest, y_dest))
                {
                    optimal_found = 1;
                    printf("*** CHEMIN OPTIMAL TROUVE PAR COMPARAISON DE DISTANCES! ***\n");
                    printf("Nombre de runs nécessaires : %d\n", run_number);
                    
                    // Libérer le trajet actuel
                    for (int i = 0; i < nbligne; i++) free(trajet_actuel[i]);
                    free(trajet_actuel);
                }
                else
                {
                    // Sauvegarder les trajets pour la prochaine comparaison
                    copier_trajet(trajet_precedent, trajet_avant_precedent, nbligne, nbcol);
                    copier_trajet(trajet_actuel, trajet_precedent, nbligne, nbcol);
                    
                    // Libérer le trajet actuel
                    for (int i = 0; i < nbligne; i++) free(trajet_actuel[i]);
                    free(trajet_actuel);

                    // Téléportation au point de départ pour le prochain run
                    pos_x = x_start;
                    pos_y = y_start;
                    run_number++;
                    printf("Run %d - Téléportation au départ, recherche continue...\n", run_number);
                }
            }
        }
        else if (resultat == -1)
        {
            // Exploration bloquée - Incrémenter le compteur
            tentatives_blocage++;
            printf("Run %d - Exploration bloquée! (Tentative %d/%d)\n", 
                   run_number, tentatives_blocage, MAX_TENTATIVES_BLOCAGE);

            if (tentatives_blocage >= MAX_TENTATIVES_BLOCAGE)
            {
                printf("*** TROP DE BLOCAGES CONSECUTIFS - ARRET DE L'EXPLORATION ***\n");
                printf("Il semble y avoir un problème avec la génération du labyrinthe.\n");
                running = 0;
            }
            else
            {
                // Stratégie de récupération : retourner au point de départ et continuer
                printf("Récupération : retour au point de départ pour un nouveau run\n");
                pos_x = x_start;
                pos_y = y_start;
                run_number++;
                printf("Run %d - Nouvelle tentative après blocage...\n", run_number);
                
                // Optionnel : ajouter un délai pour observer le problème
                SDL_Delay(1000);
            }
        }

        afficher_exploration_optimale(mur_connu, mur, visite, nbligne, nbcol,
                                      x_start, y_start, x_dest, y_dest,
                                      pos_x, pos_y, renderer,
                                      LARGEUR_FENETRE, HAUTEUR_FENETRE,
                                      run_number, optimal_found);

        SDL_Delay(optimal_found ? 50 : 100); // Plus lent quand optimal trouvé
    }

    if (optimal_found)
    {
        printf("=== CHEMIN OPTIMAL CONFIRME ===\n");
        printf("Le personnage connaît maintenant le chemin le plus court!\n");
    }
    else if (tentatives_blocage >= MAX_TENTATIVES_BLOCAGE)
    {
        printf("=== EXPLORATION INTERROMPUE ===\n");
        printf("Trop de blocages détectés. Vérifiez la génération du labyrinthe.\n");
    }

    printf("Appuyez sur une touche ou fermez la fenêtre pour quitter.\n");

    // Boucle finale d'attente
    while (running)
    {
        while (SDL_PollEvent(&e))
            if (e.type == SDL_QUIT)
                running = 0;
        SDL_Delay(100);
    }

    // Libérations mémoire
    for (int i = 0; i < nbligne; i++)
    {
        free(mur[i]);
        free(mur_connu[i]);
        free(visite[i]);
        free(trajet_precedent[i]);
        free(trajet_avant_precedent[i]);
    }
    free(mur);
    free(mur_connu);
    free(visite);
    free(trajet_precedent);
    free(trajet_avant_precedent);
    libere_graphe_aretes(g);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return EXIT_SUCCESS;
}