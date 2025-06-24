#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "../graphes/partition.h"
#include "../graphes/graphe_adjacence.h"
#include "../graphes/graphe_aretes.h"
#include "../graphes/affichage.h"
#include "../parcoursgraphe/bfs.h"
#include "../parcoursgraphe/a_star.h"

#define ANIMATION_FRAMES 5 // Réduction du nombre de frames pour plus de réactivité

typedef struct
{
    int x;
    int y;
    int orientation; // 0 -> Nord / 1 -> Ouest / 2 -> Sud / 3 -> Est
    
    // Système d'animation
    int is_moving;           // 1 si en mouvement, 0 si statique
    int target_x, target_y;  // Destination de l'animation
    int animation_frame;     // Frame actuelle de l'animation (0 à ANIMATION_FRAMES)
    
    // Position d'affichage interpolée
    float display_x, display_y;
    
    int speed;
} car;

// Structure pour gérer l'état des touches
typedef struct {
    int up_pressed;
    int down_pressed;
    int left_pressed;
    int right_pressed;
} input_state;

// Fonction pour vérifier si un mouvement est possible
int can_move(int **mur, int from_x, int from_y, int direction, int nbligne, int nbcol)
{
    // Vérifier les limites du labyrinthe
    switch (direction)
    {
    case 0: // Nord (haut)
        if (from_x <= 0) return 0;
        return !(mur[from_x][from_y] & HAUT);
    case 1: // Ouest (gauche)
        if (from_y <= 0) return 0;
        return !(mur[from_x][from_y] & GAUCHE);
    case 2: // Sud (bas)
        if (from_x >= nbligne - 1) return 0;
        return !(mur[from_x][from_y] & BAS);
    case 3: // Est (droite)
        if (from_y >= nbcol - 1) return 0;
        return !(mur[from_x][from_y] & DROIT);
    }
    return 0;
}

// Fonction pour démarrer un mouvement
void start_move(car *mycar, int direction, int **mur, int nbligne, int nbcol)
{
    // Ne pas démarrer un nouveau mouvement si déjà en cours
    if (mycar->is_moving) return;
    
    // Vérifier si le mouvement est possible
    if (!can_move(mur, mycar->x, mycar->y, direction, nbligne, nbcol)) return;
    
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
void update_animation(car *mycar)
{
    if (!mycar->is_moving) return;
    
    mycar->animation_frame++;
    
    // Interpolation linéaire entre position actuelle et destination
    float progress = (float)mycar->animation_frame / (float)ANIMATION_FRAMES;
    
    mycar->display_x = mycar->x + (mycar->target_x - mycar->x) * progress;
    mycar->display_y = mycar->y + (mycar->target_y - mycar->y) * progress;
    
    // Animation terminée ?
    if (mycar->animation_frame >= ANIMATION_FRAMES)
    {
        mycar->x = mycar->target_x;
        mycar->y = mycar->target_y;
        mycar->display_x = (float)mycar->x;
        mycar->display_y = (float)mycar->y;
        mycar->is_moving = 0;
        mycar->animation_frame = 0;
        
        
    }
}

// Fonction d'affichage avec animation
SDL_Renderer *affichecar_animated(int nbcol, int nbligne, SDL_Renderer *renderer,
                                  int window_width, int window_height,
                                  car *mycar, SDL_Texture *texture)
{
    int cell_width = window_width / nbcol;
    int cell_height = window_height / nbligne;

    // Utiliser la position d'affichage interpolée
    int center_x = (int)(mycar->display_y * cell_width + cell_width / 2);
    int center_y = (int)(mycar->display_x * cell_height + cell_height / 2);

    // Taille de la voiture
    int car_width = cell_width / 2;
    int car_height = cell_height / 2;

    // Rectangle de destination
    SDL_Rect dest_rect = {
        center_x - car_width / 2,
        center_y - car_height / 2,
        car_width,
        car_height
    };

    SDL_RenderCopy(renderer, texture, NULL, &dest_rect);
    return renderer;
}

// Fonction pour afficher un point sur la fenêtre de droite
void draw_car_point(SDL_Renderer *renderer, car *mycar, int wdroite, int hdroite, int nbcol, int nbligne)
{
    int cell_w = wdroite / nbcol;
    int cell_h = hdroite / nbligne;
    
    // Position avec animation
    int car_display_x = (int)(mycar->display_y * cell_w + cell_w / 2);
    int car_display_y = (int)(mycar->display_x * cell_h + cell_h / 2);
    
    // Dessiner un petit carré bleu pour la voiture
    SDL_Rect car_rect = {
        car_display_x - 3,
        car_display_y - 3,
        6,
        6
    };
    
    // Couleur différente selon l'état
    if (mycar->is_moving) {
        SDL_SetRenderDrawColor(renderer, 255, 165, 0, 255); // Orange si en mouvement
    } else {
        SDL_SetRenderDrawColor(renderer, 0, 100, 255, 255); // Bleu si statique
    }
    
    SDL_RenderFillRect(renderer, &car_rect);
}

void affiche_matrice(int **matrice, int nbligne, int nbcol)
{
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            printf("%3d ", matrice[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);
    srand(time(NULL));
    
    int nbligne = 15;
    int nbcol = 15;
    
    // Initialisation de l'état des touches
    input_state inputs = {0, 0, 0, 0};
    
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
    
    SDL_Window *windowdroite = SDL_CreateWindow("labyrinthe_droites", 650, 100, 400, 400, SDL_WINDOW_RESIZABLE);
    SDL_Renderer *rendererdroite = SDL_CreateRenderer(windowdroite, -1, SDL_RENDERER_SOFTWARE);
    if (!rendererdroite)
    {
        fprintf(stderr, "Erreur création rendererdroite: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    // Chargement textures voiture
    SDL_Texture *cartexture[4];
    cartexture[0] = IMG_LoadTexture(renderertiles, "../graphes/voiture/north.png");
    cartexture[1] = IMG_LoadTexture(renderertiles, "../graphes/voiture/west.png");
    cartexture[2] = IMG_LoadTexture(renderertiles, "../graphes/voiture/south.png");
    cartexture[3] = IMG_LoadTexture(renderertiles, "../graphes/voiture/east.png");

    // Initialisation des voitures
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
    
    int **path = a_star(mur, nbligne, nbcol, eclaireur->x, eclaireur->y, mycar->x, mycar->y, heuristique_manhattan, &visited);
    if (!path || path[eclaireur->x][eclaireur->y] < 0)
    {
        affiche_matrice(path, nbligne, nbcol);
        printf("\n %d\n", path[eclaireur->x][eclaireur->y]);
        return EXIT_FAILURE;
    }
    
    affiche_matrice(path, nbligne, nbcol);
    afficheMatriceUTF8(graphe, nbcol, nbligne, eclaireur->x, eclaireur->y, mycar->x, mycar->y, path);

    while (program_on)
    {
        int wtiles, htiles, wdroite, hdroite;
        SDL_GetWindowSize(windowtiles, &wtiles, &htiles);
        SDL_GetWindowSize(windowdroite, &wdroite, &hdroite);

        // Mettre à jour le chemin si nécessaire
        if (!mycar->is_moving && !eclaireur->is_moving) {
            if (path) {
                // Libérer l'ancien chemin
                for (int i = 0; i < nbligne; i++) {
                    free(path[i]);
                }
                free(path);
                free(visited);
                visited = NULL;
            }
            path = a_star(mur, nbligne, nbcol, eclaireur->x, eclaireur->y, mycar->x, mycar->y, heuristique_manhattan, &visited);
        }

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
        update_animation(mycar);
        update_animation(eclaireur);

        // Gestion de la vitesse selon le terrain
        if (mur[eclaireur->x][eclaireur->y] & HERBE)
            speedeclaireur = 32;
        else if (mur[eclaireur->x][eclaireur->y] & EAU)
            speedeclaireur = 50;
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
        if (!eclaireur->is_moving && path && path[eclaireur->x] && path[eclaireur->x][eclaireur->y] >= 0)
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

        // Affichage
        renderertiles = afficheSDL(mur, nbcol, nbligne, renderertiles, wtiles, htiles);

        // Afficher les voitures avec animation
        renderertiles = affichecar_animated(nbcol, nbligne, renderertiles, wtiles, htiles,
                                          eclaireur, cartexture[eclaireur->orientation]);
        renderertiles = affichecar_animated(nbcol, nbligne, renderertiles, wtiles, htiles,
                                          mycar, cartexture[mycar->orientation]);

        // Affichage fenêtre droite
        rendererdroite = affichedroite(mur, path, nbcol, nbligne, rendererdroite, wdroite, hdroite);
        
        // Dessiner les points des voitures
        draw_car_point(rendererdroite, mycar, wdroite, hdroite, nbcol, nbligne);
        draw_car_point(rendererdroite, eclaireur, wdroite, hdroite, nbcol, nbligne);

        SDL_RenderPresent(rendererdroite);
        SDL_RenderPresent(renderertiles);
        SDL_Delay(16);
    }

    // Nettoyage final
    if (path) {
        for (int i = 0; i < nbligne; i++) {
            free(path[i]);
        }
        free(path);
    }
    if (visited) {
        free(visited);
    }

    SDL_DestroyRenderer(renderertiles);
    SDL_DestroyWindow(windowtiles);
    SDL_DestroyRenderer(rendererdroite);
    SDL_DestroyWindow(windowdroite);

    libere_graphe_aretes(graphe);
    libere_matrice(mur, nbligne);
    free(eclaireur);
    free(mycar);
    IMG_Quit();
    SDL_Quit();

    return 0;
}