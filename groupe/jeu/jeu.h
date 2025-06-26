#ifndef JEU
#define JEU

#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "../graphes/partition.h"
#include "../graphes/graphe_adjacence.h"
#include "../graphes/graphe_aretes.h"
#include "../parcoursgraphe/bfs.h"
#include "../parcoursgraphe/a_star.h"
#define HAUT 2
#define BAS 4
#define DROIT 8
#define GAUCHE 1
#define ROUTE 0
#define HERBE 16
#define EAU 32
#define ANIMATION_FRAMES 60 // Réduction du nombre de frames pour plus de réactivité
#define MAXCHEMIN
typedef struct
{
    int x;
    int y;
    int orientation; // 0 -> Nord / 1 -> Ouest / 2 -> Sud / 3 -> Est
    int **chemin; //pour faire le chemin retour
    int count; //compteur pour chemin retour a la base
    // Système d'animation
    int is_moving;           // 1 si en mouvement, 0 si statique
    int target_x, target_y;  // Destination de l'animation
    int animation_frame;     // Frame actuelle de l'animation (0 à ANIMATION_FRAMES)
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

int can_move(int **mur, int from_x, int from_y, int direction, int nbligne, int nbcol);
void start_move(car *mycar, int direction, int **mur, int nbligne, int nbcol);
void update_animation(car *mycar);
SDL_Renderer *affichecar_animated(int nbcol, int nbligne, SDL_Renderer *renderer,
                                  int window_width, int window_height,
                                  car *mycar, SDL_Texture *texture);
void draw_car_point(SDL_Renderer *renderer, car *mycar, int wdroite, int hdroite, int nbcol, int nbligne);
int play();
#endif 