#ifndef EFFETS_SPECIAUX_H
#define EFFETS_SPECIAUX_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <math.h>
#define M_PI 3.14159265358979323846

// === Structures pour nombres complexes ===
typedef struct {
  double a; // Partie réelle (x)
  double b; // Partie imaginaire (y)
} cartesien;

typedef struct {
  double r;     // module
  double theta; // argument (en radians)
} polaire;

typedef union {
  cartesien cart;
  polaire pol;
} complexeunion;

typedef struct {
  complexeunion data;
  int est_polaire; // 0 = cartésien, 1 = polaire
} complexe;

// === Fonctions utilitaires ===
polaire cart_to_pol(cartesien c);
cartesien pol_to_cart(polaire p);
void update_complexe(complexe *z);

cartesien coordonnee_image_vers_complexe(int i, int j, int height);
void complexe_vers_coordonnee_image(cartesien z, int height, int *i, int *j);

// === Transformations géométriques ===
cartesien transformation_inverse(cartesien z_prime, double alpha, cartesien z0);
cartesien transformation_rotation(cartesien z_prime, double theta,
                                  cartesien z0);
cartesien transformation_rotation_progressive(cartesien z_prime, cartesien z0,
                                              double theta_max, double d0,
                                              double d1, double dmax);
cartesien rotation_point(cartesien z, cartesien z0, double theta);

void rotation_seule(Uint32 *src_pixels, Uint32 *dst_pixels, int width,
                    int height, double theta, complexe z0,
                    Uint32 default_color);

void zoom_continu(Uint32 *src_pixels, Uint32 *dst_pixels, int width, int height,
                  double alpha, complexe z0, Uint32 default_color);

void translation_simple(Uint32 *src_pixels, Uint32 *dst_pixels, int width,
                        int height, double tx, double ty, Uint32 default_color);

void rotation_partielle(Uint32 *src_pixels, Uint32 *dst_pixels, int width,
                        int height, double theta, complexe z0, SDL_Rect zone,
                        Uint32 default_color);

void zoom_brut(Uint32 *src_pixels, Uint32 *dst_pixels, int width, int height,
               double alpha, complexe z0, Uint32 default_color);

void zoom_progressif(Uint32 *src_pixels, Uint32 *dst_pixels, int width,
                     int height, double alpha, complexe z0, SDL_Rect zone,
                     Uint32 default_color);

void applique_rotation_progressive(Uint32 *src_pixels, Uint32 *dst_pixels,
                                   int width, int height, double theta_max,
                                   double d0, double d1, double dmax,
                                   complexe z0, Uint32 default_color);
#endif
