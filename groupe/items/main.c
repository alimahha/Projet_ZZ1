#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <math.h>

#include "../graphes/partition.h"
#include "../graphes/graphe_adjacence.h"
#include "../graphes/graphe_aretes.h"
#include "../graphes/affichage.h"
#include "../parcoursgraphe/bfs.h"
#include "../parcoursgraphe/a_star.h"
#include "../Transformation/complexes.h" // Pour les transformations visuelles

// Structure pour les objets ramassables avec type
typedef struct {
    int x, y;          // Position de l'objet
    int active;        // 1 si l'objet est présent, 0 s'il a été ramassé
    SDL_Texture *texture; // Texture de l'objet
    int type;          // 0=banque, 1=drapeau, 2=objet collectible
} Item;

// Fonction pour capturer le rendu actuel en surface
SDL_Surface *capture_renderer_to_surface(SDL_Renderer *renderer, int width, int height)
{
    SDL_Surface *surface = SDL_CreateRGBSurface(0, width, height, 32, 
                                               0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
    if (!surface) return NULL;
    
    SDL_RenderReadPixels(renderer, NULL, SDL_PIXELFORMAT_ARGB8888, 
                        surface->pixels, surface->pitch);
    return surface;
}

// Fonction pour vérifier si un mouvement est possible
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

// Fonction pour démarrer un mouvement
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
void update_animation(car *mycar, int vitesse)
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

// Fonction pour initialiser un objet à une position aléatoire
void init_item(Item *item, SDL_Texture *texture, int nbligne, int nbcol, int **mur, int item_type)
{
    (void)mur; // Éviter le warning de paramètre non utilisé
    
    do {
        item->x = rand() % nbligne;
        item->y = rand() % nbcol;
    } while ((item->x == 0 && item->y == 0) || // Éviter la position de départ du joueur
             (item->x == nbligne-1 && item->y == nbcol-1) || // Éviter la position de départ de l'éclaireur 1
             (item->x == 0 && item->y == nbcol-1) || // Éviter la position de départ de l'éclaireur 2
             (item->x == 0 && item->y == 1) || // Éviter la banque1
             (item->x == 1 && item->y == 0)); // Éviter la banque2
    
    item->active = 1;
    item->texture = texture;
    item->type = item_type;
}

// Fonction pour vérifier et ramasser un objet
int collect_item(Item *item, car *mycar)
{
    if (item->active && item->x == mycar->x && item->y == mycar->y)
    {
        item->active = 0;
        return 1; // Objet ramassé
    }
    return 0; // Pas d'objet ramassé
}

// Fonction pour afficher un objet avec tailles différentes selon le type
void render_item(Item *item, SDL_Renderer *renderer, int nbcol, int nbligne, int window_width, int window_height)
{
    if (!item->active)
        return;

    int cell_width = window_width / nbcol;
    int cell_height = window_height / nbligne;

    int center_x = item->y * cell_width + cell_width / 2;
    int center_y = item->x * cell_height + cell_height / 2;

    // Taille de l'objet selon le type
    int item_width, item_height;
    
    switch (item->type)
    {
        case 0: // Banques - plus grandes (80% de la cellule)
            item_width = (int)(cell_width * 0.8);
            item_height = (int)(cell_height * 0.8);
            break;
            
        case 1: // Drapeaux - taille moyenne (50% de la cellule)
            item_width = cell_width / 2;
            item_height = cell_height / 2;
            break;
            
        case 2: // Objets collectibles - plus petits (33% de la cellule)
        default:
            item_width = cell_width / 3;
            item_height = cell_height / 3;
            break;
    }

    SDL_Rect dest_rect = {
        center_x - item_width / 2,
        center_y - item_height / 2,
        item_width,
        item_height
    };

    SDL_RenderCopy(renderer, item->texture, NULL, &dest_rect);
}

// Fonction d'affichage avec animation (avec type de véhicule)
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
        car_width = cell_width / 1.2;   // Division par 1.2 pour la police
        car_height = cell_height / 1.2;
    }
    else // Éclaireurs (militaire et civil)
    {
        car_width = cell_width / 2;     // Division par 2 pour les éclaireurs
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

void draw_car_point_items(SDL_Renderer *renderer, car *mycar, int wdroite, int hdroite, int nbcol, int nbligne, int fuel_boost_active, int is_stunned)
{
    int cell_w = wdroite / nbcol;
    int cell_h = hdroite / nbligne;

    // Position avec animation
    int car_display_x = (int)(mycar->display_y * cell_w + cell_w / 2);
    int car_display_y = (int)(mycar->display_x * cell_h + cell_h / 2);

    // Dessiner un petit carré pour la voiture
    SDL_Rect car_rect = {
        car_display_x - 3,
        car_display_y - 3,
        6,
        6};

    // Couleur selon l'état et les effets
    if (is_stunned)
    {
        SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255); // Gris si immobilisé
    }
    else if (fuel_boost_active)
    {
        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255); // Jaune si boost actif
    }
    else if (mycar->is_moving)
    {
        SDL_SetRenderDrawColor(renderer, 255, 165, 0, 255); // Orange si en mouvement
    }
    else
    {
        SDL_SetRenderDrawColor(renderer, 0, 100, 255, 255); // Bleu si statique
    }

    SDL_RenderFillRect(renderer, &car_rect);
}

// Fonction spéciale pour dessiner les éclaireurs sur la mini-carte avec des couleurs différentes
void draw_scout_point(SDL_Renderer *renderer, car *scout, int wdroite, int hdroite, int nbcol, int nbligne, int is_stunned, int scout_id)
{
    int cell_w = wdroite / nbcol;
    int cell_h = hdroite / nbligne;

    // Position avec animation
    int scout_display_x = (int)(scout->display_y * cell_w + cell_w / 2);
    int scout_display_y = (int)(scout->display_x * cell_h + cell_h / 2);

    // Dessiner un petit carré pour l'éclaireur
    SDL_Rect scout_rect = {
        scout_display_x - 3,
        scout_display_y - 3,
        6,
        6};

    // Couleur selon l'éclaireur et l'état
    if (is_stunned)
    {
        SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255); // Gris si immobilisé
    }
    else if (scout->is_moving)
    {
        if (scout_id == 1)
            SDL_SetRenderDrawColor(renderer, 255, 100, 100, 255); // Rouge clair en mouvement (éclaireur 1)
        else
            SDL_SetRenderDrawColor(renderer, 100, 255, 100, 255); // Vert clair en mouvement (éclaireur 2)
    }
    else
    {
        if (scout_id == 1)
            SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255); // Rouge foncé statique (éclaireur 1)
        else
            SDL_SetRenderDrawColor(renderer, 0, 200, 0, 255); // Vert foncé statique (éclaireur 2)
    }

    SDL_RenderFillRect(renderer, &scout_rect);
}

// Fonction pour afficher les objets sur la mini-carte
void draw_item_point(SDL_Renderer *renderer, Item *item, int wdroite, int hdroite, int nbcol, int nbligne, int r, int g, int b)
{
    if (!item->active)
        return;

    int cell_w = wdroite / nbcol;
    int cell_h = hdroite / nbligne;

    int item_display_x = item->y * cell_w + cell_w / 2;
    int item_display_y = item->x * cell_h + cell_h / 2;

    SDL_Rect item_rect = {
        item_display_x - 2,
        item_display_y - 2,
        4,
        4
    };

    SDL_SetRenderDrawColor(renderer, r, g, b, 255);
    SDL_RenderFillRect(renderer, &item_rect);
}

// Fonction pour vérifier la collision avec n'importe quel éclaireur
int check_collision_with_scouts(car *mycar, car *eclaireur1, car *eclaireur2)
{
    return (eclaireur1->x == mycar->x && eclaireur1->y == mycar->y) ||
           (eclaireur2->x == mycar->x && eclaireur2->y == mycar->y);
}

int main()
{
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);
    srand(time(NULL));

    int nbligne = 15;
    int nbcol = 15;

    // Variables pour les objets ramassés
    int bidon_collected = 0;
    int cadenas_collected = 0;
    
    // Variables pour les effets des objets
    int fuel_boost_timer = 0;  // Timer pour l'effet du bidon d'essence
    int fuel_boost_duration = 300; // Durée du boost en frames (300 frames = ~5 secondes à 60fps)
    int eclaireur1_stun_timer = 0; // Timer pour l'immobilisation de l'éclaireur 1
    int eclaireur2_stun_timer = 0; // Timer pour l'immobilisation de l'éclaireur 2
    int eclaireur_stun_duration = 120; // Durée de l'immobilisation (120 frames = ~2 secondes)
    
    // Variables pour les effets visuels
    SDL_Surface *original_surface = NULL;
    SDL_Texture *effect_texture = NULL;
    int visual_effect_timer = 0;
    int visual_effect_duration = 180; // 3 secondes à 60fps
    int effect_type = 0; // 0=aucun, 1=rotation, 2=zoom, 3=distorsion victoire
    
    // Délai de mouvement pour les éclaireurs
    int eclaireur1_move_delay = 0;
    int eclaireur2_move_delay = 0;
    int eclaireur_delay_max = 5; // RÉDUIT : était 20, maintenant 5 (moins d'attente)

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

    // Chargement textures voiture police (joueur)
    SDL_Texture *cartexture[4];
    cartexture[0] = IMG_LoadTexture(renderertiles, "../graphes/voiture/police_north.png");
    cartexture[1] = IMG_LoadTexture(renderertiles, "../graphes/voiture/police_west.png");
    cartexture[2] = IMG_LoadTexture(renderertiles, "../graphes/voiture/police_south.png");
    cartexture[3] = IMG_LoadTexture(renderertiles, "../graphes/voiture/police_east.png");

    // Chargement textures éclaireur 1 (véhicule militaire ou différent)
    SDL_Texture *eclaireur1_texture[4];
    eclaireur1_texture[0] = IMG_LoadTexture(renderertiles, "../graphes/voiture/north1.png");
    eclaireur1_texture[1] = IMG_LoadTexture(renderertiles, "../graphes/voiture/west1.png");
    eclaireur1_texture[2] = IMG_LoadTexture(renderertiles, "../graphes/voiture/south1.png");
    eclaireur1_texture[3] = IMG_LoadTexture(renderertiles, "../graphes/voiture/east1.png");

    // Chargement textures éclaireur 2 (véhicule civil ou différent)
    SDL_Texture *eclaireur2_texture[4];
    eclaireur2_texture[0] = IMG_LoadTexture(renderertiles, "../graphes/voiture/north2.png");
    eclaireur2_texture[1] = IMG_LoadTexture(renderertiles, "../graphes/voiture/west2.png");
    eclaireur2_texture[2] = IMG_LoadTexture(renderertiles, "../graphes/voiture/south2.png");
    eclaireur2_texture[3] = IMG_LoadTexture(renderertiles, "../graphes/voiture/east2.png");

    // Chargement textures objets
    SDL_Texture *bidon_texture = IMG_LoadTexture(renderertiles, "../graphes/bidon.png");
    SDL_Texture *cadenas_texture = IMG_LoadTexture(renderertiles, "../graphes/cadenas.png");
    
    // Chargement textures drapeaux pour marquer les positions de spawn des éclaireurs
    SDL_Texture *flag1_texture = IMG_LoadTexture(renderertiles, "../graphes/flag1.png");
    SDL_Texture *flag2_texture = IMG_LoadTexture(renderertiles, "../graphes/flag2.png");
    
    // Chargement textures banques (destinations des éclaireurs)
    SDL_Texture *banque1_texture = IMG_LoadTexture(renderertiles, "../graphes/banque1.png");
    SDL_Texture *banque2_texture = IMG_LoadTexture(renderertiles, "../graphes/banque2.png");

    // Initialisation de l'éclaireur 1 (coin bas-droite)
    car *eclaireur1 = malloc(sizeof(car));
    eclaireur1->x = nbligne - 1;
    eclaireur1->y = nbcol - 1;
    eclaireur1->display_x = (float)eclaireur1->x;
    eclaireur1->display_y = (float)eclaireur1->y;
    eclaireur1->orientation = 0;
    eclaireur1->is_moving = 0;
    eclaireur1->animation_frame = 0;

    // Initialisation de l'éclaireur 2 (coin haut-droite)
    car *eclaireur2 = malloc(sizeof(car));
    eclaireur2->x = 0;
    eclaireur2->y = nbcol - 1;
    eclaireur2->display_x = (float)eclaireur2->x;
    eclaireur2->display_y = (float)eclaireur2->y;
    eclaireur2->orientation = 0;
    eclaireur2->is_moving = 0;
    eclaireur2->animation_frame = 0;

    // Initialisation du joueur (coin haut-gauche)
    car *mycar = malloc(sizeof(car));
    mycar->x = 0;
    mycar->y = 0;
    mycar->display_x = (float)mycar->x;
    mycar->display_y = (float)mycar->y;
    mycar->orientation = 0;
    mycar->is_moving = 0;
    mycar->animation_frame = 0;

    // Initialisation des objets drapeaux pour marquer les spawns
    Item flag1, flag2;
    
    // Flag1 à la position de spawn de l'éclaireur 1 (coin bas-droite)
    flag1.x = nbligne - 1;
    flag1.y = nbcol - 1;
    flag1.active = 1;
    flag1.texture = flag1_texture;
    flag1.type = 1; // Type drapeau
    
    // Flag2 à la position de spawn de l'éclaireur 2 (coin haut-droite)
    flag2.x = 0;
    flag2.y = nbcol - 1;
    flag2.active = 1;
    flag2.texture = flag2_texture;
    flag2.type = 1; // Type drapeau
    
    // Initialisation des banques (destinations des éclaireurs)
    Item banque1, banque2;
    
    // Banque1 à côté du spawn du joueur (coin haut-gauche) - destination de l'éclaireur 1
    banque1.x = 0;
    banque1.y = 1; // Une case à droite du joueur
    banque1.active = 1;
    banque1.texture = banque1_texture;
    banque1.type = 0; // Type banque
    
    // Banque2 à côté du spawn du joueur (coin haut-gauche) - destination de l'éclaireur 2  
    banque2.x = 1; // Une case en bas du joueur
    banque2.y = 0;
    banque2.active = 1;
    banque2.texture = banque2_texture;
    banque2.type = 0; // Type banque

    // Initialisation des objets collectibles
    Item bidon, cadenas;
    int **mur = Creatematrix(graphe, nbcol, nbligne);
    ajouterPoidsTerrain(mur, nbligne, nbcol);
    
    init_item(&bidon, bidon_texture, nbligne, nbcol, mur, 2); // Type objet collectible
    init_item(&cadenas, cadenas_texture, nbligne, nbcol, mur, 2); // Type objet collectible
    
    // S'assurer que les deux objets ne sont pas au même endroit
    while (bidon.x == cadenas.x && bidon.y == cadenas.y) {
        init_item(&cadenas, cadenas_texture, nbligne, nbcol, mur, 2);
    }

    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;
    int speedeclaireur1 = 20; // ACCÉLÉRÉ : était 40, maintenant 20 (plus rapide)
    int speedeclaireur2 = 18; // ACCÉLÉRÉ : était 35, maintenant 18 (plus rapide)
    int speedcar = 16;

    // Calcul des chemins pour les deux éclaireurs vers leurs banques respectives
    int *visited1 = NULL;
    int *visited2 = NULL;
    int **path1 = a_star(mur, nbligne, nbcol, eclaireur1->x, eclaireur1->y, banque1.x, banque1.y, heuristique_manhattan, &visited1);
    int **path2 = a_star(mur, nbligne, nbcol, eclaireur2->x, eclaireur2->y, banque2.x, banque2.y, heuristique_manhattan, &visited2);

    if (!path1 || path1[eclaireur1->x][eclaireur1->y] < 0 || !path2 || path2[eclaireur2->x][eclaireur2->y] < 0)
    {
        printf("Erreur calcul des chemins A*\n");
        return EXIT_FAILURE;
    }

    printf("Bidon placé en (%d, %d)\n", bidon.x, bidon.y);
    printf("Cadenas placé en (%d, %d)\n", cadenas.x, cadenas.y);
    printf("Éclaireur 1 en (%d, %d) → Banque1 en (%d, %d)\n", eclaireur1->x, eclaireur1->y, banque1.x, banque1.y);
    printf("Éclaireur 2 en (%d, %d) → Banque2 en (%d, %d)\n", eclaireur2->x, eclaireur2->y, banque2.x, banque2.y);

    while (program_on)
    {
        int wtiles, htiles, wdroite, hdroite;
        SDL_GetWindowSize(windowtiles, &wtiles, &htiles);
        SDL_GetWindowSize(windowdroite, &wdroite, &hdroite);

        // Mettre à jour les chemins vers les banques (pas vers le joueur)
        if (!eclaireur1->is_moving && !eclaireur2->is_moving)  // Recalcul uniquement si les deux éclaireurs sont arrêtés
        {
            // Libérer les anciens chemins
            if (path1)
            {
                for (int i = 0; i < nbligne; i++)
                {
                    free(path1[i]);
                }
                free(path1);
                free(visited1);
                visited1 = NULL;
            }
            if (path2)
            {
                for (int i = 0; i < nbligne; i++)
                {
                    free(path2[i]);
                }
                free(path2);
                free(visited2);
                visited2 = NULL;
            }
            
            // Recalculer les chemins vers les banques
            path1 = a_star(mur, nbligne, nbcol, eclaireur1->x, eclaireur1->y, banque1.x, banque1.y, heuristique_manhattan, &visited1);
            path2 = a_star(mur, nbligne, nbcol, eclaireur2->x, eclaireur2->y, banque2.x, banque2.y, heuristique_manhattan, &visited2);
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
        update_animation(mycar, speedcar);
        
        // Les éclaireurs ne bougent que s'ils ne sont pas immobilisés
        if (eclaireur1_stun_timer <= 0)
        {
            update_animation(eclaireur1, speedeclaireur1);
        }
        if (eclaireur2_stun_timer <= 0)
        {
            update_animation(eclaireur2, speedeclaireur2);
        }

        // Vérifier la collecte d'objets avec effets visuels
        if (!mycar->is_moving)
        {
            if (collect_item(&bidon, mycar) && !bidon_collected)
            {
                bidon_collected = 1;
                fuel_boost_timer = fuel_boost_duration; // Activer le boost de vitesse
                
                // Effet visuel : rotation partielle
                visual_effect_timer = visual_effect_duration;
                effect_type = 1;
                printf("Bidon d'essence ramassé! Boost de vitesse + effet de rotation!\n");
            }
            if (collect_item(&cadenas, mycar) && !cadenas_collected)
            {
                cadenas_collected = 1;
                eclaireur1_stun_timer = eclaireur_stun_duration; // Immobiliser l'éclaireur 1
                eclaireur2_stun_timer = eclaireur_stun_duration; // Immobiliser l'éclaireur 2
                
                // Effet visuel : zoom partiel
                visual_effect_timer = visual_effect_duration;
                effect_type = 2;
                printf("Cadenas ramassé! Les éclaireurs sont immobilisés + effet de zoom!\n");
            }
            
            // Condition de victoire avec effet spécial
            if (bidon_collected && cadenas_collected && effect_type != 3)
            {
                visual_effect_timer = visual_effect_duration * 2; // Plus long
                effect_type = 3; // Distorsion complexe
                printf("VICTOIRE! Effet visuel de victoire activé!\n");
            }
        }

        // Gérer les timers des effets
        if (fuel_boost_timer > 0)
        {
            fuel_boost_timer--;
            if (fuel_boost_timer == 0)
            {
                printf("Effet du bidon d'essence terminé.\n");
            }
        }
        
        if (eclaireur1_stun_timer > 0)
        {
            eclaireur1_stun_timer--;
            if (eclaireur1_stun_timer == 0)
            {
                printf("L'éclaireur 1 reprend sa poursuite!\n");
            }
        }
        
        if (eclaireur2_stun_timer > 0)
        {
            eclaireur2_stun_timer--;
            if (eclaireur2_stun_timer == 0)
            {
                printf("L'éclaireur 2 reprend sa poursuite!\n");
            }
        }

        // Gestion de la vitesse selon le terrain et les effets des objets
        // Éclaireur 1 - VITESSES ACCÉLÉRÉES
        if (mur[eclaireur1->x][eclaireur1->y] & HERBE)
            speedeclaireur1 = 25; // était 50, maintenant 25
        else if (mur[eclaireur1->x][eclaireur1->y] & EAU)
            speedeclaireur1 = 30; // était 60, maintenant 30
        else
            speedeclaireur1 = 20; // était 40, maintenant 20

        // Éclaireur 2 - VITESSES ACCÉLÉRÉES (légèrement différent)
        if (mur[eclaireur2->x][eclaireur2->y] & HERBE)
            speedeclaireur2 = 23; // était 45, maintenant 23
        else if (mur[eclaireur2->x][eclaireur2->y] & EAU)
            speedeclaireur2 = 28; // était 55, maintenant 28
        else
            speedeclaireur2 = 18; // était 35, maintenant 18

        // Vitesse du joueur avec effet du bidon d'essence
        int base_speed_normal = 4;
        int base_speed_herbe = 8;
        int base_speed_eau = 16;
        
        // Appliquer le boost si le bidon a été ramassé et que l'effet est actif
        float speed_multiplier = (fuel_boost_timer > 0) ? 0.75f : 1.0f; // Boost = vitesse 2x plus rapide
        
        if (mur[mycar->x][mycar->y] & HERBE)
            speedcar = (int)(base_speed_herbe * speed_multiplier);
        else if (mur[mycar->x][mycar->y] & EAU)
            speedcar = (int)(base_speed_eau * speed_multiplier);
        else
            speedcar = (int)(base_speed_normal * speed_multiplier);

        // Vérifier si les éclaireurs ont atteint leurs banques
        if (eclaireur1->x == banque1.x && eclaireur1->y == banque1.y)
        {
            printf("ALERTE! L'éclaireur 1 a atteint la banque 1!\n");
            // Ici vous pouvez ajouter une logique de fin de jeu ou autre action
        }
        
        if (eclaireur2->x == banque2.x && eclaireur2->y == banque2.y)
        {
            printf("ALERTE! L'éclaireur 2 a atteint la banque 2!\n");
            // Ici vous pouvez ajouter une logique de fin de jeu ou autre action
        }

        // Vérifier la collision avec les deux éclaireurs (optionnel maintenant)
        if (check_collision_with_scouts(mycar, eclaireur1, eclaireur2))
        {
            printf("CONTACT! Rencontré un éclaireur!\n");
            // Vous pouvez changer cette logique selon vos besoins
            // exit(0); // Décommentez si vous voulez que le contact soit fatal
        }

        // Mouvement automatique de l'éclaireur 1 avec délai
        if (!eclaireur1->is_moving && eclaireur1_stun_timer <= 0 && path1 && path1[eclaireur1->x] && path1[eclaireur1->x][eclaireur1->y] >= 0)
        {
            if (eclaireur1_move_delay <= 0)
            {
                // Logique de mouvement de l'éclaireur 1 basée sur A*
                if (eclaireur1->x > 0 && path1[eclaireur1->x - 1] && path1[eclaireur1->x][eclaireur1->y] == path1[eclaireur1->x - 1][eclaireur1->y] + 1)
                {
                    start_move(eclaireur1, 0, mur, nbligne, nbcol); // Nord
                    eclaireur1_move_delay = eclaireur_delay_max;
                }
                else if (eclaireur1->y < nbcol - 1 && path1[eclaireur1->x][eclaireur1->y + 1] >= 0 && path1[eclaireur1->x][eclaireur1->y] == path1[eclaireur1->x][eclaireur1->y + 1] + 1)
                {
                    start_move(eclaireur1, 3, mur, nbligne, nbcol); // Est
                    eclaireur1_move_delay = eclaireur_delay_max;
                }
                else if (eclaireur1->x < nbligne - 1 && path1[eclaireur1->x + 1] && path1[eclaireur1->x][eclaireur1->y] == path1[eclaireur1->x + 1][eclaireur1->y] + 1)
                {
                    start_move(eclaireur1, 2, mur, nbligne, nbcol); // Sud
                    eclaireur1_move_delay = eclaireur_delay_max;
                }
                else if (eclaireur1->y > 0 && path1[eclaireur1->x][eclaireur1->y - 1] >= 0 && path1[eclaireur1->x][eclaireur1->y] == path1[eclaireur1->x][eclaireur1->y - 1] + 1)
                {
                    start_move(eclaireur1, 1, mur, nbligne, nbcol); // Ouest
                    eclaireur1_move_delay = eclaireur_delay_max;
                }
            }
            else
            {
                eclaireur1_move_delay--;
            }
        }

        // Mouvement automatique de l'éclaireur 2 avec délai
        if (!eclaireur2->is_moving && eclaireur2_stun_timer <= 0 && path2 && path2[eclaireur2->x] && path2[eclaireur2->x][eclaireur2->y] >= 0)
        {
            if (eclaireur2_move_delay <= 0)
            {
                // Logique de mouvement de l'éclaireur 2 basée sur A*
                if (eclaireur2->x > 0 && path2[eclaireur2->x - 1] && path2[eclaireur2->x][eclaireur2->y] == path2[eclaireur2->x - 1][eclaireur2->y] + 1)
                {
                    start_move(eclaireur2, 0, mur, nbligne, nbcol); // Nord
                    eclaireur2_move_delay = eclaireur_delay_max;
                }
                else if (eclaireur2->y < nbcol - 1 && path2[eclaireur2->x][eclaireur2->y + 1] >= 0 && path2[eclaireur2->x][eclaireur2->y] == path2[eclaireur2->x][eclaireur2->y + 1] + 1)
                {
                    start_move(eclaireur2, 3, mur, nbligne, nbcol); // Est
                    eclaireur2_move_delay = eclaireur_delay_max;
                }
                else if (eclaireur2->x < nbligne - 1 && path2[eclaireur2->x + 1] && path2[eclaireur2->x][eclaireur2->y] == path2[eclaireur2->x + 1][eclaireur2->y] + 1)
                {
                    start_move(eclaireur2, 2, mur, nbligne, nbcol); // Sud
                    eclaireur2_move_delay = eclaireur_delay_max;
                }
                else if (eclaireur2->y > 0 && path2[eclaireur2->x][eclaireur2->y - 1] >= 0 && path2[eclaireur2->x][eclaireur2->y] == path2[eclaireur2->x][eclaireur2->y - 1] + 1)
                {
                    start_move(eclaireur2, 1, mur, nbligne, nbcol); // Ouest
                    eclaireur2_move_delay = eclaireur_delay_max;
                }
            }
            else
            {
                eclaireur2_move_delay--;
            }
        }

        // Affichage normal
        renderertiles = afficheSDL(mur, nbcol, nbligne, renderertiles, wtiles, htiles);

        // Afficher d'abord les drapeaux et banques (en arrière-plan)
        render_item(&flag1, renderertiles, nbcol, nbligne, wtiles, htiles);
        render_item(&flag2, renderertiles, nbcol, nbligne, wtiles, htiles);
        render_item(&banque1, renderertiles, nbcol, nbligne, wtiles, htiles);
        render_item(&banque2, renderertiles, nbcol, nbligne, wtiles, htiles);

        // Afficher les objets collectibles
        render_item(&bidon, renderertiles, nbcol, nbligne, wtiles, htiles);
        render_item(&cadenas, renderertiles, nbcol, nbligne, wtiles, htiles);

        // Afficher les voitures avec animation (éclaireurs d'abord, puis joueur par-dessus)
        // vehicle_type: 0=police, 1=éclaireurs
        renderertiles = affichecar_animated_game(nbcol, nbligne, renderertiles, wtiles, htiles,
                                            eclaireur1, eclaireur1_texture[eclaireur1->orientation], 1);
        renderertiles = affichecar_animated_game(nbcol, nbligne, renderertiles, wtiles, htiles,
                                            eclaireur2, eclaireur2_texture[eclaireur2->orientation], 1);
        renderertiles = affichecar_animated_game(nbcol, nbligne, renderertiles, wtiles, htiles,
                                            mycar, cartexture[mycar->orientation], 0);

        // Appliquer les effets visuels si actifs
        if (visual_effect_timer > 0)
        {
            // Capturer le rendu actuel
            if (original_surface) SDL_FreeSurface(original_surface);
            original_surface = capture_renderer_to_surface(renderertiles, wtiles, htiles);
            
            if (original_surface)
            {
                SDL_Surface *transformed = NULL;
                int center_x = wtiles / 2;
                int center_y = htiles / 2;
                
                switch (effect_type)
                {
                    case 1: // Rotation partielle (bidon)
                        transformed = rotationpartiel(original_surface, 
                                                    sin(visual_effect_timer * 0.1) * 15, // Oscillation
                                                    center_x, center_y, 150);
                        break;
                        
                    case 2: // Zoom partiel (cadenas)
                        transformed = zoompartiel(original_surface, 
                                                2 + sin(visual_effect_timer * 0.15), // Zoom oscillant
                                                center_x, center_y, 200);
                        break;
                        
                    case 3: // Effet de victoire complexe
                        {
                            SDL_Surface *temp1 = rotationpartiel(original_surface, 
                                                               visual_effect_timer * 2, 
                                                               center_x, center_y, 100);
                            if (temp1) {
                                transformed = zoompartiel(temp1, 
                                                        1.5 + sin(visual_effect_timer * 0.1) * 0.5,
                                                        center_x, center_y, 250);
                                SDL_FreeSurface(temp1);
                            }
                        }
                        break;
                }
                
                if (transformed)
                {
                    // Convertir la surface transformée en texture et l'afficher
                    if (effect_texture) SDL_DestroyTexture(effect_texture);
                    effect_texture = SDL_CreateTextureFromSurface(renderertiles, transformed);
                    
                    if (effect_texture)
                    {
                        SDL_RenderClear(renderertiles);
                        SDL_RenderCopy(renderertiles, effect_texture, NULL, NULL);
                    }
                    
                    SDL_FreeSurface(transformed);
                }
            }
            
            visual_effect_timer--;
            if (visual_effect_timer <= 0)
            {
                effect_type = 0;
                printf("Effet visuel terminé.\n");
            }
        }

        // Affichage fenêtre droite (mini-carte)
        rendererdroite = affichedroite(mur, path1, nbcol, nbligne, rendererdroite, wdroite, hdroite);

        // Dessiner les points des voitures et objets sur la mini-carte
        draw_car_point_items(rendererdroite, mycar, wdroite, hdroite, nbcol, nbligne, fuel_boost_timer > 0, 0);
        draw_scout_point(rendererdroite, eclaireur1, wdroite, hdroite, nbcol, nbligne, eclaireur1_stun_timer > 0, 1);
        draw_scout_point(rendererdroite, eclaireur2, wdroite, hdroite, nbcol, nbligne, eclaireur2_stun_timer > 0, 2);
        draw_item_point(rendererdroite, &bidon, wdroite, hdroite, nbcol, nbligne, 255, 255, 0); // Jaune pour le bidon
        draw_item_point(rendererdroite, &cadenas, wdroite, hdroite, nbcol, nbligne, 255, 0, 255); // Magenta pour le cadenas
        draw_item_point(rendererdroite, &flag1, wdroite, hdroite, nbcol, nbligne, 255, 150, 150); // Rose pour flag1
        draw_item_point(rendererdroite, &flag2, wdroite, hdroite, nbcol, nbligne, 150, 255, 150); // Vert clair pour flag2
        draw_item_point(rendererdroite, &banque1, wdroite, hdroite, nbcol, nbligne, 255, 100, 100); // Rouge pour banque1
        draw_item_point(rendererdroite, &banque2, wdroite, hdroite, nbcol, nbligne, 100, 255, 100); // Vert pour banque2

        SDL_RenderPresent(rendererdroite);
        SDL_RenderPresent(renderertiles);
        SDL_Delay(16);
    }

    // Nettoyage final
    if (path1)
    {
        for (int i = 0; i < nbligne; i++)
        {
            free(path1[i]);
        }
        free(path1);
    }
    if (path2)
    {
        for (int i = 0; i < nbligne; i++)
        {
            free(path2[i]);
        }
        free(path2);
    }
    if (visited1)
    {
        free(visited1);
    }
    if (visited2)
    {
        free(visited2);
    }
    
    // Nettoyage des effets visuels
    if (original_surface) SDL_FreeSurface(original_surface);
    if (effect_texture) SDL_DestroyTexture(effect_texture);

    SDL_DestroyRenderer(renderertiles);
    SDL_DestroyWindow(windowtiles);
    SDL_DestroyRenderer(rendererdroite);
    SDL_DestroyWindow(windowdroite);

    libere_graphe_aretes(graphe);
    libere_matrice(mur, nbligne);
    free(eclaireur1);
    free(eclaireur2);
    free(mycar);
    IMG_Quit();
    SDL_Quit();

    return 0;
}