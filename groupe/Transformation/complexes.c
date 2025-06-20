#include "complexes.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

cartesien pol_to_cart(polaire p)
{
    cartesien res;
    res.a = p.r * cos(p.theta);
    res.b = p.r * sin(p.theta);
    return res;
}

polaire cart_to_pol(cartesien c)
{
    polaire res;
    res.r = sqrt(c.a * c.a + c.b * c.b);
    res.theta = atan2(c.b, c.a);
    return res;
}

complexe *rotationorigine(complexe *nb, double theta)
{
    if (nb->etat == 0)
    {
        nb->x.pol = cart_to_pol(nb->x.cart);
        nb->etat = 1;
    }
    nb->x.pol.theta += theta;
    nb->x.cart = pol_to_cart(nb->x.pol);
    nb->etat = 0;
    return nb;
}

Uint32 get_pixel(SDL_Surface *surface, int x, int y)
{
    Uint8 *p = (Uint8 *)surface->pixels              // Donnée de l'image
               + y * surface->pitch                  // y * nombre d'octets entre les lignes
               + x * surface->format->BytesPerPixel; // x * nombre d'octet pr stocker un pixel donc p donne un pointeur sur un Uint8 de coordonées x,y de l'image
    Uint32 pixel;
    memcpy(&pixel, p, surface->format->BytesPerPixel);
    return pixel;
}

void set_pixel(SDL_Surface *surface, int x, int y, Uint32 pixel)
{
    Uint8 *p = (Uint8 *)surface->pixels + y * surface->pitch + x * surface->format->BytesPerPixel;
    memcpy(p, &pixel, surface->format->BytesPerPixel);
}

SDL_Surface *zoom(SDL_Surface *image, double facteur, int cx, int cy)
{

    SDL_Surface *zoomed = SDL_CreateRGBSurface(0, image->w, image->h, 32,
                                               image->format->Rmask,
                                               image->format->Gmask,
                                               image->format->Bmask,
                                               image->format->Amask);

    for (int y = 0; y < zoomed->h; y++)
    {
        for (int x = 0; x < zoomed->w; x++)
        {
            complexe nb;
            nb.x.cart.a = x - cx;
            nb.x.cart.b = y - cy;
            nb.etat = 0;

            // Zoom inverse (division) pour retrouver le pixel source
            nb.x.cart.a /= facteur;
            nb.x.cart.b /= facteur;

            int src_x = (int)(nb.x.cart.a + cx);
            int src_y = (int)(nb.x.cart.b + cy);

            if (src_x >= 0 && src_x < image->w && src_y >= 0 && src_y < image->h)
            {
                Uint32 pixel = get_pixel(image, src_x, src_y);
                set_pixel(zoomed, x, y, pixel);
            }
        }
    }
    return zoomed;
}
SDL_Surface *translation(SDL_Surface *image, int dx, int dy)
{

    SDL_Surface *translated = SDL_CreateRGBSurface(0, image->w, image->h, 32,
                                                   image->format->Rmask,
                                                   image->format->Gmask,
                                                   image->format->Bmask,
                                                   image->format->Amask);

    for (int y = 0; y < translated->h; y++)
    {
        for (int x = 0; x < translated->w; x++)
        {
            int src_x = x - dx;
            int src_y = y - dy;

            if (src_x >= 0 && src_x < image->w && src_y >= 0 && src_y < image->h)
            {
                Uint32 pixel = get_pixel(image, src_x, src_y);
                set_pixel(translated, x, y, pixel);
            }
        }
    }
    return translated;
}

SDL_Surface *rotate(SDL_Surface *original, double angle_deg, int cx, int cy)
{
    SDL_Surface *rotated = SDL_CreateRGBSurface(0, original->w, original->h, 32,
                                                original->format->Rmask,
                                                original->format->Gmask,
                                                original->format->Bmask,
                                                original->format->Amask);

    double angle = angle_deg * M_PI / 180.0;

    for (int y = 0; y < rotated->h; y++)
    {
        for (int x = 0; x < rotated->w; x++)
        {
            complexe nb;
            nb.x.cart.a = x - cx;
            nb.x.cart.b = y - cy;
            nb.etat = 0;

            rotationorigine(&nb, -angle); // rotation inverse
            double src_fx = nb.x.cart.a + cx;
            double src_fy = nb.x.cart.b + cy;

            int src_x = (int)(src_fx + 0.5); // arrondi
            int src_y = (int)(src_fy + 0.5);

            if (src_x >= 0 && src_x < original->w && src_y >= 0 && src_y < original->h)
            {
                Uint32 pixel = get_pixel(original, src_x, src_y);
                set_pixel(rotated, x, y, pixel);
            }
            else
            {
                set_pixel(rotated, x, y, SDL_MapRGBA(rotated->format, 0, 0, 0, 0)); // fond noir
            }
        }
    }

    return rotated;
}

SDL_Surface *rotationpartiel(SDL_Surface *original, double angle_deg, int cx, int cy, int dist)
{
    SDL_Surface *rotated = SDL_CreateRGBSurface(0, original->w, original->h, 32,
                                                original->format->Rmask,
                                                original->format->Gmask,
                                                original->format->Bmask,
                                                original->format->Amask);

    double angle = angle_deg * M_PI / 180.0;

    for (int y = 0; y < rotated->h; y++)
    {
        for (int x = 0; x < rotated->w; x++)
        {
            complexe nb;
            nb.x.cart.a = x - cx;
            nb.x.cart.b = y - cy;
            nb.x.pol = cart_to_pol(nb.x.cart);
            nb.etat = 1;

            if (nb.x.pol.r < dist) // si le point appartient au cercle
            {
                double r_norm = nb.x.pol.r / dist;
                double alpha = 4 * r_norm * (1.0 - r_norm); // FORMULE DE LA PARABOLE INVERSEE 4x(1-x) quand la r/dist=1 alpha=0 et quand r=0 on est au centre alors alpha=0
                rotationorigine(&nb, -angle * alpha); 
                double src_fx = nb.x.cart.a + cx;
                double src_fy = nb.x.cart.b + cy;

                int src_x = (int)(src_fx + 0.5);
                int src_y = (int)(src_fy + 0.5);

                if (src_x >= 0 && src_x < original->w && src_y >= 0 && src_y < original->h)
                {
                    Uint32 pixel = get_pixel(original, src_x, src_y);
                    set_pixel(rotated, x, y, pixel);
                }
                else
                {
                    set_pixel(rotated, x, y, SDL_MapRGBA(rotated->format, 0, 0, 0, 0)); // fond noir
                }
            }
            else
            {
                set_pixel(rotated, x, y, get_pixel(original, x, y));
            }
        }
    }

    return rotated;
}

SDL_Surface *zoompartiel(SDL_Surface *original, int facteur, int cx, int cy, int dist)
{
    SDL_Surface *zoomed = SDL_CreateRGBSurface(0, original->w, original->h, 32,
                                               original->format->Rmask,
                                               original->format->Gmask,
                                               original->format->Bmask,
                                               original->format->Amask);
    if (!zoomed)
    {
        printf("Erreur création surface zoomée : %s\n", SDL_GetError());
        return NULL;
    }

    for (int x = 0; x < original->w; x++)
    {
        for (int y = 0; y < original->h; y++)
        {
            complexe nb;
            nb.x.cart.a = x - cx;
            nb.x.cart.b = y - cy;
            nb.x.pol = cart_to_pol(nb.x.cart);
            nb.etat = 1;

            if (nb.x.pol.r < dist)
            {
                double r = nb.x.pol.r;
                double t = 1.0 - (r / dist);
                if (t < 0.0)
                    t = 0.0;

                double smooth_t = t * t;
                double max_effective = 1.3 + 0.3 * (facteur - 1);
                double local_zoom = 1.0 + smooth_t * (max_effective - 1.0);

                double dx = x - cx;
                double dy = y - cy;
                double src_x = cx + dx / local_zoom;
                double src_y = cy + dy / local_zoom;

                int sx = (int)round(src_x);
                int sy = (int)round(src_y);

                if (sx >= 0 && sx < original->w && sy >= 0 && sy < original->h)
                {
                    Uint32 pixel = get_pixel(original, sx, sy);
                    set_pixel(zoomed, x, y, pixel);
                }
                else
                {
                    Uint32 pixel = SDL_MapRGBA(zoomed->format, 0, 0, 0, 0);
                    set_pixel(zoomed, x, y, pixel);
                }
            }
            else
            {
                Uint32 pixel = get_pixel(original, x, y);
                set_pixel(zoomed, x, y, pixel);
            }
        }
    }

    return zoomed;
}

SDL_Surface *translationpartiel(SDL_Surface *image, int dx, int dy)
{
    SDL_Surface *translated = SDL_CreateRGBSurface(0, image->w, image->h, 32,
                                                   image->format->Rmask,
                                                   image->format->Gmask,
                                                   image->format->Bmask,
                                                   image->format->Amask);

    if (!translated) {
        fprintf(stderr, "Erreur lors de la création de la surface : %s\n", SDL_GetError());
        return NULL;
    }

    SDL_SetSurfaceBlendMode(translated, SDL_BLENDMODE_NONE);

    for (int y = 0; y < translated->h; y++)
    {
        for (int x = 0; x < translated->w; x++)
        {
            int src_x = x - dx;
            int src_y = y - dy;
            
            if (src_x < 0) src_x = 0;
            if (src_x >= image->w) src_x = image->w - 1;
            if (src_y < 0) src_y = 0;
            if (src_y >= image->h) src_y = image->h - 1;

            Uint32 pixel = get_pixel(image, src_x, src_y);
            set_pixel(translated, x, y, pixel);
        }
    }

    return translated;
}
