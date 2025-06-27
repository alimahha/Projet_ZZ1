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
#include "../AlgoPrincipal/algo.h"       // Pour les algorithmes d'exploration
#include "../AlgoPrincipal/algo2.h"      // Pour l'algorithme 2
#include "../structures/abr.h"           // Pour l'arbre binaire de recherche

SDL_Renderer *affichecar_animated_game(int nbcol, int nbligne, SDL_Renderer *renderer,
                                       int window_width, int window_height,
                                       car *mycar, SDL_Texture *texture, int vehicle_type);


int **chemin_precedent = NULL;
int **chemin_actuel = NULL;
int **chemin_optimal = NULL;
int taille_chemin_precedent = 0;
int taille_chemin_actuel = 0;
int chemin_optimal_trouve = 0;

// Structure pour les objets ramassables avec type
typedef struct
{
    int x, y;             // Position de l'objet
    int active;           // 1 si l'objet est présent, 0 s'il a été ramassé
    SDL_Texture *texture; // Texture de l'objet
    int type;             // 0=banque, 1=drapeau, 2=objet collectible
} Item;

// Structure pour gérer les vies des éclaireurs
typedef struct
{
    int vies_eclaireur1;
    int vies_eclaireur2;
    int max_vies;
    int invulnerabilite_timer1; // Timer d'invulnérabilité après respawn
    int invulnerabilite_timer2;
    int invulnerabilite_duration; // Durée d'invulnérabilité
} VieSystem;

// Fonction pour réinitialiser un éclaireur après avoir perdu une vie
void reset_eclaireur_after_death(car *eclaireur, int **mur_connu, int **visite, int **compteur_traversees, 
                                  struct bst **O, int nbligne, int nbcol, int base_x, int base_y, 
                                  int *etat, int *exploration_active, int *exploration_terminee, 
                                  int *gobase, int *gobasealgo1, int *attendre_fin_animation,
                                  int **mur_reel)  // AJOUT du paramètre mur_reel
{
    printf("🔄 Réinitialisation de l'éclaireur après perte d'une vie\n");
    
    // Replacer l'éclaireur à sa base
    eclaireur->x = base_x;
    eclaireur->y = base_y;
    eclaireur->target_x = base_x;
    eclaireur->target_y = base_y;
    eclaireur->display_x = (float)base_x;
    eclaireur->display_y = (float)base_y;
    eclaireur->is_moving = 0;
    eclaireur->animation_frame = 0;
    eclaireur->orientation = 0;
    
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
    
    // Réinitialiser les connaissances
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            visite[i][j] = 0;
            mur_connu[i][j] = 0;
            compteur_traversees[i][j] = 0;
        }
    }
    
    // Copier à nouveau les terrains dans mur_connu
    copier_terrains(mur_reel, mur_connu, nbligne, nbcol);
    
    // Réinitialiser les variables d'état
    visite[eclaireur->x][eclaireur->y] = 1;
    *etat = 0;  // Recommencer la recherche de la banque
    *exploration_active = 1;
    *exploration_terminee = 0;
    *gobase = 0;
    *gobasealgo1 = 0;
    *attendre_fin_animation = 0;
    
    // Réinitialiser l'arbre BST
    if (*O) {
        // Libérer l'ancien arbre (fonction à implémenter selon votre structure BST)
        // bstFree(*O);
        *O = NULL;
    }
    *O = bstInsert(*O, coords_to_key(eclaireur->x, eclaireur->y, nbcol));
}

// Fonction pour afficher les vies restantes
void render_lives_display(SDL_Renderer *renderer, VieSystem *vie_system, int window_width)
{
    // Affichage des vies de l'éclaireur 1 (en haut à droite)
    int heart_size = 20;
    int spacing = 25;
    int start_x1 = window_width - (vie_system->max_vies * spacing) - 10;
    int start_y1 = 10;

    // Dessiner les cœurs pour l'éclaireur 1
    for (int i = 0; i < vie_system->max_vies; i++)
    {
        SDL_Rect heart_rect = {start_x1 + i * spacing, start_y1, heart_size, heart_size};

        if (i < vie_system->vies_eclaireur1)
        {
            SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // Rouge pour les vies restantes
        }
        else
        {
            SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255); // Gris pour les vies perdues
        }

        SDL_RenderFillRect(renderer, &heart_rect);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // Bordure blanche
        SDL_RenderDrawRect(renderer, &heart_rect);
    }

    // Affichage des vies de l'éclaireur 2 (en bas à droite)
    int start_y2 = 40;

    for (int i = 0; i < vie_system->max_vies; i++)
    {
        SDL_Rect heart_rect = {start_x1 + i * spacing, start_y2, heart_size, heart_size};

        if (i < vie_system->vies_eclaireur2)
        {
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // Bleu pour les vies restantes
        }
        else
        {
            SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255); // Gris pour les vies perdues
        }

        SDL_RenderFillRect(renderer, &heart_rect);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // Bordure blanche
        SDL_RenderDrawRect(renderer, &heart_rect);
    }
}

// Fonction pour gérer la perte d'une vie
int handle_life_loss(VieSystem *vie_system, int eclaireur_id, car *eclaireur, int **mur_connu, 
                     int **visite, int **compteur_traversees, struct bst **O, int nbligne, int nbcol, 
                     int base_x, int base_y, int *etat, int *exploration_active, int *exploration_terminee, 
                     int *gobase, int *gobasealgo1, int *attendre_fin_animation, int **mur_reel)  // AJOUT du paramètre mur_reel
{
    if (eclaireur_id == 1)
    {
        if (vie_system->invulnerabilite_timer1 > 0) return 0; // Invulnérable
        
        vie_system->vies_eclaireur1--;
        vie_system->invulnerabilite_timer1 = vie_system->invulnerabilite_duration;
        
        printf("💀 Éclaireur 1 capturé! Vies restantes: %d/%d\n", 
               vie_system->vies_eclaireur1, vie_system->max_vies);
        
        if (vie_system->vies_eclaireur1 > 0)
        {
            reset_eclaireur_after_death(eclaireur, mur_connu, visite, compteur_traversees, O, 
                                       nbligne, nbcol, base_x, base_y, etat, exploration_active, 
                                       exploration_terminee, gobase, gobasealgo1, attendre_fin_animation, mur_reel);
            return 1; // Vie perdue mais pas mort
        }
        else
        {
            printf("☠️ Éclaireur 1 éliminé définitivement!\n");
            return 2; // Mort définitive
        }
    }
    else if (eclaireur_id == 2)
    {
        if (vie_system->invulnerabilite_timer2 > 0) return 0; // Invulnérable
        
        vie_system->vies_eclaireur2--;
        vie_system->invulnerabilite_timer2 = vie_system->invulnerabilite_duration;
        
        printf("💀 Éclaireur 2 capturé! Vies restantes: %d/%d\n", 
               vie_system->vies_eclaireur2, vie_system->max_vies);
        
        if (vie_system->vies_eclaireur2 > 0)
        {
            reset_eclaireur_after_death(eclaireur, mur_connu, visite, compteur_traversees, O, 
                                       nbligne, nbcol, base_x, base_y, etat, exploration_active, 
                                       exploration_terminee, gobase, gobasealgo1, attendre_fin_animation, mur_reel);
            return 1; // Vie perdue mais pas mort
        }
        else
        {
            printf("☠️ Éclaireur 2 éliminé définitivement!\n");
            return 2; // Mort définitive
        }
    }
    
    return 0;
}

// Fonction pour mettre à jour les timers d'invulnérabilité
void update_invulnerability_timers(VieSystem *vie_system)
{
    if (vie_system->invulnerabilite_timer1 > 0)
    {
        vie_system->invulnerabilite_timer1--;
        if (vie_system->invulnerabilite_timer1 == 0)
        {
            printf("🛡️ Éclaireur 1 n'est plus invulnérable\n");
        }
    }

    if (vie_system->invulnerabilite_timer2 > 0)
    {
        vie_system->invulnerabilite_timer2--;
        if (vie_system->invulnerabilite_timer2 == 0)
        {
            printf("🛡️ Éclaireur 2 n'est plus invulnérable\n");
        }
    }
}

// Fonction modifiée pour afficher les éclaireurs avec effet de clignotement quand invulnérables
SDL_Renderer *render_eclaireur_with_invulnerability(int nbcol, int nbligne, SDL_Renderer *renderer,
                                                    int window_width, int window_height,
                                                    car *eclaireur, SDL_Texture *texture, int vehicle_type,
                                                    int invulnerability_timer)
{
    // Si invulnérable, faire clignoter (afficher seulement une frame sur deux)
    if (invulnerability_timer > 0 && (invulnerability_timer % 10) < 5)
    {
        return renderer; // Ne pas afficher cette frame
    }

    // Affichage normal
    return affichecar_animated_game(nbcol, nbligne, renderer, window_width, window_height,
                                    eclaireur, texture, vehicle_type);
}

int distance(int x1, int y1, int x2, int y2)
{
    int distx;
    int disty;
    if ((x1 - x2) < 0)
    {
        distx = -(x1 - x2);
    }
    else
    {
        distx = x1 - x2;
    }
    if ((y1 - y2) < 0)
    {
        disty = -(y1 - y2);
    }
    else
    {
        disty = y1 - y2;
    }
    return distx + disty;
}

// Fonction pour capturer le rendu actuel en surface
SDL_Surface *capture_renderer_to_surface(SDL_Renderer *renderer, int width, int height)
{
    SDL_Surface *surface = SDL_CreateRGBSurface(0, width, height, 32,
                                                0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
    if (!surface)
        return NULL;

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
    affiche_matrice(chemin, nbligne, nbcol);
    for (int i = 0; i < nbligne; i++)
    {
        free(newmur[i]);
    }
    free(newmur);
    return chemin;
}

void moovebotdstknown(int **mur_connu, int **mur_reel, int **visite, car *eclaireur,
                      int nbligne, int nbcol, int basex, int basey, int bankx, int banky,
                      int *gobase, int *exploration_active, int *exploration_terminee,
                      int *attendre_fin_animation, int *bankmoney)
{
    if (eclaireur->x == bankx && eclaireur->y == banky && !*gobase)
    {
        // *** AJOUT : Déduire l'argent quand on atteint la banque ***
        if (*bankmoney > 0)
        {
            *bankmoney -= 2500;
            if (*bankmoney < 0)
                *bankmoney = 0; // Éviter les valeurs négatives
            printf("💰 Vol en cours! Argent restant: %d/10000\n", *bankmoney);
        }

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

            // *** VÉRIFICATION : Arrêter si plus d'argent ***
            if (*bankmoney <= 0)
            {
                printf("🏆 BANQUE VIDÉE! Éclaireur arrêté.\n");
                *exploration_terminee = 1;
                *exploration_active = 0;
                return;
            }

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

// Version alternative pour compatibilité
void update_animation(car *mycar)
{
    update_animation_game(mycar, mycar->speed);
}

// Fonction pour initialiser un objet à une position aléatoire
void init_item(Item *item, SDL_Texture *texture, int nbligne, int nbcol, int **mur, int item_type)
{
    (void)mur; // Éviter le warning de paramètre non utilisé

    do
    {
        item->x = rand() % nbligne;
        item->y = rand() % nbcol;
    } while ((item->x == 0 && item->y == 0) || // Éviter la position de départ du joueur
             (item->x == nbligne - 1 && item->y == nbcol - 1)); // Éviter la position de la base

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
        item_height};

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

// Fonction pour vérifier la collision avec n'importe quel éclaireur
int check_collision_with_scouts(car *mycar, car *eclaireur1, car *eclaireur2)
{
    if (eclaireur1 && eclaireur2)
    {
        return (eclaireur1->x == mycar->x && eclaireur1->y == mycar->y) ||
               (eclaireur2->x == mycar->x && eclaireur2->y == mycar->y);
    }
    else if (eclaireur1)
    {
        return (eclaireur1->x == mycar->x && eclaireur1->y == mycar->y);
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
    // Variables pour les effets des objets
    int fuel_boost_timer = 0;         // Timer pour l'effet du bidon d'essence
    int fuel_boost_duration = 300;    // Durée du boost en frames (300 frames = ~5 secondes à 60fps)
    int eclaireur1_stun_timer = 0;    // Timer pour l'immobilisation de l'éclaireur 1
    int eclaireur2_stun_timer = 0;    // Timer pour l'immobilisation de l'éclaireur 2
    int eclaireur_stun_duration = 60; // Durée de l'immobilisation (120 frames = ~2 secondes)

    // Variables pour les effets visuels
    SDL_Surface *original_surface = NULL;
    SDL_Texture *effect_texture = NULL;
    int visual_effect_timer = 0;
    int visual_effect_duration = 50; // 3 secondes à 60fps
    int effect_type = 0;             // 0=aucun, 1=rotation, 2=zoom, 3=distorsion victoire

    // *** NOUVEAU : Système de vies ***
    VieSystem vie_system;
    vie_system.max_vies = 3; // 3 vies par éclaireur
    vie_system.vies_eclaireur1 = vie_system.max_vies;
    vie_system.vies_eclaireur2 = vie_system.max_vies;
    vie_system.invulnerabilite_duration = 120; // 2 secondes d'invulnérabilité
    vie_system.invulnerabilite_timer1 = 0;
    vie_system.invulnerabilite_timer2 = 0;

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

    SDL_Texture *eclaireur2_texture[4];
    eclaireur2_texture[0] = IMG_LoadTexture(renderertiles, "../graphes/voiture/north2.png");
    eclaireur2_texture[1] = IMG_LoadTexture(renderertiles, "../graphes/voiture/west2.png");
    eclaireur2_texture[2] = IMG_LoadTexture(renderertiles, "../graphes/voiture/south2.png");
    eclaireur2_texture[3] = IMG_LoadTexture(renderertiles, "../graphes/voiture/east2.png");

    // Chargement textures objets
    SDL_Texture *bidon_texture = IMG_LoadTexture(renderertiles, "../graphes/bidon.png");
    SDL_Texture *cadenas_texture = IMG_LoadTexture(renderertiles, "../graphes/cadenas.png");

    // Chargement textures banques (destinations des éclaireurs)
    SDL_Texture *banque1_texture = IMG_LoadTexture(renderertiles, "../graphes/banque1.png");
    SDL_Texture *flag1_texture = IMG_LoadTexture(renderertiles, "../graphes/flag1.png");

    SDL_Texture *banque2_texture = IMG_LoadTexture(renderertiles, "../graphes/banque2.png");
    SDL_Texture *flag2_texture = IMG_LoadTexture(renderertiles, "../graphes/flag2.png");

    // Initialisation des matrices selon version texte
    int **mur_reel = Creatematrix(graphe, nbcol, nbligne);
    ajouterPoidsTerrain(mur_reel, nbligne, nbcol);

    // Carte connue par l'éclaireur (initialement vide sauf terrains)
    int **mur_connu1 = malloc(nbligne * sizeof(int *));
    int **visite1 = malloc(nbligne * sizeof(int *));
    int **compteur_traversees1 = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++)
    {
        mur_connu1[i] = calloc(nbcol, sizeof(int));
        visite1[i] = calloc(nbcol, sizeof(int));
        compteur_traversees1[i] = calloc(nbcol, sizeof(int));
    }
    copier_terrains(mur_reel, mur_connu1, nbligne, nbcol);

    int **mur_connu2 = malloc(nbligne * sizeof(int *));
    int **visite2 = malloc(nbligne * sizeof(int *));
    int **compteur_traversees2 = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++)
    {
        mur_connu2[i] = calloc(nbcol, sizeof(int));
        visite2[i] = calloc(nbcol, sizeof(int));
        compteur_traversees2[i] = calloc(nbcol, sizeof(int));
    }
    copier_terrains(mur_reel, mur_connu2, nbligne, nbcol);

    // Positions selon version texte
    int base1x = nbligne - 1; // base des voleurs (coin bas-droite)
    int base1y = nbcol - 1;

    int base2x = 0; // base des voleurs (coin haut-droite)
    int base2y = nbcol - 1;

    // Initialisation de l'éclaireur avec vitesse (commence à la base)
    car *eclaireur1 = initcar(base1x, base1y, 20);
    visite1[eclaireur1->x][eclaireur1->y] = 1;
    int caralive1 = 1;
    int etat1 = 0; // 0 = cherche la banque, 1 = banque trouvée

    car *eclaireur2 = initcar(base2x, base2y, 20);
    visite2[eclaireur2->x][eclaireur2->y] = 1;
    int caralive2 = 1;
    int etat2 = 0; // 0 = cherche la banque, 1 = banque trouvée

    // Initialisation du joueur avec vitesse (commence au coin haut-gauche)
    car *mycar = malloc(sizeof(car));
    mycar->x = 0;
    mycar->y = 0;
    mycar->display_x = (float)mycar->x;
    mycar->display_y = (float)mycar->y;
    mycar->orientation = 0;
    mycar->is_moving = 0;
    mycar->animation_frame = 0;
    mycar->speed = 16;

    // Variables pour contrôler l'exploration selon version texte
    int exploration_active1 = 1;
    int exploration_terminee1 = 0;
    int iteration_count = 0;
    int attendre_fin_animation1 = 0;
    int gobase1 = 0;
    int gobasealgo1_1 = 0;
    struct bst *O1 = NULL;
    O1 = bstInsert(O1, coords_to_key(eclaireur1->x, eclaireur1->y, nbcol));

    int exploration_active2 = 1;
    int exploration_terminee2 = 0;
    int attendre_fin_animation2 = 0;
    int gobase2 = 0;
    int gobasealgo1_2 = 0;
    struct bst *O2 = NULL;
    O2 = bstInsert(O2, coords_to_key(eclaireur2->x, eclaireur2->y, nbcol));

    // Initialisation des objets collectibles
    Item bidon, cadenas;
    init_item(&bidon, bidon_texture, nbligne, nbcol, mur_reel, 2);     // Type objet collectible
    init_item(&cadenas, cadenas_texture, nbligne, nbcol, mur_reel, 2); // Type objet collectible

    // S'assurer que les deux objets ne sont pas au même endroit
    while (bidon.x == cadenas.x && bidon.y == cadenas.y)
    {
        init_item(&cadenas, cadenas_texture, nbligne, nbcol, mur_reel, 2);
    }

    // Initialisation de la banque
    Item banque1;
    banque1.active = 1;
    banque1.texture = banque1_texture;
    banque1.type = 0; // Type banque

    Item banque2;
    banque2.active = 1;
    banque2.texture = banque2_texture;
    banque2.type = 0; // Type banque

    int bankmoney = 10000;

    int min_distance = 15; // Distance minimale entre éclaireur et banque

    // Génération aléatoire banque1 (pour éclaireur1)
    do
    {
        banque1.x = rand() % nbligne;
        banque1.y = rand() % nbcol;
    } while (abs(banque1.x - eclaireur1->x) + abs(banque1.y - eclaireur1->y) < min_distance);

    int banky1 = banque1.y;
    int bankx1 = banque1.x;

    do
    {
        banque2.x = rand() % nbligne;
        banque2.y = rand() % nbcol;
    } while (abs(banque2.x - eclaireur2->x) + abs(banque2.y - eclaireur2->y) < min_distance);

    int banky2 = banque2.y;
    int bankx2 = banque2.x;

    Item flag1;
    // Flag1 à la position de spawn de l'éclaireur 1 (coin bas-droite)
    flag1.x = nbligne - 1;
    flag1.y = nbcol - 1;
    flag1.active = 1;
    flag1.texture = flag1_texture;
    flag1.type = 1; // Type drapeau

    Item flag2;
    // Flag2 à la position de spawn de l'éclaireur 2 (coin haut-droite)
    flag2.x = 0;
    flag2.y = nbcol - 1;
    flag2.active = 1;
    flag2.texture = flag2_texture;
    flag2.type = 1; // Type drapeau

    int wtiles, htiles;
    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;

    printf("🎮 DÉBUT DU JEU - Éclaireurs avec %d vies chacun\n", vie_system.max_vies);

    while (program_on)
    {
        iteration_count++;
        SDL_GetWindowSize(windowtiles, &wtiles, &htiles);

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

        // *** MISE À JOUR DES TIMERS D'INVULNÉRABILITÉ ***
        update_invulnerability_timers(&vie_system);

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
        if (mur_reel[eclaireur1->x][eclaireur1->y] & HERBE)
        {
            eclaireur1->speed = 16;
        }
        else if (mur_reel[eclaireur1->x][eclaireur1->y] & EAU)
        {
            eclaireur1->speed = 32;
        }
        else
        {
            eclaireur1->speed = 8;
        }

        if (mur_reel[eclaireur2->x][eclaireur2->y] & HERBE)
        {
            eclaireur2->speed = 16;
        }
        else if (mur_reel[eclaireur2->x][eclaireur2->y] & EAU)
        {
            eclaireur2->speed = 32;
        }
        else
        {
            eclaireur2->speed = 8;
        }

        // Vitesse du joueur avec effet du bidon d'essence
        int base_speed_normal = 8;
        int base_speed_herbe = 16;
        int base_speed_eau = 32;

        // Appliquer le boost si le bidon a été ramassé et que l'effet est actif
        float speed_multiplier = (fuel_boost_timer > 0) ? 1.25f : 1.0f; // Boost = vitesse 25% plus rapide

        if (mur_reel[mycar->x][mycar->y] & HERBE)
            mycar->speed = (int)(base_speed_herbe * speed_multiplier);
        else if (mur_reel[mycar->x][mycar->y] & EAU)
            mycar->speed = (int)(base_speed_eau * speed_multiplier);
        else
            mycar->speed = (int)(base_speed_normal * speed_multiplier);

        // Mettre à jour les animations
        update_animation_game(mycar, mycar->speed);
        if (eclaireur1_stun_timer <= 0) // L'éclaireur ne bouge que s'il n'est pas immobilisé
        {
            update_animation_game(eclaireur1, eclaireur1->speed);
        }

        if (eclaireur2_stun_timer <= 0) // L'éclaireur ne bouge que s'il n'est pas immobilisé
        {
            update_animation_game(eclaireur2, eclaireur2->speed);
        }

        // Gestion de la collecte d'objets
if (!mycar->is_moving)
        {
            if (collect_item(&bidon, mycar))
            {
                // bidon_collected = 1;  // SUPPRIMER cette ligne
                fuel_boost_timer = fuel_boost_duration;

                // Faire respawn le bidon à un nouvel emplacement
                init_item(&bidon, bidon_texture, nbligne, nbcol, mur_reel, 2);

                // S'assurer qu'il ne spawn pas sur le cadenas ou le joueur
                while ((bidon.x == cadenas.x && bidon.y == cadenas.y) ||
                       (bidon.x == mycar->x && bidon.y == mycar->y))
                {
                    init_item(&bidon, bidon_texture, nbligne, nbcol, mur_reel, 2);
                }

                visual_effect_timer = visual_effect_duration;
                effect_type = 1;
            }
            if (collect_item(&cadenas, mycar))
            {
                // cadenas_collected = 1;  // SUPPRIMER cette ligne
                eclaireur1_stun_timer = eclaireur_stun_duration;
                eclaireur2_stun_timer = eclaireur_stun_duration;

                // Faire respawn le cadenas à un nouvel emplacement
                init_item(&cadenas, cadenas_texture, nbligne, nbcol, mur_reel, 2);

                // S'assurer qu'il ne spawn pas sur le bidon ou le joueur
                while ((cadenas.x == bidon.x && cadenas.y == bidon.y) ||
                       (cadenas.x == mycar->x && cadenas.y == mycar->y))
                {
                    init_item(&cadenas, cadenas_texture, nbligne, nbcol, mur_reel, 2);
                }

                visual_effect_timer = visual_effect_duration;
                effect_type = 2;
            }
        }
        // Gérer les timers des effets
        if (fuel_boost_timer > 0)
        {
            fuel_boost_timer--;
            
        }

        if (eclaireur1_stun_timer > 0)
        {
            eclaireur1_stun_timer--;
        }

        if (eclaireur2_stun_timer > 0)
        {
            eclaireur2_stun_timer--;

        }

        // ALGORITHMES DES ÉCLAIREURS (seulement s'ils sont vivants)
        if (caralive1)
        {
            // ALGORITHME 1 - Recherche de la banque pour éclaireur 1
            if (etat1 == 0 && !eclaireur1->is_moving && eclaireur1_stun_timer <= 0)
            {
                int newx = eclaireur1->x;
                int newy = eclaireur1->y;
                etat1 = effectuer_mouvement_voiture(mur_reel, mur_connu1, visite1, compteur_traversees1, &O1, nbligne, nbcol, bankx1, banky1, &newx, &newy);

                if (newx != eclaireur1->x || newy != eclaireur1->y) // Si il y a eu un mouvement
                {
                    if (newx - eclaireur1->x == 1)
                    { // deplacement bas
                        start_move(eclaireur1, 2, mur_reel, nbligne, nbcol);
                    }
                    else if (newx - eclaireur1->x == -1)
                    { // deplacement haut
                        start_move(eclaireur1, 0, mur_reel, nbligne, nbcol);
                    }
                    else if (newy - eclaireur1->y == 1)
                    { // deplacement droit
                        start_move(eclaireur1, 3, mur_reel, nbligne, nbcol);
                    }
                    else if (newy - eclaireur1->y == -1)
                    { // deplacement gauche
                        start_move(eclaireur1, 1, mur_reel, nbligne, nbcol);
                    }
                }

                if (etat1) // on a trouvé la banque
                {
                    visite1[bankx1][banky1] = 1;
                    eclaireur1->chemin = calculcheminretour(mur_reel, visite1, nbligne, nbcol, eclaireur1->x, eclaireur1->y, base1x, base1y);
                    gobasealgo1_1 = 1; // on fait le chemin retour après l'algo 1
                    bankmoney -= 2500;
                }
            }

            // RETOUR VERS LA BASE APRÈS ALGORITHME 1
            if (gobasealgo1_1 && !eclaireur1->is_moving && eclaireur1_stun_timer <= 0)
            {
                if (eclaireur1->x == base1x && eclaireur1->y == base1y)
                {
                    gobasealgo1_1 = 0;

                    // Maintenant on peut supprimer les connaissances et préparer l'algo 2
                    for (int i = 0; i < nbligne; i++)
                    {
                        for (int j = 0; j < nbcol; j++)
                        {
                            visite1[i][j] = 0;
                            mur_connu1[i][j] = 0;
                        }
                    }

                    // Copier à nouveau les terrains dans mur_connu
                    copier_terrains(mur_reel, mur_connu1, nbligne, nbcol);

                    // Réinitialiser les variables pour l'algorithme 2
                    visite1[eclaireur1->x][eclaireur1->y] = 1;
                    exploration_active1 = 1;
                    exploration_terminee1 = 0;
                    gobase1 = 0;
                    attendre_fin_animation1 = 0;

                    // Libérer l'ancien chemin
                    if (eclaireur1->chemin)
                    {
                        for (int i = 0; i < nbligne; i++)
                        {
                            free(eclaireur1->chemin[i]);
                        }
                        free(eclaireur1->chemin);
                        eclaireur1->chemin = NULL;
                    }

                    printf("🚀 ALGORITHME 2 PRÊT - Exploration vers banque (%d,%d)\n", bankx1, banky1);
                }
                else if (eclaireur1->chemin != NULL)
                {
                    int current_step = eclaireur1->chemin[eclaireur1->x][eclaireur1->y];
                    int next_step = current_step - 1;

                    // Directions possibles
                    int dx[4] = {-1, 1, 0, 0}; // Nord, Sud, Ouest, Est
                    int dy[4] = {0, 0, -1, 1};
                    int directions[4] = {0, 2, 1, 3}; // Correspondance avec start_move

                    // Chercher la prochaine case dans le chemin optimal
                    for (int d = 0; d < 4; d++)
                    {
                        int nx = eclaireur1->x + dx[d];
                        int ny = eclaireur1->y + dy[d];

                        // Vérifier les limites
                        if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol)
                        {
                            // Si cette case est la suivante dans le chemin
                            if (eclaireur1->chemin[nx][ny] == next_step)
                            {
                                start_move(eclaireur1, directions[d], mur_reel, nbligne, nbcol);
                                break;
                            }
                        }
                    }
                }
            }

            // ALGORITHME 2 - SEULEMENT si pas de retour en cours
            if (etat1 && !gobasealgo1_1 && eclaireur1_stun_timer <= 0)
            {
                moovebotdstknown(mur_connu1, mur_reel, visite1, eclaireur1, nbligne, nbcol,
                                 base1x, base1y, bankx1, banky1, &gobase1, &exploration_active1,
                                 &exploration_terminee1, &attendre_fin_animation1, &bankmoney);
            }
        }

        // Répéter pour l'éclaireur 2
        if (caralive2)
        {
            // ALGORITHME 1 - Recherche de la banque pour éclaireur 2
            if (etat2 == 0 && !eclaireur2->is_moving && eclaireur2_stun_timer <= 0)
            {
                int newx = eclaireur2->x;
                int newy = eclaireur2->y;
                etat2 = effectuer_mouvement_voiture(mur_reel, mur_connu2, visite2, compteur_traversees2, &O2, nbligne, nbcol, bankx2, banky2, &newx, &newy);

                if (newx != eclaireur2->x || newy != eclaireur2->y) // Si il y a eu un mouvement
                {
                    if (newx - eclaireur2->x == 1)
                    { // deplacement bas
                        start_move(eclaireur2, 2, mur_reel, nbligne, nbcol);
                    }
                    else if (newx - eclaireur2->x == -1)
                    { // deplacement haut
                        start_move(eclaireur2, 0, mur_reel, nbligne, nbcol);
                    }
                    else if (newy - eclaireur2->y == 1)
                    { // deplacement droit
                        start_move(eclaireur2, 3, mur_reel, nbligne, nbcol);
                    }
                    else if (newy - eclaireur2->y == -1)
                    { // deplacement gauche
                        start_move(eclaireur2, 1, mur_reel, nbligne, nbcol);
                    }
                }

                if (etat2) // on a trouvé la banque 2
                {
                    printf("🏦 BANQUE 2 TROUVÉE à (%d,%d) - Calcul du chemin retour\n", bankx2, banky2);
                    visite2[bankx2][banky2] = 1;
                    eclaireur2->chemin = calculcheminretour(mur_reel, visite2, nbligne, nbcol, eclaireur2->x, eclaireur2->y, base2x, base2y);
                    gobasealgo1_2 = 1; // on fait le chemin retour après l'algo 1
                    bankmoney -= 2500;
                    printf("🔄 Début du retour vers la base pour éclaireur 2\n");
                }
            }

            // RETOUR VERS LA BASE APRÈS ALGORITHME 1
            if (gobasealgo1_2 && !eclaireur2->is_moving && eclaireur2_stun_timer <= 0)
            {
                if (eclaireur2->x == base2x && eclaireur2->y == base2y)
                {
                    printf("🏠 RETOUR À LA BASE TERMINÉ - Préparation algorithme 2\n");
                    gobasealgo1_2 = 0;

                    // Maintenant on peut supprimer les connaissances et préparer l'algo 2
                    for (int i = 0; i < nbligne; i++)
                    {
                        for (int j = 0; j < nbcol; j++)
                        {
                            visite2[i][j] = 0;
                            mur_connu2[i][j] = 0;
                        }
                    }

                    // Copier à nouveau les terrains dans mur_connu
                    copier_terrains(mur_reel, mur_connu2, nbligne, nbcol);

                    // Réinitialiser les variables pour l'algorithme 2
                    visite2[eclaireur2->x][eclaireur2->y] = 1;
                    exploration_active2 = 1;
                    exploration_terminee2 = 0;
                    gobase2 = 0;
                    attendre_fin_animation2 = 0;

                    // Libérer l'ancien chemin
                    if (eclaireur2->chemin)
                    {
                        for (int i = 0; i < nbligne; i++)
                        {
                            free(eclaireur2->chemin[i]);
                        }
                        free(eclaireur2->chemin);
                        eclaireur2->chemin = NULL;
                    }

                    printf("🚀 ALGORITHME 2 PRÊT - Exploration vers banque (%d,%d)\n", bankx2, banky2);
                }
                else if (eclaireur2->chemin != NULL)
                {
                    int current_step = eclaireur2->chemin[eclaireur2->x][eclaireur2->y];
                    int next_step = current_step - 1;

                    // Directions possibles
                    int dx[4] = {-1, 1, 0, 0}; // Nord, Sud, Ouest, Est
                    int dy[4] = {0, 0, -1, 1};
                    int directions[4] = {0, 2, 1, 3}; // Correspondance avec start_move

                    // Chercher la prochaine case dans le chemin optimal
                    for (int d = 0; d < 4; d++)
                    {
                        int nx = eclaireur2->x + dx[d];
                        int ny = eclaireur2->y + dy[d];

                        // Vérifier les limites
                        if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol)
                        {
                            // Si cette case est la suivante dans le chemin
                            if (eclaireur2->chemin[nx][ny] == next_step)
                            {
                                start_move(eclaireur2, directions[d], mur_reel, nbligne, nbcol);
                                break;
                            }
                        }
                    }
                }
            }

            // ALGORITHME 2 - SEULEMENT si pas de retour en cours
            if (etat2 && !gobasealgo1_2 && eclaireur2_stun_timer <= 0)
            {
                moovebotdstknown(mur_connu2, mur_reel, visite2, eclaireur2, nbligne, nbcol,
                                 base2x, base2y, bankx2, banky2, &gobase2, &exploration_active2,
                                 &exploration_terminee2, &attendre_fin_animation2, &bankmoney);
            }
        }

        // *** NOUVELLE GESTION DES COLLISIONS AVEC SYSTÈME DE VIES ***

        // Vérifier collision avec éclaireur 1
        if (caralive1 && mycar->x == eclaireur1->x && mycar->y == eclaireur1->y && 
            distance(base1x, base1y, mycar->x, mycar->y) > 3 && 
            distance(bankx1, banky1, mycar->x, mycar->y) > 3)
        {
            int result = handle_life_loss(&vie_system, 1, eclaireur1, mur_connu1, visite1, 
                                        compteur_traversees1, &O1, nbligne, nbcol, base1x, base1y, 
                                        &etat1, &exploration_active1, &exploration_terminee1, 
                                        &gobase1, &gobasealgo1_1, &attendre_fin_animation1, mur_reel); // AJOUT mur_reel
            
            if (result == 2) // Mort définitive
            {
                caralive1 = 0;
                printf("💀 ÉCLAIREUR 1 ÉLIMINÉ DÉFINITIVEMENT!\n");
            }
            else if (result == 1) // Vie perdue mais pas mort
            {
                printf("🔄 Éclaireur 1 respawn à sa base\n");
            }
        }

        // Vérifier collision avec éclaireur 2
        if (caralive2 && mycar->x == eclaireur2->x && mycar->y == eclaireur2->y && 
            distance(base2x, base2y, mycar->x, mycar->y) > 3 && 
            distance(bankx2, banky2, mycar->x, mycar->y) > 3)
        {
            int result = handle_life_loss(&vie_system, 2, eclaireur2, mur_connu2, visite2, 
                                        compteur_traversees2, &O2, nbligne, nbcol, base2x, base2y, 
                                        &etat2, &exploration_active2, &exploration_terminee2, 
                                        &gobase2, &gobasealgo1_2, &attendre_fin_animation2, mur_reel); // AJOUT mur_reel
            
            if (result == 2) // Mort définitive
            {
                caralive2 = 0;
                printf("💀 ÉCLAIREUR 2 ÉLIMINÉ DÉFINITIVEMENT!\n");
            }
            else if (result == 1) // Vie perdue mais pas mort
            {
                printf("🔄 Éclaireur 2 respawn à sa base\n");
            }
        }


if (caralive2 && mycar->x == eclaireur2->x && mycar->y == eclaireur2->y && 
            distance(base2x, base2y, mycar->x, mycar->y) > 3 && 
            distance(bankx2, banky2, mycar->x, mycar->y) > 3)
        {
            int result = handle_life_loss(&vie_system, 2, eclaireur2, mur_connu2, visite2, 
                                        compteur_traversees2, &O2, nbligne, nbcol, base2x, base2y, 
                                        &etat2, &exploration_active2, &exploration_terminee2, 
                                        &gobase2, &gobasealgo1_2, &attendre_fin_animation2, mur_reel); // AJOUT mur_reel
            
            if (result == 2) // Mort définitive
            {
                caralive2 = 0;
                printf("💀 ÉCLAIREUR 2 ÉLIMINÉ DÉFINITIVEMENT!\n");
            }
            else if (result == 1) // Vie perdue mais pas mort
            {
                printf("🔄 Éclaireur 2 respawn à sa base\n");
            }
        }


        // *** CONDITION DE FIN DE JEU ***
        if (!caralive1 && !caralive2)
        {
            printf("🏆 VICTOIRE! Tous les éclaireurs ont été éliminés!\n");
            printf("🎉 FÉLICITATIONS! Vous avez gagné la partie!\n");

            // Petit délai pour laisser le temps de voir le message
            SDL_Delay(3000);
            program_on = SDL_FALSE;
        }

        // Vérifier si la banque est vide (condition de défaite)
        if (bankmoney <= 0)
        {
            printf("💸 DÉFAITE! La banque a été complètement vidée!\n");
            printf("💰 Les éclaireurs ont réussi leur mission!\n");

            // Petit délai pour laisser le temps de voir le message
            SDL_Delay(3000);
            program_on = SDL_FALSE;
        }

        // === AFFICHAGE ===

        // Affichage normal du labyrinthe
        renderertiles = afficheSDL(mur_reel, nbcol, nbligne, renderertiles, wtiles, htiles);

        // Afficher les banques
        render_item(&banque1, renderertiles, nbcol, nbligne, wtiles, htiles);
        render_item(&banque2, renderertiles, nbcol, nbligne, wtiles, htiles);

        // Afficher les objets collectibles
        render_item(&bidon, renderertiles, nbcol, nbligne, wtiles, htiles);
        render_item(&cadenas, renderertiles, nbcol, nbligne, wtiles, htiles);
        render_item(&flag1, renderertiles, nbcol, nbligne, wtiles, htiles);
        render_item(&flag2, renderertiles, nbcol, nbligne, wtiles, htiles);

        // Afficher les voitures avec animation ET effet de clignotement pour l'invulnérabilité
        if (caralive1)
        {
            renderertiles = render_eclaireur_with_invulnerability(nbcol, nbligne, renderertiles, wtiles, htiles,
                                                                  eclaireur1, eclaireur1_texture[eclaireur1->orientation], 1,
                                                                  vie_system.invulnerabilite_timer1);
        }

        if (caralive2)
        {
            renderertiles = render_eclaireur_with_invulnerability(nbcol, nbligne, renderertiles, wtiles, htiles,
                                                                  eclaireur2, eclaireur2_texture[eclaireur2->orientation], 1,
                                                                  vie_system.invulnerabilite_timer2);
        }

        // Afficher le joueur (police)
        renderertiles = affichecar_animated_game(nbcol, nbligne, renderertiles, wtiles, htiles,
                                                 mycar, cartexture[mycar->orientation], 0);

        // Appliquer les effets visuels si actifs
        if (visual_effect_timer > 0)
        {
            // Capturer le rendu actuel
            if (original_surface)
                SDL_FreeSurface(original_surface);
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
                                                  center_x, center_y, 500);
                    break;
                case 2: // Zoom (cadenas)
                    transformed = rotationpartiel(original_surface,
                                                  sin(visual_effect_timer * 0.2) * 10, // Oscillation plus rapide
                                                  center_x, center_y, 500);
                    break;
                }

                if (transformed)
                {
                    // Convertir la surface transformée en texture et l'afficher
                    if (effect_texture)
                        SDL_DestroyTexture(effect_texture);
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
                printf("✨ Effet visuel terminé.\n");
            }
        }

        // Afficher la barre d'argent de la banque
        {
            int bar_width = 200;
            int bar_height = 20;
            int bar_x = 10;
            int bar_y = 10;

            // Calculer le pourcentage d'argent restant
            float money_percentage = (float)bankmoney / 10000.0f;
            int filled_width = (int)(bar_width * money_percentage);

            // Fond de la barre (rouge)
            SDL_Rect bg_rect = {bar_x, bar_y, bar_width, bar_height};
            SDL_SetRenderDrawColor(renderertiles, 100, 0, 0, 255);
            SDL_RenderFillRect(renderertiles, &bg_rect);

            // Partie remplie de la barre (vert)
            if (filled_width > 0)
            {
                SDL_Rect filled_rect = {bar_x, bar_y, filled_width, bar_height};
                SDL_SetRenderDrawColor(renderertiles, 0, 255, 0, 255);
                SDL_RenderFillRect(renderertiles, &filled_rect);
            }

            // Bordure de la barre (blanc)
            SDL_SetRenderDrawColor(renderertiles, 255, 255, 255, 255);
            SDL_RenderDrawRect(renderertiles, &bg_rect);
        }

        // *** AFFICHER LE SYSTÈME DE VIES ***
        render_lives_display(renderertiles, &vie_system, wtiles);

        // Afficher les informations de statut dans la console
        static int last_displayed_money = -1;
        static int last_lives1 = -1;
        static int last_lives2 = -1;

        if (bankmoney != last_displayed_money ||
            vie_system.vies_eclaireur1 != last_lives1 ||
            vie_system.vies_eclaireur2 != last_lives2)
        {
            last_displayed_money = bankmoney;
            last_lives1 = vie_system.vies_eclaireur1;
            last_lives2 = vie_system.vies_eclaireur2;

            printf("💰 Argent: %d/10000 | 🔴 Vies Éclaireur 1: %d/%d | 🔵 Vies Éclaireur 2: %d/%d\n",
                   bankmoney, vie_system.vies_eclaireur1, vie_system.max_vies,
                   vie_system.vies_eclaireur2, vie_system.max_vies);
        }

        SDL_RenderPresent(renderertiles);
        SDL_Delay(16); // ~60 FPS
    }

    // === NETTOYAGE FINAL ===

    printf("🧹 Nettoyage des ressources...\n");

    // Nettoyage des chemins des éclaireurs
    if (eclaireur1->chemin)
    {
        for (int i = 0; i < nbligne; i++)
        {
            free(eclaireur1->chemin[i]);
        }
        free(eclaireur1->chemin);
    }

    if (eclaireur2->chemin)
    {
        for (int i = 0; i < nbligne; i++)
        {
            free(eclaireur2->chemin[i]);
        }
        free(eclaireur2->chemin);
    }

    // Nettoyage des effets visuels
    if (original_surface)
        SDL_FreeSurface(original_surface);
    if (effect_texture)
        SDL_DestroyTexture(effect_texture);

    // Nettoyage des textures
    for (int i = 0; i < 4; i++)
    {
        if (cartexture[i])
            SDL_DestroyTexture(cartexture[i]);
        if (eclaireur1_texture[i])
            SDL_DestroyTexture(eclaireur1_texture[i]);
        if (eclaireur2_texture[i])
            SDL_DestroyTexture(eclaireur2_texture[i]);
    }

    if (bidon_texture)
        SDL_DestroyTexture(bidon_texture);
    if (cadenas_texture)
        SDL_DestroyTexture(cadenas_texture);
    if (banque1_texture)
        SDL_DestroyTexture(banque1_texture);
    if (banque2_texture)
        SDL_DestroyTexture(banque2_texture);
    if (flag1_texture)
        SDL_DestroyTexture(flag1_texture);
    if (flag2_texture)
        SDL_DestroyTexture(flag2_texture);

    // Nettoyage SDL
    SDL_DestroyRenderer(renderertiles);
    SDL_DestroyWindow(windowtiles);

    // Nettoyage des structures de données
    libere_graphe_aretes(graphe);
    libere_matrice(mur_reel, nbligne);

    libere_matrice(mur_connu1, nbligne);
    libere_matrice(visite1, nbligne);
    libere_matrice(compteur_traversees1, nbligne);

    libere_matrice(mur_connu2, nbligne);
    libere_matrice(visite2, nbligne);
    libere_matrice(compteur_traversees2, nbligne);

    // Nettoyage des voitures
    free(eclaireur1);
    free(eclaireur2);
    free(mycar);

    // Nettoyage des arbres BST (si nécessaire)
    if (O1)
    {
        // bstFree(O1); // Décommentez si vous avez une fonction de libération BST
    }
    if (O2)
    {
        // bstFree(O2); // Décommentez si vous avez une fonction de libération BST
    }

    IMG_Quit();
    SDL_Quit();

    printf("🎮 Fin du jeu. Merci d'avoir joué!\n");
    return 0;
}