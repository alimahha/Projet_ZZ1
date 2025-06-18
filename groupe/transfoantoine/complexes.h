#ifndef COMPLEXES_H
#define COMPLEXES_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

// Structure pour représenter les coordonnées cartésiennes
typedef struct {
    double a;
    double b;
} cartesien;

// Structure pour représenter les coordonnées polaires
typedef struct {
    double r;
    double theta;
} polaire;

// Union pour les nombres complexes
typedef union {
    cartesien cart;
    polaire pol;
} complexeunion;

// Structure pour les nombres complexes avec état
typedef struct {
    complexeunion x;
    int etat; // 0 pour cartésien, 1 pour polaire
} complexe;

// Structure pour les couleurs RGBA
typedef struct {
    Uint8 r, g, b, a;
} color;

// Fonctions de conversion entre coordonnées cartésiennes et polaires
cartesien pol_to_cart(polaire p);
polaire cart_to_pol(cartesien c);

// Fonction de rotation d'un nombre complexe autour de l'origine
complexe* rotationorigine(complexe* nb, double theta);

// Fonctions utilitaires pour manipuler les pixels
Uint32 get_pixel(SDL_Surface* surface, int x, int y);
void set_pixel(SDL_Surface* surface, int x, int y, Uint32 pixel);

// Fonctions de transformation d'images
SDL_Surface* zoom(SDL_Surface* image, double facteur, int cx, int cy);
SDL_Surface* translation(SDL_Surface* image, int dx, int dy);
SDL_Surface* rotate(SDL_Surface* original, double angle_deg, int cx, int cy);
SDL_Surface* rotationpartielle(SDL_Surface* original, double angle_deg, int cx, int cy, SDL_Rect* rect);

// Fonction pour créer une surface vide avec les mêmes propriétés qu'une surface source
SDL_Surface* create_similar_surface(SDL_Surface* source);

// Fonctions utilitaires pour l'initialisation et le nettoyage
int init_image_library(void);
void cleanup_image_library(void);

#endif // COMPLEXES_H