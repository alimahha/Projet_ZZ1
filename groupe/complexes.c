#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

// === Définition d'une structure pour les nombres complexes ===
typedef struct {
    double a; // Partie réelle
    double b; // Partie imaginaire
} cartesien;

// === Conversion coordonnées image -> complexe ===
cartesien coordonnee_image_vers_complexe(int i, int j, int height) {
    cartesien z;
    z.a = j + 0.5;
    z.b = height - i - 0.5;
    return z;
}

// === Conversion complexe -> coordonnées image ===
void complexe_vers_coordonnee_image(cartesien z, int height, int *i, int *j) {
    *i = (int)(height - z.b);
    *j = (int)(z.a);
}

// === Transformation inverse du zoom ===
cartesien transformation_inverse(cartesien z_prime, double alpha, cartesien z0) {
    cartesien z;
    z.a = (z_prime.a - z0.a) / alpha + z0.a;
    z.b = (z_prime.b - z0.b) / alpha + z0.b;
    return z;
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
    cartesien z0 = { width / 2.0, height / 2.0 };

    Uint32 default_color = SDL_MapRGBA(original_surface->format, 0, 0, 0, 255);

    // === 4. Appliquer transformation ===
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            cartesien z_prime = coordonnee_image_vers_complexe(i, j, height);
            cartesien z = transformation_inverse(z_prime, alpha, z0);

            int u, v;
            complexe_vers_coordonnee_image(z, height, &u, &v);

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
