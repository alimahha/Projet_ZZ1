#include "jeu.h"
#include "../AlgoPrincipal/algo.h"

int **calculcheminretour(int **mur_connu,int **visite){
    
}


int main()
{
    // unsigned int graine = (unsigned int)time(NULL);
    // srand(graine);

    // // Ouverture du fichier en mode ajout
    // FILE *fichier = fopen("graine.txt", "a");
    // if (fichier == NULL)
    // {
    //     perror("Erreur lors de l'ouverture du fichier");
    //     return 1;
    // }

    // // Écriture de la graine dans le fichier
    // fprintf(fichier, "%u\n", graine);
    // fclose(fichier);
    srand(time(NULL));
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS);

    SDL_Window *window = SDL_CreateWindow("Jeu", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 100, 100, SDL_WINDOW_RESIZABLE);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    int nbligne = 10;
    int nbcol = 20;
    input_state inputs = {0, 0, 0, 0};

    graphe_aretes *graphe = genere_graphe_laby(nbcol, nbligne);
    Kruskal_p(graphe, &graphe->nb_aretes, 0.1);
    genere_graphe_aretes(graphe);

    // Initialisation des cartes
    int **mur_reel = Creatematrix(graphe, nbcol, nbligne);
    // ajouterPoidsTerrain(mur_reel, nbligne, nbcol);

    // Carte connue par l'éclaireur (initialement vide sauf terrains)
    int **mur_connu = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++)
    {
        mur_connu[i] = calloc(nbcol, sizeof(int));
    }
    copier_terrains(mur_reel, mur_connu, nbligne, nbcol);

    // Carte des cases visitées
    int **visite = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++)
    {
        visite[i] = calloc(nbcol, sizeof(int));
    }

    int basex = 9; // base des voleurs
    int basey = 19;

    // Initialisation de l'éclaireur avec vitesse
    car *eclaireur = malloc(sizeof(car));
    eclaireur->x = basex; // ← COMMENCER À LA BASE
    eclaireur->y = basey; // ← COMMENCER À LA BASE
    eclaireur->display_x = (float)eclaireur->x;
    eclaireur->display_y = (float)eclaireur->y;
    eclaireur->orientation = 0;
    eclaireur->is_moving = 0;
    eclaireur->animation_frame = 0;
    eclaireur->speed = 5;
    visite[eclaireur->x][eclaireur->y] = 1;
    eclaireur->count = 0;

    // Initialiser le chemin de retour à NULL
    eclaireur->chemin = NULL;

    // Initialisation du joueur avec vitesse
    car *mycar = malloc(sizeof(car));
    mycar->x = 0;
    mycar->y = 0;
    mycar->display_x = (float)mycar->x;
    mycar->display_y = (float)mycar->y;
    mycar->orientation = 0;
    mycar->is_moving = 0;
    mycar->animation_frame = 0;
    mycar->speed = 10;

    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;

    // Variables pour contrôler l'exploration
    int exploration_active = 1;
    int exploration_terminee = 0;
    int iteration_count = 0;
    int attendre_fin_animation = 0;
    int gobase = 0;

    printf("🚀 DÉBUT JEU: Base=(%d,%d), Joueur=(%d,%d), Éclaireur=(%d,%d)\n",
           basex, basey, mycar->x, mycar->y, eclaireur->x, eclaireur->y);
    afficheMatriceUTF8(mur_reel, nbcol, nbligne, mycar->x, mycar->y, eclaireur->x, eclaireur->y);
    while (program_on)
    {
        iteration_count++;

        // Gestion des événements
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                program_on = SDL_FALSE;
            else if (event.type == SDL_KEYDOWN)
            {
                switch (event.key.keysym.sym)
                {
                case SDLK_ESCAPE:
                    program_on = SDL_FALSE;
                    break;
                case SDLK_RIGHT:
                    inputs.right_pressed = 1;
                    break;
                case SDLK_UP:
                    inputs.up_pressed = 1;
                    break;
                case SDLK_LEFT:
                    inputs.left_pressed = 1;
                    break;
                case SDLK_DOWN:
                    inputs.down_pressed = 1;
                    break;
                }
            }
            else if (event.type == SDL_KEYUP)
            {
                switch (event.key.keysym.sym)
                {
                case SDLK_RIGHT:
                    inputs.right_pressed = 0;
                    break;
                case SDLK_UP:
                    inputs.up_pressed = 0;
                    break;
                case SDLK_LEFT:
                    inputs.left_pressed = 0;
                    break;
                case SDLK_DOWN:
                    inputs.down_pressed = 0;
                    break;
                }
            }
        }

        // Traitement des mouvements du joueur
        if (!mycar->is_moving)
        {
            if (inputs.right_pressed)
                start_move(mycar, 3, mur_reel, nbligne, nbcol);
            else if (inputs.up_pressed)
                start_move(mycar, 0, mur_reel, nbligne, nbcol);
            else if (inputs.left_pressed)
                start_move(mycar, 1, mur_reel, nbligne, nbcol);
            else if (inputs.down_pressed)
                start_move(mycar, 2, mur_reel, nbligne, nbcol);
        }

        // MISE À JOUR DYNAMIQUE DES VITESSES SELON LE TERRAIN
        if (mur_reel[eclaireur->x][eclaireur->y] & HERBE)
        {
            eclaireur->speed = 3;
        }
        else if (mur_reel[eclaireur->x][eclaireur->y] & EAU)
        {
            eclaireur->speed = 1;
        }
        else
        {
            eclaireur->speed = 5;
        }

        if (mur_reel[mycar->x][mycar->y] & HERBE)
        {
            mycar->speed = 8;
        }
        else if (mur_reel[mycar->x][mycar->y] & EAU)
        {
            mycar->speed = 16;
        }
        else
        {
            mycar->speed = 4;
        }

        // Mettre à jour les animations
        update_animation(mycar);
        update_animation(eclaireur);

        // Vérifier la collision
        if (eclaireur->x == mycar->x && eclaireur->y == mycar->y && !gobase)
        {

            // Libérer l'ancien chemin s'il existe
            if (eclaireur->chemin)
            {
                for (int i = 0; i < nbligne; i++)
                {
                    free(eclaireur->chemin[i]);
                }
                free(eclaireur->chemin);
                eclaireur->chemin = NULL;
            }

            // Créer une carte modifiée où les cases non visitées sont bloquées
            int **newmur = malloc(nbligne * sizeof(int *));
            for (int i = 0; i < nbligne; i++)
            {
                newmur[i] = malloc(nbcol * sizeof(int));
                for (int j = 0; j < nbcol; j++)
                {
                    // Copier les murs connus
                    newmur[i][j] = mur_connu[i][j];

                    // Si case non visitée, la bloquer complètement
                    if (!visite[i][j])
                    {
                        newmur[i][j] |= (HAUT | BAS | GAUCHE | DROIT);
                    }
                }
            }

            eclaireur->chemin = chemin_dijkstra2(newmur, nbligne, nbcol,
                                                 basex, basey, eclaireur->x, eclaireur->y);
            affiche_matrice(eclaireur->chemin, nbligne, nbcol);
            // Libérer la matrice temporaire
            for (int i = 0; i < nbligne; i++)
            {
                free(newmur[i]);
            }
            free(newmur);

            if (eclaireur->chemin && eclaireur->chemin[eclaireur->x][eclaireur->y] != -1)
            {
                int max_value = eclaireur->chemin[eclaireur->x][eclaireur->y];

                for (int i = 0; i < nbligne; i++)
                {
                    for (int j = 0; j < nbcol; j++)
                    {
                        if (eclaireur->chemin[i][j] != -1)
                        {
                            eclaireur->chemin[i][j] = max_value - eclaireur->chemin[i][j];
                        }
                    }
                }

                gobase = 1;
            }
            else
            {
                eclaireur->chemin = malloc(nbligne * sizeof(int *));
                for (int i = 0; i < nbligne; i++)
                {
                    eclaireur->chemin[i] = malloc(nbcol * sizeof(int));
                    for (int j = 0; j < nbcol; j++)
                    {
                        eclaireur->chemin[i][j] = -1;
                    }
                }

                // Créer un chemin Manhattan simple vers la base
                int step = 0;
                int curr_x = eclaireur->x;
                int curr_y = eclaireur->y;
                eclaireur->chemin[curr_x][curr_y] = step++;

                // Se déplacer vers la base (chemin Manhattan)
                while (curr_x != basex || curr_y != basey)
                {
                    if (curr_x < basex)
                        curr_x++;
                    else if (curr_x > basex)
                        curr_x--;
                    else if (curr_y < basey)
                        curr_y++;
                    else if (curr_y > basey)
                        curr_y--;

                    if (curr_x >= 0 && curr_x < nbligne && curr_y >= 0 && curr_y < nbcol)
                    {
                        eclaireur->chemin[curr_x][curr_y] = step++;
                    }
                }
                gobase = 1;
            }
        }

        // === RETOUR À LA BASE AVEC DIJKSTRA ===
        if (gobase == 1 && !eclaireur->is_moving)
        {
            // Vérifier si on est à la base
            if (eclaireur->x == basex && eclaireur->y == basey)
            {
                gobase = 0;
                eclaireur->count = 0;
                affiche_matrice(eclaireur->chemin, nbligne, nbcol);
                // Libérer le chemin de retour précédent
                if (eclaireur->chemin)
                {
                    for (int i = 0; i < nbligne; i++)
                    {
                        free(eclaireur->chemin[i]);
                    }
                    free(eclaireur->chemin);
                    eclaireur->chemin = NULL;
                }

                // Réinitialiser l'exploration
                exploration_terminee = 0;
                exploration_active = 1;

                // Réinitialiser les cases visitées pour nouvelle exploration
                for (int i = 0; i < nbligne; i++)
                {
                    for (int j = 0; j < nbcol; j++)
                    {
                        visite[i][j] = 0;
                    }
                }
                visite[eclaireur->x][eclaireur->y] = 1;
            }
            else
            {
                // APPLIQUER LES MOUVEMENTS DU DIJKSTRA AVEC VÉRIFICATION DES MURS
                if (eclaireur->chemin != NULL)
                {
                    int current_step = eclaireur->chemin[eclaireur->x][eclaireur->y];
                    int next_step = current_step + 1;
                    int moved = 0;

                    // Directions possibles
                    int dx[4] = {-1, 1, 0, 0}; // Nord, Sud, Ouest, Est
                    int dy[4] = {0, 0, -1, 1};
                    int directions[4] = {0, 2, 1, 3};             // Correspondance avec start_move
                    int murs_dir[4] = {HAUT, BAS, GAUCHE, DROIT}; // Directions des murs

                    // Chercher la prochaine case dans le chemin optimal
                    for (int d = 0; d < 4; d++)
                    {
                        int nx = eclaireur->x + dx[d];
                        int ny = eclaireur->y + dy[d];

                        // Vérifier les limites
                        if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol)
                        {
                            // Si cette case est la suivante dans le chemin
                            if (eclaireur->chemin[nx][ny] == next_step)
                            {

                                // VÉRIFICATION CRUCIALE: Y a-t-il un mur qui bloque ce mouvement ?
                                if (mur_reel[eclaireur->x][eclaireur->y] & murs_dir[d])
                                {

                                    // Mettre à jour la connaissance des murs
                                    mur_connu[eclaireur->x][eclaireur->y] |= murs_dir[d];

                                    // Recalculer le chemin avec cette nouvelle information

                                    // Libérer l'ancien chemin
                                    for (int i = 0; i < nbligne; i++)
                                    {
                                        free(eclaireur->chemin[i]);
                                    }
                                    free(eclaireur->chemin);

                                    // Recalculer avec les murs mis à jour
                                    int **newmur2 = malloc(nbligne * sizeof(int *));
                                    for (int i = 0; i < nbligne; i++)
                                    {
                                        newmur2[i] = malloc(nbcol * sizeof(int));
                                        for (int j = 0; j < nbcol; j++)
                                        {
                                            newmur2[i][j] = mur_connu[i][j]; // Murs connus mis à jour
                                            if (!visite[i][j])
                                            {
                                                newmur2[i][j] |= (HAUT | BAS | GAUCHE | DROIT);
                                            }
                                        }
                                    }

                                    eclaireur->chemin = chemin_dijkstra2(newmur2, nbligne, nbcol,
                                                                         basex, basey, eclaireur->x, eclaireur->y);

                                    // Libérer la matrice temporaire
                                    for (int i = 0; i < nbligne; i++)
                                    {
                                        free(newmur2[i]);
                                    }
                                    free(newmur2);

                                    if (eclaireur->chemin && eclaireur->chemin[eclaireur->x][eclaireur->y] != -1)
                                    {
                                        // Inverser le nouveau chemin
                                        int max_val = eclaireur->chemin[eclaireur->x][eclaireur->y];
                                        for (int i = 0; i < nbligne; i++)
                                        {
                                            for (int j = 0; j < nbcol; j++)
                                            {
                                                if (eclaireur->chemin[i][j] != -1)
                                                {
                                                    eclaireur->chemin[i][j] = max_val - eclaireur->chemin[i][j];
                                                }
                                            }
                                        }
                                        gobase = 0;
                                    }

                                    moved = 1; // Considérer comme traité pour cette itération
                                    break;
                                }
                                else
                                {
                                    // Pas de mur, mouvement possible
                                    start_move(eclaireur, directions[d], mur_reel, nbligne, nbcol);
                                    moved = 1;
                                    break;
                                }
                            }
                        }
                    }

                    if (!moved)
                    {
                        printf("⚠️ ERREUR: Impossible de trouver le prochain pas!\n");
                        printf("Matrice chemin autour de (%d,%d):\n", eclaireur->x, eclaireur->y);
                        for (int i = eclaireur->x - 1; i <= eclaireur->x + 1; i++)
                        {
                            for (int j = eclaireur->y - 1; j <= eclaireur->y + 1; j++)
                            {
                                if (i >= 0 && i < nbligne && j >= 0 && j < nbcol)
                                {
                                    printf("%3d ", eclaireur->chemin[i][j]);
                                }
                                else
                                {
                                    printf("  X ");
                                }
                            }
                            printf("\n");
                        }

                        // Debug: État des murs autour
                        printf("État des murs en (%d,%d): ", eclaireur->x, eclaireur->y);
                        if (mur_reel[eclaireur->x][eclaireur->y] & HAUT)
                            printf("HAUT ");
                        if (mur_reel[eclaireur->x][eclaireur->y] & BAS)
                            printf("BAS ");
                        if (mur_reel[eclaireur->x][eclaireur->y] & GAUCHE)
                            printf("GAUCHE ");
                        if (mur_reel[eclaireur->x][eclaireur->y] & DROIT)
                            printf("DROIT ");
                        printf("\n");

                        gobase = 0; // Arrêter le retour en cas d'erreur
                    }
                }
                else
                {
                    printf("⚠️ ERREUR: Aucun chemin de retour calculé!\n");
                    gobase = 0;
                }
            }
        }
        // === EXPLORATION ===
        else if (exploration_active && !exploration_terminee)
        {
            if (eclaireur->is_moving)
            {
                attendre_fin_animation = 1;
            }
            else if (attendre_fin_animation)
            {
                attendre_fin_animation = 0;

                if (eclaireur->x == mycar->x && eclaireur->y == mycar->y)
                {
                    exploration_terminee = 1;
                    gobase = 1;
                }
            }
            else
            {
                int resultat = explorer_une_iteration(mur_reel, mur_connu, visite,
                                                      nbligne, nbcol, mycar->x, mycar->y,
                                                      eclaireur);

                // ENREGISTRER LE CHEMIN SEULEMENT LORS DU MOUVEMENT
                if (resultat == 0)
                { // Mouvement effectué
                    eclaireur->count++;
                }

                switch (resultat)
                {
                case 1: // Destination atteinte (ne devrait plus arriver ici à cause de la collision)

                    gobase = 1;
                    break;
                case -1:
                    exploration_terminee = 1;
                    break;
                case 2:

                    break;
                }
            }
        }

        // Affichage périodique
        if (iteration_count % 10 == 0)
        {
            afficheMatriceUTF8(mur_reel, nbcol, nbligne, mycar->x, mycar->y, eclaireur->x, eclaireur->y);
        }

        SDL_Delay(16); // Ralenti pour debug
    }

    // Nettoyage
    libere_graphe_aretes(graphe);
    libere_matrice(mur_reel, nbligne);

    for (int i = 0; i < nbligne; i++)
    {
        free(mur_connu[i]);
        free(visite[i]);
    }
    free(mur_connu);
    free(visite);

    // Libérer le chemin s'il existe
    if (eclaireur->chemin)
    {
        for (int i = 0; i < nbligne; i++)
        {
            free(eclaireur->chemin[i]);
        }
        free(eclaireur->chemin);
    }

    free(eclaireur);
    free(mycar);

    if (renderer)
        SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}