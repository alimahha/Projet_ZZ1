#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

// === Structures pour nombres complexes ===
typedef struct
{
    double a; // Partie réelle (x)
    double b; // Partie imaginaire (y)
} cartesien;

typedef struct
{
    double r;     // module
    double theta; // argument (en radians)
} polaire;

typedef union
{
    cartesien cart;
    polaire pol;
} complexeunion;

typedef struct
{
    complexeunion data;
    int est_polaire; // 0 = cartésien, 1 = polaire
} complexe;

polaire cart_to_pol(cartesien c)
{
    polaire p;
    p.r = hypot(c.a, c.b);
    p.theta = atan2(c.b, c.a);
    return p;
}

cartesien pol_to_cart(polaire p)
{
    cartesien c;
    c.a = p.r * cos(p.theta);
    c.b = p.r * sin(p.theta);
    return c;
}

void update_complexe(complexe *z)
{
    if (z->est_polaire)
        z->data.cart = pol_to_cart(z->data.pol);
    else
        z->data.pol = cart_to_pol(z->data.cart);
}

cartesien coordonnee_image_vers_complexe(int i, int j, int height)
{
    cartesien z;
    z.a = j + 0.5;
    z.b = height - i - 0.5;
    return z;
}

void complexe_vers_coordonnee_image(cartesien z, int height, int *i, int *j)
{
    *i = (int)(height - z.b);
    *j = (int)(z.a);
}

cartesien transformation_inverse(cartesien z_prime, double alpha, cartesien z0)
{
    cartesien z;
    z.a = (z_prime.a - z0.a) / alpha + z0.a;
    z.b = (z_prime.b - z0.b) / alpha + z0.b;
    return z;
}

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

void rotation_seule(Uint32 *src_pixels, Uint32 *dst_pixels, int width, int height,
                    double theta, complexe z0, Uint32 default_color, SDL_PixelFormat *format)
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

void zoom_continu(Uint32 *src_pixels, Uint32 *dst_pixels, int width, int height,
                  double alpha, complexe z0, Uint32 default_color, SDL_PixelFormat *format)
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

            if (u0 >= 0 && u1 < height && v0 >= 0 && v1 < width)
            {
                Uint32 p00 = src_pixels[u0 * width + v0];
                Uint32 p10 = src_pixels[u1 * width + v0];
                Uint32 p01 = src_pixels[u0 * width + v1];
                Uint32 p11 = src_pixels[u1 * width + v1];

                Uint8 r00, g00, b00, a00;
                Uint8 r10, g10, b10, a10;
                Uint8 r01, g01, b01, a01;
                Uint8 r11, g11, b11, a11;

                SDL_GetRGBA(p00, format, &r00, &g00, &b00, &a00);
                SDL_GetRGBA(p10, format, &r10, &g10, &b10, &a10);
                SDL_GetRGBA(p01, format, &r01, &g01, &b01, &a01);
                SDL_GetRGBA(p11, format, &r11, &g11, &b11, &a11);

                Uint8 r = (Uint8)((1 - du) * (1 - dv) * r00 + du * (1 - dv) * r10 + (1 - du) * dv * r01 + du * dv * r11);
                Uint8 g = (Uint8)((1 - du) * (1 - dv) * g00 + du * (1 - dv) * g10 + (1 - du) * dv * g01 + du * dv * g11);
                Uint8 b = (Uint8)((1 - du) * (1 - dv) * b00 + du * (1 - dv) * b10 + (1 - du) * dv * b01 + du * dv * b11);
                Uint8 a = (Uint8)((1 - du) * (1 - dv) * a00 + du * (1 - dv) * a10 + (1 - du) * dv * a01 + du * dv * a11);

                dst_pixels[i * width + j] = SDL_MapRGBA(format, r, g, b, a);
            }
            else
            {
                dst_pixels[i * width + j] = default_color;
            }
        }
    }
}

void translation_simple(Uint32 *src_pixels, Uint32 *dst_pixels, int width, int height,
                        double tx, double ty, Uint32 default_color, SDL_PixelFormat *format)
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


void rotation_partielle(Uint32 *src_pixels, Uint32 *dst_pixels, int width, int height,
                        double theta, complexe z0, SDL_Rect zone,
                        Uint32 default_color, SDL_PixelFormat *format)
{
    cartesien centre = z0.data.cart;

    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            // Si le pixel est dans la zone de rotation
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
                // Sinon on copie le pixel original
                dst_pixels[i * width + j] = src_pixels[i * width + j];
            }
        }
    }
}



