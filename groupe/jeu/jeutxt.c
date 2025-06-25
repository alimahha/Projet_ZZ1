#include "jeu.h"
#include "../AlgoPrincipal/algo.h"
#include "../AlgoPrincipal/algo2.h"
int **calculcheminretour(int **mur_reel, int **visite, int nbligne, int nbcol, int departx, int departy, int arrivx, int arrivy)
{
    int **newmur = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++)
    {
        newmur[i] = malloc(nbcol * sizeof(int));
        for (int j = 0; j < nbcol; j++)
        {
            newmur[i][j] = mur_reel[i][j];
            if (!visite[i][j])
            {
                newmur[i][j] |= (HAUT | BAS | GAUCHE | DROIT);
            }
        }
    }

    int **chemin = a_star(newmur, nbligne, nbcol,
                          departx, departy, arrivx, arrivy,
                          heuristique_euclidienne, visite);
    affiche_matrice(chemin,nbligne,nbcol);
    for (int i = 0; i < nbligne; i++)
    {
        free(newmur[i]);
    }
    free(newmur);
    return chemin;
}

void moovebotdstknown(int **mur_connu, int **mur_reel, int **visite, car *eclaireur, int nbligne, int nbcol, int basex, int basey, int bankx, int banky, int *gobase, int *exploration_active, int *exploration_terminee, int *attendre_fin_animation)
{
    if (eclaireur->x == bankx && eclaireur->y == banky && !*gobase)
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

        eclaireur->chemin = calculcheminretour(mur_reel, visite, nbligne, nbcol, eclaireur->x, eclaireur->y, basex, basey);

        // afficheMatriceUTF8(mur_connu,nbcol,nbligne,basex, basey, eclaireur->x, eclaireur->y); //pour du debug on peut supprimer
        //  afficheMatriceUTF8(mur_reel,nbcol,nbligne,basex, basey, eclaireur->x, eclaireur->y);
        // printf("matrice du chemin retour\n");
        // affiche_matrice(eclaireur->chemin, nbligne, nbcol);
        *gobase = 1;
    }

    // === RETOUR À LA BASE AVEC A* SUR LES CASE VISITE ===
    if (*gobase == 1 && !eclaireur->is_moving)
    {
        // Vérifier si on est à la base
        if (eclaireur->x == basex && eclaireur->y == basey)
        {
            *gobase = 0;
            eclaireur->count = 0;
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
            *exploration_terminee = 0;
            *exploration_active = 1;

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
            // APPLIQUER LES MOUVEMENTS DU A*
            if (eclaireur->chemin != NULL)
            {
                int current_step = eclaireur->chemin[eclaireur->x][eclaireur->y];
                int next_step = current_step - 1;

                // Directions possibles
                int dx[4] = {-1, 1, 0, 0}; // Nord, Sud, Ouest, Est
                int dy[4] = {0, 0, -1, 1};
                int directions[4] = {0, 2, 1, 3}; // Correspondance avec start_move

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
                            start_move(eclaireur, directions[d], mur_reel, nbligne, nbcol);
                            break;
                        }
                    }
                }
            }
        }
    }
    // === EXPLORATION ===
    else if (*exploration_active && !*exploration_terminee)
    {
        if (eclaireur->is_moving)
        {
            *attendre_fin_animation = 1;
        }
        else if (*attendre_fin_animation)
        {
            *attendre_fin_animation = 0;

            if (eclaireur->x == bankx && eclaireur->y == banky)
            {
                *exploration_terminee = 1;
                *gobase = 1;
            }
        }
        else
        {
            int resultat = explorer_une_iteration(mur_reel, mur_connu, visite,
                                                  nbligne, nbcol, bankx, banky,
                                                  eclaireur);

            // ENREGISTRER LE CHEMIN SEULEMENT LORS DU MOUVEMENT
            if (resultat == 0)
            { // Mouvement effectué
                eclaireur->count++;
            }

            switch (resultat)
            {
            case 1: // Destination atteinte (ne devrait plus arriver ici à cause de la collision)

                *gobase = 1;
                break;
            case -1:
                *exploration_terminee = 1;
                break;
            case 2:

                break;
            }
        }
    }
}

car *initcar(int x, int y, int speed)
{
    car *new = malloc(sizeof(car));
    new->x = x;
    new->y = y;
    new->orientation = 0;
    new->chemin = NULL;
    new->count = 0;
    new->is_moving = 0;
    new->target_x = x;
    new->target_y = y;
    new->animation_frame = 0;
    new->display_x = 0;
    new->display_y = 0;
    new->speed = speed;
    return new;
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
    // fclose(fichier); //recup graine pour debug
    srand(time(NULL));
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS);

    SDL_Window *window = SDL_CreateWindow("Jeu", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 100, 100, SDL_WINDOW_RESIZABLE);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    int nbligne = 6;
    int nbcol = 6;
    input_state inputs = {0, 0, 0, 0};

    graphe_aretes *graphe = genere_graphe_laby(nbcol, nbligne);
    Kruskal_p(graphe, &graphe->nb_aretes, 0.1);
    genere_graphe_aretes(graphe);

    // Initialisation des cartes
    int **mur_reel = Creatematrix(graphe, nbcol, nbligne);
    ajouterPoidsTerrain(mur_reel, nbligne, nbcol);

    // Carte connue par l'éclaireur (initialement vide sauf terrains)
    int **mur_connu = malloc(nbligne * sizeof(int *));
    int **visite = malloc(nbligne * sizeof(int *));
    int **compteur_traversees = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++)
    {
        mur_connu[i] = calloc(nbcol, sizeof(int));
        visite[i] = calloc(nbcol, sizeof(int));
        compteur_traversees[i] = calloc(nbcol, sizeof(int));
    }
    copier_terrains(mur_reel, mur_connu, nbligne, nbcol);

    int basex = 5; // base des voleurs
    int basey = 5;

    // Initialisation de l'éclaireur avec vitesse

    car *eclaireur = initcar(basex, basey, 5);
    visite[eclaireur->x][eclaireur->y] = 1;
    int caralive = 1;
    int bankx = 0;
    int banky = 0;
    int etat = 0; // c'est l'etat lorsqu'on cherche ou est la banque 0 on est en train de la chercher et 1 on l'a trouvé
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
    int gobasealgo1=0;
    struct bst *O = NULL;
    O = bstInsert(O, coords_to_key(eclaireur->x, eclaireur->y, nbcol));

    printf("🚀 DÉBUT JEU: Base=(%d,%d), Joueur=(%d,%d), Éclaireur=(%d,%d)\n",
           basex, basey, mycar->x, mycar->y, eclaireur->x, eclaireur->y);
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
        if (etat == 0)
        {
            int newx = eclaireur->x;
            int newy = eclaireur->y;
            etat = effectuer_mouvement_voiture(mur_reel, mur_connu, visite, compteur_traversees, &O, nbligne, nbcol, bankx, banky, &newx, &newy);
            if (newx - eclaireur->x == 1)
            { // deplacement bas
                start_move(eclaireur, 2, mur_reel, nbligne, nbcol);
            }
            else if (newx - eclaireur->x == -1)
            { // deplacement haut
                start_move(eclaireur, 0, mur_reel, nbligne, nbcol);
            }
            else if (newy - eclaireur->y == 1)
            { // deplacement droit
                start_move(eclaireur, 3, mur_reel, nbligne, nbcol);
            }
            else
            {
                start_move(eclaireur, 1, mur_reel, nbligne, nbcol);
            }
            if (etat) //on a trouvé la banque
            {
                printf("🏦 BANQUE TROUVÉE à (%d,%d) - Calcul du chemin retour\n", bankx, banky);
                visite[bankx][banky]=1;
                eclaireur->chemin = calculcheminretour(mur_reel, visite, nbligne, nbcol, eclaireur->x, eclaireur->y, basex, basey);
                gobasealgo1 = 1; // on fait le chemin retour après l'algo 1
                
                // NE PAS supprimer les connaissances maintenant - on les garde pour le retour
                printf("🔄 Début du retour vers la base\n");
            }
        }
        
        // RETOUR VERS LA BASE APRÈS ALGORITHME 1
        if (gobasealgo1 && !eclaireur->is_moving) // AJOUT de la condition !is_moving
        {
            if (eclaireur->x == basex && eclaireur->y == basey)
            {
                printf("🏠 RETOUR À LA BASE TERMINÉ - Préparation algorithme 2\n");
                gobasealgo1 = 0;
                
                // Maintenant on peut supprimer les connaissances et préparer l'algo 2
                for (int i = 0; i < nbligne; i++)
                {
                    for (int j = 0; j < nbcol; j++)
                    {
                        visite[i][j] = 0;
                        mur_connu[i][j] = 0;
                    }
                }
                
                // Copier à nouveau les terrains dans mur_connu
                copier_terrains(mur_reel, mur_connu, nbligne, nbcol);
                
                // Réinitialiser les variables pour l'algorithme 2
                visite[eclaireur->x][eclaireur->y] = 1;
                exploration_active = 1;
                exploration_terminee = 0;
                gobase = 0;
                attendre_fin_animation = 0;
                
                // Libérer l'ancien chemin
                if (eclaireur->chemin)
                {
                    for (int i = 0; i < nbligne; i++)
                    {
                        free(eclaireur->chemin[i]);
                    }
                    free(eclaireur->chemin);
                    eclaireur->chemin = NULL;
                }
                
                printf("🚀 ALGORITHME 2 PRÊT - Exploration vers banque (%d,%d)\n", bankx, banky);
            }
            else if (eclaireur->chemin != NULL)
            {
                int current_step = eclaireur->chemin[eclaireur->x][eclaireur->y];
                int next_step = current_step - 1;

                // Directions possibles
                int dx[4] = {-1, 1, 0, 0}; // Nord, Sud, Ouest, Est
                int dy[4] = {0, 0, -1, 1};
                int directions[4] = {0, 2, 1, 3}; // Correspondance avec start_move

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
                            start_move(eclaireur, directions[d], mur_reel, nbligne, nbcol);
                            break;
                        }
                    }
                }
            }
        }
        
        // ALGORITHME 2 - SEULEMENT si pas de retour en cours
        if (caralive && etat && !gobasealgo1)  // ← AJOUT de !gobasealgo1
        {
            moovebotdstknown(mur_connu, mur_reel, visite, eclaireur, nbligne, nbcol, basex, basey, bankx, banky, &gobase, &exploration_active, &exploration_terminee, &attendre_fin_animation);
        }
        // Affichage périodique
        if (iteration_count % 10 == 0)
        {
            if (caralive)
            {
                afficheMatriceUTF8(mur_connu, nbcol, nbligne, mycar->x, banky, eclaireur->x, eclaireur->y);
            }
            else
            {
                afficheMatriceUTF8(mur_reel, nbcol, nbligne, mycar->x, mycar->y, -1,-1);
            }
        }

        if (mycar->x == eclaireur->x && mycar->y == eclaireur->y)
        {
            caralive = 1;
        }

        SDL_Delay(16); // Ralenti pour debug
    }

    // Nettoyage
    libere_graphe_aretes(graphe);
    libere_matrice(mur_reel, nbligne);
    libere_matrice(mur_connu, nbligne);
    libere_matrice(visite, nbligne);
    libere_matrice(compteur_traversees, nbligne);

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