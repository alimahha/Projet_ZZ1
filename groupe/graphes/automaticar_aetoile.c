#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "partition.h"
#include "graphe_adjacence.h"
#include "graphe_aretes.h"
#include "affichage.h"
#include "../parcoursgraphe/bfs.h"

#define SPEED 16
#define OFFSET_EPSILON 15

SDL_Renderer *affichecar_animated_game(int nbcol, int nbligne, SDL_Renderer *renderer,
                                       int window_width, int window_height,
                                       car *mycar, SDL_Texture *texture, int vehicle_type)
{
    int cell_width = window_width / nbcol;
    int cell_height = window_height / nbligne;

    // Utiliser la position d'affichage interpolée
    int center_x = (int)(mycar->display_y * cell_width + cell_width / 2);
    int center_y = (int)(mycar->display_x * cell_height + cell_height / 2);

    // Taille de la voiture selon le type
    int car_width, car_height;

    if (vehicle_type == 0) // Police (joueur)
    {
        car_width = cell_width / 1.2; // Division par 1.2 pour la police
        car_height = cell_height / 1.2;
    }
    else // Éclaireurs (militaire et civil)
    {
        car_width = cell_width / 2; // Division par 2 pour les éclaireurs
        car_height = cell_height / 2;
    }

    // Rectangle de destination
    SDL_Rect dest_rect = {
        center_x - car_width / 2,
        center_y - car_height / 2,
        car_width,
        car_height};

    SDL_RenderCopy(renderer, texture, NULL, &dest_rect);
    return renderer;
}
void start_move(car *mycar, int direction, int **mur, int nbligne, int nbcol)
{
    // Ne pas démarrer un nouveau mouvement si déjà en cours
    if (mycar->is_moving)
        return;

    if (!can_move(mur, mycar->x, mycar->y, direction, nbligne, nbcol))
    {
        return;
    }

    // Définir la destination
    mycar->target_x = mycar->x;
    mycar->target_y = mycar->y;

    switch (direction)
    {
    case 0: // Nord
        mycar->target_x = mycar->x - 1;
        mycar->orientation = 0;
        break;
    case 1: // Ouest
        mycar->target_y = mycar->y - 1;
        mycar->orientation = 1;
        break;
    case 2: // Sud
        mycar->target_x = mycar->x + 1;
        mycar->orientation = 2;
        break;
    case 3: // Est
        mycar->target_y = mycar->y + 1;
        mycar->orientation = 3;
        break;
    }

    // Démarrer l'animation
    mycar->is_moving = 1;
    mycar->animation_frame = 0;
    mycar->display_x = (float)mycar->x;
    mycar->display_y = (float)mycar->y;
}

// Fonction pour mettre à jour l'animation
void update_animation_game(car *mycar, int vitesse)
{
    if (!mycar->is_moving)
        return;

    mycar->animation_frame++;

    // Interpolation linéaire entre position actuelle et destination
    float progress = (float)mycar->animation_frame / (float)vitesse;

    mycar->display_x = mycar->x + (mycar->target_x - mycar->x) * progress;
    mycar->display_y = mycar->y + (mycar->target_y - mycar->y) * progress;

    // Animation terminée ?
    if (mycar->animation_frame >= vitesse)
    {
        mycar->x = mycar->target_x;
        mycar->y = mycar->target_y;
        mycar->display_x = (float)mycar->x;
        mycar->display_y = (float)mycar->y;
        mycar->is_moving = 0;
        mycar->animation_frame = 0;
    }
}
int can_move(int **mur, int from_x, int from_y, int direction, int nbligne, int nbcol)
{
    // Vérifier les limites du labyrinthe
    switch (direction)
    {
    case 0: // Nord (haut)
        if (from_x <= 0)
            return 0;
        return !(mur[from_x][from_y] & HAUT);
    case 1: // Ouest (gauche)
        if (from_y <= 0)
            return 0;
        return !(mur[from_x][from_y] & GAUCHE);
    case 2: // Sud (bas)
        if (from_x >= nbligne - 1)
            return 0;
        return !(mur[from_x][from_y] & BAS);
    case 3: // Est (droite)
        if (from_y >= nbcol - 1)
            return 0;
        return !(mur[from_x][from_y] & DROIT);
    }
    return 0;
}

int main()
{
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);
    srand(time(NULL));
    int nbligne = 10;
    int nbcol = 10;
    graphe_aretes *graphe = genere_graphe_laby(nbcol, nbligne);
    Kruskal_p(graphe, &graphe->nb_aretes, 0.5);
    genere_graphe_aretes(graphe);
    SDL_Window *windowtiles = SDL_CreateWindow("labyrinthe_tuiles", 100, 100, 800, 800, SDL_WINDOW_RESIZABLE);
    if (!windowtiles)
    {
        fprintf(stderr, "Erreur SDL_CreateWindow (tiles): %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }
    SDL_Renderer *renderertiles = SDL_CreateRenderer(windowtiles, -1, SDL_RENDERER_SOFTWARE);
    if (!renderertiles)
    {
        fprintf(stderr, "Erreur création renderertiles : %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }
    SDL_Window *windowdroite = SDL_CreateWindow("labyrinthe_droites", 650, 100, 800, 800, SDL_WINDOW_RESIZABLE);
    SDL_Renderer *rendererdroite = SDL_CreateRenderer(windowdroite, -1, SDL_RENDERER_SOFTWARE);
    if (!rendererdroite)
    {
        fprintf(stderr, "Erreur création rendererdroite: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }
    // Chargement textures voiture
    SDL_Texture *cartexture[4];
    cartexture[0] = IMG_LoadTexture(renderertiles, "voiture/north1.png");
    cartexture[1] = IMG_LoadTexture(renderertiles, "voiture/west1.png");
    cartexture[2] = IMG_LoadTexture(renderertiles, "voiture/south1.png");
    cartexture[3] = IMG_LoadTexture(renderertiles, "voiture/east1.png");

    car *mycar = malloc(sizeof(car));
    mycar->x = rand() % nbligne;
    mycar->y = rand() % nbcol;
    mycar->display_x = (float)mycar->x;
    mycar->display_y = (float)mycar->y;
    mycar->orientation = 0;
    mycar->is_moving = 0;
    mycar->animation_frame = 0;
    mycar->speed = 16;

    int destx = rand() % nbligne;
    int desty = rand() % nbcol;
    printf("mycarx %d\nmycary %d\ndestx %d\ndesty %d\n", mycar->x, mycar->y, destx, desty);
    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;
    int **mur = Creatematrix(graphe, nbcol, nbligne);
    int *visited=NULL;
    ajouterPoidsTerrain(mur,nbligne,nbcol);
    int **path = a_star(mur, nbligne, nbcol, mycar->x, mycar->y, destx, desty,heuristique_manhattan,&visited);
    // afficheMatriceUTF8(mur, nbcol, nbligne, mycar->x, mycar->y, -1, -1, -1, -1, destx, desty, );
    while (program_on)

    {
        int **path = getpath(mur, nbligne, nbcol, mycar->x, mycar->y, destx, desty);
        mycar->chemin =getpath(mur, nbligne, nbcol, mycar->x, mycar->y, destx, desty);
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
                }
            }
        }
        int wtiles, htiles, wdroite, hdroite;
        SDL_GetWindowSize(windowtiles, &wtiles, &htiles);
        SDL_GetWindowSize(windowdroite, &wdroite, &hdroite);
        int cell_width = wtiles / nbcol;
        int cell_height = htiles / nbligne;
        if(mur[mycar->x][mycar->y] & HERBE){
            mycar->speed=32;
        }else if( mur[mycar->x][mycar->y] & EAU){
            mycar->speed=64;
        }else{
            mycar->speed=16;
        }
        if (mycar->x == destx && mycar->y == desty)
        {
            destx = rand() % nbcol;
            desty = rand() % nbligne;
            path = a_star(mur, nbligne, nbcol, mycar->x, mycar->y, destx, desty,heuristique_manhattan,&visited);
            if (!path || path[mycar->x][mycar->y] < 0)
            {
                fprintf(stderr, "Erreur : aucun chemin trouvé.\n");
                return EXIT_FAILURE;
            }
        }
        update_animation_game(mycar, mycar->speed);
        if (mycar->x == destx && mycar->y == desty)
        {
            destx = rand() % nbcol;
            desty = rand() % nbligne;
            path = getpath(mur, nbligne, nbcol, mycar->x, mycar->y, destx, desty);
            if (!path || path[mycar->x][mycar->y] < 0)
            {
                fprintf(stderr, "Erreur : aucun chemi n trouvé.\n");
                return EXIT_FAILURE;
            }
        }
        else // partie offset pour un rendu + fluide
        {
            int current_step = mycar->chemin[mycar->x][mycar->y];
            int next_step = current_step + 1;

            // Directions possibles
            int dx[4] = {-1, 1, 0, 0}; // Nord, Sud, Ouest, Est
            int dy[4] = {0, 0, -1, 1};
            int directions[4] = {0, 2, 1, 3}; // Correspondance avec start_move

            // Chercher la prochaine case dans le chemin optimal
            for (int d = 0; d < 4; d++)
            {
                int nx = mycar->x + dx[d];
                int ny = mycar->y + dy[d];

                // Vérifier les limites
                if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol)
                {
                    // Si cette case est la suivante dans le chemin
                    if (mycar->chemin[nx][ny] == next_step)
                    {
                        start_move(mycar, directions[d], mur, nbligne, nbcol);
                        break;
                    }
                }
            }
        }
        // Affichage labyrinthe tuiles
        renderertiles = afficheSDL(mur, nbcol, nbligne, renderertiles, wtiles, htiles);
        rendererdroite=affichedroite(mur,path,nbcol,nbligne,rendererdroite,wtiles,htiles);
        renderertiles = affichecar_animated_game(nbcol, nbligne, renderertiles, wtiles, htiles, mycar, cartexture[mycar->orientation], 1);
        SDL_RenderPresent(renderertiles);
        SDL_RenderPresent(rendererdroite);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderertiles);
    SDL_DestroyWindow(windowtiles);
    SDL_DestroyRenderer(rendererdroite);
    SDL_DestroyWindow(windowdroite);
    // deplacementsUTF8(graphe, nbcol, nbligne);

    libere_graphe_aretes(graphe);
    libere_matrice(mur, nbligne);
    free(mycar);
    IMG_Quit();
    SDL_Quit();

    return 0;
}
