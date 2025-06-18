#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>


void coordonnee_image_vers_complexe(int i, int j, int height, double *a, double *b) {
    *a = j + 0.5;
    *b = height - i - 0.5;
}

void complexe_vers_coordonnee_image(double a, double b, int height, int *i, int *j) {
    *i = (int)(height - b);
    *j = (int)(a);
}

void transformation_inverse(double ap, double bp, double alpha, double az0, double bz0, double *a, double *b) {
    *a = (ap - az0) / alpha + az0;
    *b = (bp - bz0) / alpha + bz0;
}


void applique_transformation(Uint32 *originale, Uint32 *destination, int width, int height, double alpha, double az0, double bz0, Uint32 couleur_par_defaut, SDL_PixelFormat *format) {
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            double ap, bp, a, b;
            coordonnee_image_vers_complexe(i, j, height, &ap, &bp);
            transformation_inverse(ap, bp, alpha, az0, bz0, &a, &b);

            int u, v;
            complexe_vers_coordonnee_image(a, b, height, &u, &v);

            if (u >= 0 && u < height && v >= 0 && v < width) {
                destination[i * width + j] = originale[u * width + v];
            } else {
                destination[i * width + j] = couleur_par_defaut;
            }
        }
    }
}


int main() {
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG);

    // === 1. Charger l'image ===
    SDL_Surface *loaded_surface = IMG_Load("capture.png");
    if (!loaded_surface) {
        printf("Erreur IMG_Load: %s\n", IMG_GetError());
        return 1;
    }

    SDL_Surface *original_surface = SDL_ConvertSurfaceFormat(loaded_surface, SDL_PIXELFORMAT_RGBA32, 0);
    SDL_FreeSurface(loaded_surface);
    if (!original_surface) {
        printf("Erreur conversion surface : %s\n", SDL_GetError());
        return 1;
    }

    int width = original_surface->w;
    int height = original_surface->h;

    // === 2. Créer fenêtre et renderer ===
    SDL_Window *window = SDL_CreateWindow("Zoom",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        width * 2, height, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // === 3. Texture originale ===
    SDL_Texture *texture_orig = SDL_CreateTextureFromSurface(renderer, original_surface);

    Uint32 *pixels_src = (Uint32*)original_surface->pixels;
    Uint32 *pixels_dst = malloc(sizeof(Uint32) * width * height);

    double alpha = 4.0;
    double az0 = width / 2.0;
    double bz0 = height / 2.0;

    // === 4. Appliquer transformation ===
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            double ap, bp, a, b;
            coordonnee_image_vers_complexe(i, j, height, &ap, &bp);
            transformation_inverse(ap, bp, alpha, az0, bz0, &a, &b);

            int u, v;
            complexe_vers_coordonnee_image(a, b, height, &u, &v);

            Uint32 default_color = SDL_MapRGBA(original_surface->format, 0, 0, 0, 255);
            if (u >= 0 && u < height && v >= 0 && v < width) {
                pixels_dst[i * width + j] = pixels_src[u * width + v];
            } else {
                pixels_dst[i * width + j] = default_color;
            }
        }
    }

    SDL_Surface *dest_surface = SDL_CreateRGBSurfaceWithFormatFrom(
        pixels_dst, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);

    SDL_Texture *texture_zoom = SDL_CreateTextureFromSurface(renderer, dest_surface);

    SDL_FreeSurface(original_surface);
    SDL_FreeSurface(dest_surface);
    free(pixels_dst);

    // === 5. Affichage ===
    int quit = 0;
    SDL_Event e;
    while (!quit) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) quit = 1;
        }

        SDL_RenderClear(renderer);

        SDL_Rect rect_orig = {0, 0, width, height};
        SDL_Rect rect_zoom = {width, 0, width, height};

        SDL_RenderCopy(renderer, texture_orig, NULL, &rect_orig);
        SDL_RenderCopy(renderer, texture_zoom, NULL, &rect_zoom);

        SDL_RenderPresent(renderer);
    }

    // === 6. Nettoyage ===
    SDL_DestroyTexture(texture_orig);
    SDL_DestroyTexture(texture_zoom);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}

