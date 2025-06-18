#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

// === Définition d'une structure pour les nombres complexes ===
typedef struct
{
    double a; // Partie réelle
    double b; // Partie imaginaire
} cartesien;

// === Conversion coordonnées image -> complexe ===
cartesien coordonnee_image_vers_complexe(int i, int j, int height)
{
    cartesien z;
    z.a = j + 0.5;
    z.b = height - i - 0.5;
    return z;
}

// === Conversion complexe -> coordonnées image ===
void complexe_vers_coordonnee_image(cartesien z, int height, int *i, int *j)
{
    *i = (int)(height - z.b);
    *j = (int)(z.a);
}

// === Transformation inverse du zoom ===
cartesien transformation_inverse(cartesien z_prime, double alpha, cartesien z0)
{
    cartesien z;
    z.a = (z_prime.a - z0.a) / alpha + z0.a;
    z.b = (z_prime.b - z0.b) / alpha + z0.b;
    return z;
}

void zoom_continu(Uint32 *src_pixels, Uint32 *dst_pixels, int width, int height,
                  double alpha, cartesien z0, Uint32 default_color, SDL_PixelFormat *format)
{

    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            // Position du pixel destination dans le plan complexe
            cartesien z_prime = coordonnee_image_vers_complexe(i, j, height);

            // Transformation inverse pour retrouver l'origine
            cartesien z = transformation_inverse(z_prime, alpha, z0);

            // Coordonnées flottantes (dans l'image source)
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

                Uint8 r = (Uint8)((1 - du) * (1 - dv) * r00 +
                                  du * (1 - dv) * r10 +
                                  (1 - du) * dv * r01 +
                                  du * dv * r11);

                Uint8 g = (Uint8)((1 - du) * (1 - dv) * g00 +
                                  du * (1 - dv) * g10 +
                                  (1 - du) * dv * g01 +
                                  du * dv * g11);

                Uint8 b = (Uint8)((1 - du) * (1 - dv) * b00 +
                                  du * (1 - dv) * b10 +
                                  (1 - du) * dv * b01 +
                                  du * dv * b11);

                Uint8 a = (Uint8)((1 - du) * (1 - dv) * a00 +
                                  du * (1 - dv) * a10 +
                                  (1 - du) * dv * a01 +
                                  du * dv * a11);

                dst_pixels[i * width + j] = SDL_MapRGBA(format, r, g, b, a);
            }
            else
            {
                dst_pixels[i * width + j] = default_color;
            }
        }
    }
}

void zoom_brut(Uint32 *src_pixels, Uint32 *dst_pixels, int width, int height,
               double alpha, cartesien z0, Uint32 default_color)
{
    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            cartesien z_prime = coordonnee_image_vers_complexe(i, j, height);
            cartesien z = transformation_inverse(z_prime, alpha, z0);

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

int main()
{
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG);

    // === 1. Charger l'image ===
    SDL_Surface *loaded_surface = IMG_Load("capture.png");
    if (!loaded_surface)
    {
        printf("Erreur IMG_Load: %s\n", IMG_GetError());
        return 1;
    }

    SDL_Surface *original_surface = SDL_ConvertSurfaceFormat(loaded_surface, SDL_PIXELFORMAT_RGBA32, 0);
    SDL_FreeSurface(loaded_surface);
    if (!original_surface)
    {
        printf("Erreur conversion surface : %s\n", SDL_GetError());
        return 1;
    }

    int width = original_surface->w;
    int height = original_surface->h;

    // === 2. Créer fenêtre et renderer ===
    SDL_Window *window = SDL_CreateWindow("Zoom : Original / Brut / Continu",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          width * 3, height, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // === 3. Textures et buffers ===
    SDL_Texture *texture_orig = SDL_CreateTextureFromSurface(renderer, original_surface);

    Uint32 *pixels_src = (Uint32 *)original_surface->pixels;
    Uint32 *pixels_brut = malloc(sizeof(Uint32) * width * height);
    Uint32 *pixels_continu = malloc(sizeof(Uint32) * width * height);

    double alpha = 4.0;
    cartesien z0 = {width / 2.0, height / 2.0};
    Uint32 default_color = SDL_MapRGBA(original_surface->format, 0, 0, 0, 255);

    // === 4. Appliquer les transformations ===
    zoom_brut(pixels_src, pixels_brut, width, height, alpha, z0, default_color);
    zoom_continu(pixels_src, pixels_continu, width, height, alpha, z0, default_color, original_surface->format);

    SDL_Surface *surface_brut = SDL_CreateRGBSurfaceWithFormatFrom(
        pixels_brut, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);
    SDL_Surface *surface_continu = SDL_CreateRGBSurfaceWithFormatFrom(
        pixels_continu, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);

    SDL_Texture *texture_brut = SDL_CreateTextureFromSurface(renderer, surface_brut);
    SDL_Texture *texture_continu = SDL_CreateTextureFromSurface(renderer, surface_continu);

    // === 5. Affichage ===
    int quit = 0;
    SDL_Event e;
    while (!quit)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                quit = 1;
        }

        SDL_RenderClear(renderer);

        SDL_Rect rect_orig = {0, 0, width, height};
        SDL_Rect rect_brut = {width, 0, width, height};
        SDL_Rect rect_continu = {2 * width, 0, width, height};

        SDL_RenderCopy(renderer, texture_orig, NULL, &rect_orig);
        SDL_RenderCopy(renderer, texture_brut, NULL, &rect_brut);
        SDL_RenderCopy(renderer, texture_continu, NULL, &rect_continu);

        SDL_RenderPresent(renderer);
    }

    // === 6. Nettoyage ===
    SDL_DestroyTexture(texture_orig);
    SDL_DestroyTexture(texture_brut);
    SDL_DestroyTexture(texture_continu);
    SDL_FreeSurface(original_surface);
    SDL_FreeSurface(surface_brut);
    SDL_FreeSurface(surface_continu);
    free(pixels_brut);
    free(pixels_continu);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}
