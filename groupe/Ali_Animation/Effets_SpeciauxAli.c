#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "Effets_SpeciauxAli.h"

// Convertit un nombre complexe exprimé en coordonnées cartésiennes (a,b)
// en coordonnées polaires (module r, argument theta en radians)
polaire cart_to_pol(cartesien c)
{
    polaire p;
    p.r = hypot(c.a, c.b);     // Calcul du module : racine de (a² + b²)
    p.theta = atan2(c.b, c.a); // Calcul de l’angle en radians avec atan2
    return p;
}

// Convertit un nombre complexe exprimé en coordonnées polaires
// (r, theta) en coordonnées cartésiennes (a,b)
cartesien pol_to_cart(polaire p)
{
    cartesien c;
    c.a = p.r * cos(p.theta); // a = r * cos(theta)
    c.b = p.r * sin(p.theta); // b = r * sin(theta)
    return c;
}

// Met à jour les deux représentations cartésienne et polaire dans la structure complexe
// En fonction du champ est_polaire, on calcule la représentation alternative
void update_complexe(complexe *z)
{
    if (z->est_polaire)
        z->data.cart = pol_to_cart(z->data.pol);
    else
        z->data.pol = cart_to_pol(z->data.cart);
}

// Transforme les coordonnées pixel (i,j) de l’image en coordonnées complexes (a,b)
// avec a = position horizontale + 0.5, b = hauteur - position verticale - 0.5
cartesien coordonnee_image_vers_complexe(int i, int j, int height)
{
    cartesien z;
    z.a = j + 0.5;
    z.b = height - i - 0.5;
    return z;
}

// Transforme les coordonnées complexes (a,b) en coordonnées pixels (i,j)
// inverse de la fonction précédente, en tenant compte de la hauteur de l’image
void complexe_vers_coordonnee_image(cartesien z, int height, int *i, int *j)
{
    *i = (int)(height - z.b);
    *j = (int)(z.a);
}

// Transformation inverse du zoom : calcule la position dans l’image source
// correspondant à la position transformée z_prime, selon un facteur de zoom alpha
cartesien transformation_inverse(cartesien z_prime, double alpha, cartesien z0)
{
    cartesien z;
    z.a = (z_prime.a - z0.a) / alpha + z0.a;
    z.b = (z_prime.b - z0.b) / alpha + z0.b;
    return z;
}

// Transformation rotation : rotation de l’image autour du point z0 d’un angle theta (radians)
// Utilise les formules classiques de rotation dans le plan complexe (avec signe -theta pour sens inverse)
cartesien transformation_rotation(cartesien z_prime, double theta, cartesien z0)
{
    double x = z_prime.a - z0.a;
    double y = z_prime.b - z0.b;

    double x_rot = x * cos(-theta) - y * sin(-theta);
    double y_rot = x * sin(-theta) + y * cos(-theta);

    cartesien z;
    z.a = x_rot + z0.a;
    z.b = y_rot + z0.b;
    return z;
}

// Fonction de rotation simple de l’image :
// Pour chaque pixel de destination, calcule la position source correspondant à la rotation
// Si la position est hors de l’image source, applique la couleur par défaut
void rotation_seule(Uint32 *src_pixels, Uint32 *dst_pixels, int width, int height,
                    double theta, complexe z0, Uint32 default_color)
{
    cartesien centre = z0.data.cart;
    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            cartesien z_prime = coordonnee_image_vers_complexe(i, j, height);
            cartesien z = transformation_rotation(z_prime, theta, centre);

            double uf = height - z.b;
            double vf = z.a;

            int u0 = (int)floor(uf);
            int v0 = (int)floor(vf);

            if (u0 >= 0 && u0 < height && v0 >= 0 && v0 < width)
                dst_pixels[i * width + j] = src_pixels[u0 * width + v0];
            else
                dst_pixels[i * width + j] = default_color;
        }
    }
}

// Zoom continu avec interpolation bilinéaire :
// Calcule la position source inverse du pixel zoomé, puis réalise une interpolation pour lisser
void zoom_continu(Uint32 *src_pixels, Uint32 *dst_pixels, int width, int height,
                  double alpha, complexe z0, Uint32 default_color)
{
    cartesien centre = z0.data.cart;
    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            cartesien z_prime = coordonnee_image_vers_complexe(i, j, height);
            cartesien z = transformation_inverse(z_prime, alpha, centre);

            double uf = height - z.b;
            double vf = z.a;

            int u0 = (int)floor(uf);
            int v0 = (int)floor(vf);
            int u1 = u0 + 1;
            int v1 = v0 + 1;

            double du = uf - u0;
            double dv = vf - v0;

            // Vérifie que les pixels pour interpolation sont dans l’image source
            if (u0 >= 0 && u1 < height && v0 >= 0 && v1 < width)
            {
                // Récupération des pixels voisins
                Uint32 p00 = src_pixels[u0 * width + v0];
                Uint32 p10 = src_pixels[u1 * width + v0];
                Uint32 p01 = src_pixels[u0 * width + v1];
                Uint32 p11 = src_pixels[u1 * width + v1];

                // Extraction des composantes RGBA (format RGBA8888)
                Uint8 r00 = (p00 >> 24) & 0xFF;
                Uint8 g00 = (p00 >> 16) & 0xFF;
                Uint8 b00 = (p00 >> 8) & 0xFF;
                Uint8 a00 = (p00) & 0xFF;

                Uint8 r10 = (p10 >> 24) & 0xFF;
                Uint8 g10 = (p10 >> 16) & 0xFF;
                Uint8 b10 = (p10 >> 8) & 0xFF;
                Uint8 a10 = (p10) & 0xFF;

                Uint8 r01 = (p01 >> 24) & 0xFF;
                Uint8 g01 = (p01 >> 16) & 0xFF;
                Uint8 b01 = (p01 >> 8) & 0xFF;
                Uint8 a01 = (p01) & 0xFF;

                Uint8 r11 = (p11 >> 24) & 0xFF;
                Uint8 g11 = (p11 >> 16) & 0xFF;
                Uint8 b11 = (p11 >> 8) & 0xFF;
                Uint8 a11 = (p11) & 0xFF;

                // Interpolation bilinéaire des composantes RGBA
                Uint8 r = (Uint8)((1 - du) * (1 - dv) * r00 + du * (1 - dv) * r10 + (1 - du) * dv * r01 + du * dv * r11);
                Uint8 g = (Uint8)((1 - du) * (1 - dv) * g00 + du * (1 - dv) * g10 + (1 - du) * dv * g01 + du * dv * g11);
                Uint8 b = (Uint8)((1 - du) * (1 - dv) * b00 + du * (1 - dv) * b10 + (1 - du) * dv * b01 + du * dv * b11);
                Uint8 a = (Uint8)((1 - du) * (1 - dv) * a00 + du * (1 - dv) * a10 + (1 - du) * dv * a01 + du * dv * a11);

                // Reconstruction du pixel interpolé dans le buffer destination
                dst_pixels[i * width + j] = (r << 24) | (g << 16) | (b << 8) | a;
            }
            else
            {
                // En dehors des limites, couleur par défaut
                dst_pixels[i * width + j] = default_color;
            }
        }
    }
}

// Translation simple de l’image selon un vecteur (tx, ty)
// Pour chaque pixel destination, calcule la source correspondante
void translation_simple(Uint32 *src_pixels, Uint32 *dst_pixels, int width, int height,
                        double tx, double ty, Uint32 default_color)
{
    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            cartesien z_prime = coordonnee_image_vers_complexe(i, j, height);
            z_prime.a += tx;
            z_prime.b += ty;

            double uf = height - z_prime.b;
            double vf = z_prime.a;

            int u0 = (int)floor(uf);
            int v0 = (int)floor(vf);

            if (u0 >= 0 && u0 < height && v0 >= 0 && v0 < width)
                dst_pixels[i * width + j] = src_pixels[u0 * width + v0];
            else
                dst_pixels[i * width + j] = default_color;
        }
    }
}

// Rotation partielle d’une zone rectangulaire de l’image
// Ne modifie que les pixels dans la zone définie par 'zone'
void rotation_partielle(Uint32 *src_pixels, Uint32 *dst_pixels, int width, int height,
                        double theta, complexe z0, SDL_Rect zone,
                        Uint32 default_color)
{
    cartesien centre = z0.data.cart;

    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            // Teste si le pixel appartient à la zone de rotation
            if (j >= zone.x && j < zone.x + zone.w &&
                i >= zone.y && i < zone.y + zone.h)
            {
                cartesien z_prime = coordonnee_image_vers_complexe(i, j, height);
                cartesien z = transformation_rotation(z_prime, theta, centre);

                double uf = height - z.b;
                double vf = z.a;

                int u0 = (int)floor(uf);
                int v0 = (int)floor(vf);

                if (u0 >= 0 && u0 < height && v0 >= 0 && v0 < width)
                    dst_pixels[i * width + j] = src_pixels[u0 * width + v0];
                else
                    dst_pixels[i * width + j] = default_color;
            }
            else
            {
                // Hors de la zone, copie pixel origine sans transformation
                dst_pixels[i * width + j] = src_pixels[i * width + j];
            }
        }
    }
}

void zoom_brut(Uint32 *src_pixels, Uint32 *dst_pixels, int width, int height,
               double alpha, complexe z0, Uint32 default_color)
{
    cartesien centre = z0.data.cart;
    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            cartesien z_prime = coordonnee_image_vers_complexe(i, j, height);
            cartesien z = transformation_inverse(z_prime, alpha, centre);

            int u, v;
            complexe_vers_coordonnee_image(z, height, &u, &v);

            if (u >= 0 && u < height && v >= 0 && v < width)
            {
                dst_pixels[i * width + j] = src_pixels[u * width + v];
            }
            else
            {
                dst_pixels[i * width + j] = default_color;
            }
        }
    }
}

void zoom_progressif(Uint32 *src_pixels, Uint32 *dst_pixels, int width, int height,
                     double alpha, complexe z0, SDL_Rect zone,
                     Uint32 default_color)
{
    cartesien centre = z0.data.cart;

    double zone_x_centre = zone.x + zone.w / 2.0;
    double zone_y_centre = zone.y + zone.h / 2.0;
    double max_dist_x = fmax(zone_x_centre, width - zone_x_centre);
    double max_dist_y = fmax(zone_y_centre, height - zone_y_centre);

    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            // Distance relative au centre de la zone (en x et y, normalisée)
            double dx = fabs(j - zone_x_centre) / max_dist_x;
            double dy = fabs(i - zone_y_centre) / max_dist_y;
            double d = fmax(dx, dy); // distance normalisée max

            // Interpolation du facteur de zoom entre 1 et alpha
            double local_alpha = 1.0 + (alpha - 1.0) * (1.0 - d);

            // Appliquer transformation inverse avec le facteur local
            cartesien z_prime = coordonnee_image_vers_complexe(i, j, height);
            cartesien z = transformation_inverse(z_prime, local_alpha, centre);

            int u, v;
            complexe_vers_coordonnee_image(z, height, &u, &v);

            if (u >= 0 && u < height && v >= 0 && v < width)
            {
                dst_pixels[i * width + j] = src_pixels[u * width + v];
            }
            else
            {
                dst_pixels[i * width + j] = default_color;
            }
        }
    }
}

cartesien rotation_point(cartesien z, cartesien z0, double theta)
{
    double x = z.a - z0.a;
    double y = z.b - z0.b;

    cartesien rot;
    rot.a = cos(theta) * x - sin(theta) * y + z0.a;
    rot.b = sin(theta) * x + cos(theta) * y + z0.b;
    return rot;
}

cartesien transformation_rotation_progressive(cartesien z_prime, cartesien z0,
                                              double theta_max, double d0, double d1, double dmax)
{
    double dx = z_prime.a - z0.a;
    double dy = z_prime.b - z0.b;
    double mod_z = hypot(dx, dy);

    if (mod_z <= d0)
    {
        return z_prime;
    }
    else if (mod_z <= dmax)
    {
        double angle = -theta_max / (dmax - d0) * (mod_z - d0);
        return rotation_point(z_prime, z0, angle);
    }
    else if (mod_z <= d1)
    {
        double angle = -(theta_max / (dmax - d1) * (mod_z - dmax) + theta_max);
        return rotation_point(z_prime, z0, angle);
    }
    else
    {
        return z_prime;
    }
}


void applique_rotation_progressive(Uint32 *src_pixels, Uint32 *dst_pixels,
                                    int width, int height,
                                    double theta_max, double d0, double d1, double dmax,
                                    complexe z0, Uint32 default_color)
{
    cartesien centre = z0.data.cart;

    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            cartesien z_prime = coordonnee_image_vers_complexe(i, j, height);
            cartesien z = transformation_rotation_progressive(z_prime, centre, theta_max, d0, d1, dmax);

            int u, v;
            complexe_vers_coordonnee_image(z, height, &u, &v);

            if (u >= 0 && u < height && v >= 0 && v < width)
            {
                dst_pixels[i * width + j] = src_pixels[u * width + v];
            }
            else
            {
                dst_pixels[i * width + j] = default_color;
            }
        }
    }
}
