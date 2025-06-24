#include "jeu.h"

int main()
{
    srand(time(NULL));
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS);

    SDL_Window *window = SDL_CreateWindow("Jeu", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 100, 100, SDL_WINDOW_RESIZABLE);

    int nbligne = 15;
    int nbcol = 15;
    input_state inputs = {0, 0, 0, 0};

    graphe_aretes *graphe = genere_graphe_laby(nbcol, nbligne);
    Kruskal_p(graphe, &graphe->nb_aretes, 0.5);
    genere_graphe_aretes(graphe);

    car *eclaireur = malloc(sizeof(car));
    eclaireur->x = nbligne - 1;
    eclaireur->y = nbcol - 1;
    eclaireur->display_x = (float)eclaireur->x;
    eclaireur->display_y = (float)eclaireur->y;
    eclaireur->orientation = 0;
    eclaireur->is_moving = 0;
    eclaireur->animation_frame = 0;

    car *mycar = malloc(sizeof(car));
    mycar->x = 0;
    mycar->y = 0;
    mycar->display_x = (float)mycar->x;
    mycar->display_y = (float)mycar->y;
    mycar->orientation = 0;
    mycar->is_moving = 0;
    mycar->animation_frame = 0;
    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;
    int speedeclaireur = 16;
    int speedcar = 16;

    int **mur = Creatematrix(graphe, nbcol, nbligne);
    int *visited = NULL;
    ajouterPoidsTerrain(mur, nbligne, nbcol);
    int **path = a_star(mur, nbligne, nbcol, eclaireur->x, eclaireur->y,  mycar->x, mycar->y, heuristique_manhattan, &visited);
    if (!path || path[eclaireur->x][eclaireur->y] < 0)
    {
        affiche_matrice(path, nbligne, nbcol);
        printf("\n %d\n", path[eclaireur->x][eclaireur->y]);
        return EXIT_FAILURE;
    }

    while (program_on)
    {
        afficheMatriceUTF8(mur, nbcol, nbligne, eclaireur->x, eclaireur->y, mycar->x, mycar->y, path);
        if (path)
        {
            // Libérer l'ancien chemin
            for (int i = 0; i < nbligne; i++)
            {
                free(path[i]);
            }
            free(path);
            free(visited);
            visited = NULL;
        }
        path = a_star(mur, nbligne, nbcol, eclaireur->x, eclaireur->y, mycar->x, mycar->y, heuristique_manhattan, &visited);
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

        // Traitement des mouvements basé sur l'état des touches
        // Seulement si la voiture n'est pas déjà en mouvement
        if (!mycar->is_moving)
        {
            if (inputs.right_pressed)
                start_move(mycar, 3, mur, nbligne, nbcol); // Est
            else if (inputs.up_pressed)
                start_move(mycar, 0, mur, nbligne, nbcol); // Nord
            else if (inputs.left_pressed)
                start_move(mycar, 1, mur, nbligne, nbcol); // Ouest
            else if (inputs.down_pressed)
                start_move(mycar, 2, mur, nbligne, nbcol); // Sud
        }

        // Mettre à jour les animations
        update_animation(mycar,speedcar);
        update_animation(eclaireur,speedeclaireur);

        // Gestion de la vitesse selon le terrain
        if (mur[eclaireur->x][eclaireur->y] & HERBE)
            speedeclaireur = 4;
        else if (mur[eclaireur->x][eclaireur->y] & EAU)
            speedeclaireur = 4;
        else
            speedeclaireur = 16;

        if (mur[mycar->x][mycar->y] & HERBE)
            speedcar = 8;
        else if (mur[mycar->x][mycar->y] & EAU)
            speedcar = 16;
        else
            speedcar = 4;

        // Vérifier la collision
        if (eclaireur->x == mycar->x && eclaireur->y == mycar->y)
        {
            printf("PERDU!\n");
            exit(0);
        }

        // Mouvement automatique de l'éclaireur (seulement s'il n'est pas en mouvement)
        if (!eclaireur->is_moving && path[eclaireur->x][eclaireur->y] >= 0)
        {
            // Logique de mouvement de l'éclaireur basée sur A*
            if (eclaireur->x > 0 && path[eclaireur->x - 1] && path[eclaireur->x][eclaireur->y] == path[eclaireur->x - 1][eclaireur->y] + 1)
            {
                start_move(eclaireur, 0, mur, nbligne, nbcol); // Nord
            }
            else if (eclaireur->y < nbcol - 1 && path[eclaireur->x][eclaireur->y + 1] >= 0 && path[eclaireur->x][eclaireur->y] == path[eclaireur->x][eclaireur->y + 1] + 1)
            {
                start_move(eclaireur, 3, mur, nbligne, nbcol); // Est
            }
            else if (eclaireur->x < nbligne - 1 && path[eclaireur->x + 1] && path[eclaireur->x][eclaireur->y] == path[eclaireur->x + 1][eclaireur->y] + 1)
            {
                start_move(eclaireur, 2, mur, nbligne, nbcol); // Sud
            }
            else if (eclaireur->y > 0 && path[eclaireur->x][eclaireur->y - 1] >= 0 && path[eclaireur->x][eclaireur->y] == path[eclaireur->x][eclaireur->y - 1] + 1)
            {
                start_move(eclaireur, 1, mur, nbligne, nbcol); // Ouest
            }
        }
        SDL_Delay(100);
    }

    // Nettoyage final
    if (path)
    {
        for (int i = 0; i < nbligne; i++)
        {
            free(path[i]);
        }
        free(path);
    }
    if (visited)
    {
        free(visited);
    }

    libere_graphe_aretes(graphe);
    libere_matrice(mur, nbligne);
    free(eclaireur);
    free(mycar);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}