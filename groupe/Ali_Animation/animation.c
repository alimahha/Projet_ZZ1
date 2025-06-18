#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "Effets_SpeciauxAli.h"

#include <stdio.h>
#include <stdlib.h>

int main()
{
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG);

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
    Uint32 *pixels_src = (Uint32 *)original_surface->pixels;

    SDL_Window *window = SDL_CreateWindow(
        "Base | Zoom Brut | Zoom Continu | Rotation | Zoom Progressif | Rotation Partielle | Zoom+Rotation | Zoom+Rotation+Translation | Translation | Rotation Locale Centrée",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        width * 10, height, 0);

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    SDL_Texture *texture_orig = SDL_CreateTextureFromSurface(renderer, original_surface);

    // Buffers pixels
    Uint32 *pixels_rotation = malloc(sizeof(Uint32) * width * height);
    Uint32 *pixels_zoom = malloc(sizeof(Uint32) * width * height);
    Uint32 *pixels_translation = malloc(sizeof(Uint32) * width * height);
    Uint32 *pixels_rotation_partielle = malloc(sizeof(Uint32) * width * height);
    Uint32 *pixels_zoom_rot = malloc(sizeof(Uint32) * width * height);
    Uint32 *pixels_zoom_rot_trans = malloc(sizeof(Uint32) * width * height);
    Uint32 *pixels_zoom_brut = malloc(sizeof(Uint32) * width * height);
    Uint32 *pixels_zoom_partiel = malloc(sizeof(Uint32) * width * height);
    Uint32 *pixels_rotation_locale = malloc(sizeof(Uint32) * width * height);

    // Textures
    SDL_Texture *texture_rotation = NULL;
    SDL_Texture *texture_zoom = NULL;
    SDL_Texture *texture_translation = NULL;
    SDL_Texture *texture_rotation_partielle = NULL;
    SDL_Texture *texture_zoom_rot = NULL;
    SDL_Texture *texture_zoom_rot_trans = NULL;
    SDL_Texture *texture_zoom_brut = NULL;
    SDL_Texture *texture_zoom_partiel = NULL;
    SDL_Texture *texture_rotation_locale = NULL;

    complexe z0;
    z0.est_polaire = 0;
    z0.data.cart.a = width / 2.0;
    z0.data.cart.b = height / 2.0;
    update_complexe(&z0);

    Uint32 default_color = SDL_MapRGBA(original_surface->format, 0, 0, 0, 255);

    double theta = 0.0;
    double theta_step = 0.01;
    double alpha = 1.0;
    double alpha_max = 4.0;
    double alpha_step = 0.01;
    double tx = 0.0, ty = 0.0;
    double t_step = 0.5;

    SDL_Rect zone_zoom_partiel = {width / 4, height / 4, width / 2, height / 2};
    SDL_Rect zone_rot = {width / 4, height / 4, width / 2, height / 2};

    int quit = 0;
    SDL_Event e;

    while (!quit)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                quit = 1;
        }

        theta += theta_step;
        if (alpha < alpha_max)
            alpha += alpha_step;
        tx += t_step;
        ty += 0.2;

        // Rayon centré autour du centre de l'image
        double rayon_rotation = fmin(width, height) / 3.0;

        // Transformations
        zoom_brut(pixels_src, pixels_zoom_brut, width, height, alpha, z0, default_color);
        zoom_continu(pixels_src, pixels_zoom, width, height, alpha, z0, default_color);
        rotation_seule(pixels_src, pixels_rotation, width, height, theta, z0, default_color);
        zoom_progressif(pixels_src, pixels_zoom_partiel, width, height, alpha, z0, zone_zoom_partiel, default_color);
        rotation_partielle(pixels_src, pixels_rotation_partielle, width, height, theta, z0, zone_rot, default_color);
        rotation_seule(pixels_zoom, pixels_zoom_rot, width, height, theta, z0, default_color);
        translation_simple(pixels_zoom_rot, pixels_zoom_rot_trans, width, height, tx, ty, default_color);
        translation_simple(pixels_src, pixels_translation, width, height, tx, ty, default_color);
        rotation_progressive_locale(pixels_src, pixels_rotation_locale, width, height, theta, z0, rayon_rotation, default_color);

        // Création surfaces
        SDL_Surface *surf_orig = SDL_ConvertSurfaceFormat(original_surface, SDL_PIXELFORMAT_RGBA32, 0);
        SDL_Surface *surf_zoom_brut = SDL_CreateRGBSurfaceWithFormatFrom(pixels_zoom_brut, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);
        SDL_Surface *surf_zoom = SDL_CreateRGBSurfaceWithFormatFrom(pixels_zoom, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);
        SDL_Surface *surf_rotation = SDL_CreateRGBSurfaceWithFormatFrom(pixels_rotation, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);
        SDL_Surface *surf_zoom_partiel = SDL_CreateRGBSurfaceWithFormatFrom(pixels_zoom_partiel, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);
        SDL_Surface *surf_rotation_part = SDL_CreateRGBSurfaceWithFormatFrom(pixels_rotation_partielle, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);
        SDL_Surface *surf_zoom_rot = SDL_CreateRGBSurfaceWithFormatFrom(pixels_zoom_rot, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);
        SDL_Surface *surf_zoom_rot_trans = SDL_CreateRGBSurfaceWithFormatFrom(pixels_zoom_rot_trans, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);
        SDL_Surface *surf_translation = SDL_CreateRGBSurfaceWithFormatFrom(pixels_translation, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);
        SDL_Surface *surf_rotation_local = SDL_CreateRGBSurfaceWithFormatFrom(pixels_rotation_locale, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);

        // Destruction anciennes textures
        if (texture_orig) SDL_DestroyTexture(texture_orig);
        if (texture_zoom_brut) SDL_DestroyTexture(texture_zoom_brut);
        if (texture_zoom) SDL_DestroyTexture(texture_zoom);
        if (texture_rotation) SDL_DestroyTexture(texture_rotation);
        if (texture_zoom_partiel) SDL_DestroyTexture(texture_zoom_partiel);
        if (texture_rotation_partielle) SDL_DestroyTexture(texture_rotation_partielle);
        if (texture_zoom_rot) SDL_DestroyTexture(texture_zoom_rot);
        if (texture_zoom_rot_trans) SDL_DestroyTexture(texture_zoom_rot_trans);
        if (texture_translation) SDL_DestroyTexture(texture_translation);
        if (texture_rotation_locale) SDL_DestroyTexture(texture_rotation_locale);

        // Création textures
        texture_orig = SDL_CreateTextureFromSurface(renderer, surf_orig);
        texture_zoom_brut = SDL_CreateTextureFromSurface(renderer, surf_zoom_brut);
        texture_zoom = SDL_CreateTextureFromSurface(renderer, surf_zoom);
        texture_rotation = SDL_CreateTextureFromSurface(renderer, surf_rotation);
        texture_zoom_partiel = SDL_CreateTextureFromSurface(renderer, surf_zoom_partiel);
        texture_rotation_partielle = SDL_CreateTextureFromSurface(renderer, surf_rotation_part);
        texture_zoom_rot = SDL_CreateTextureFromSurface(renderer, surf_zoom_rot);
        texture_zoom_rot_trans = SDL_CreateTextureFromSurface(renderer, surf_zoom_rot_trans);
        texture_translation = SDL_CreateTextureFromSurface(renderer, surf_translation);
        texture_rotation_locale = SDL_CreateTextureFromSurface(renderer, surf_rotation_local);

        // Libération surfaces
        SDL_FreeSurface(surf_orig);
        SDL_FreeSurface(surf_zoom_brut);
        SDL_FreeSurface(surf_zoom);
        SDL_FreeSurface(surf_rotation);
        SDL_FreeSurface(surf_zoom_partiel);
        SDL_FreeSurface(surf_rotation_part);
        SDL_FreeSurface(surf_zoom_rot);
        SDL_FreeSurface(surf_zoom_rot_trans);
        SDL_FreeSurface(surf_translation);
        SDL_FreeSurface(surf_rotation_local);

        // Affichage
        SDL_RenderClear(renderer);

        SDL_Rect r[10];
        for (int k = 0; k < 10; ++k)
            r[k] = (SDL_Rect){k * width, 0, width, height};

        SDL_RenderCopy(renderer, texture_orig, NULL, &r[0]);
        SDL_RenderCopy(renderer, texture_zoom_brut, NULL, &r[1]);
        SDL_RenderCopy(renderer, texture_zoom, NULL, &r[2]);
        SDL_RenderCopy(renderer, texture_rotation, NULL, &r[3]);
        SDL_RenderCopy(renderer, texture_zoom_partiel, NULL, &r[4]);
        SDL_RenderCopy(renderer, texture_rotation_partielle, NULL, &r[5]);
        SDL_RenderCopy(renderer, texture_zoom_rot, NULL, &r[6]);
        SDL_RenderCopy(renderer, texture_zoom_rot_trans, NULL, &r[7]);
        SDL_RenderCopy(renderer, texture_translation, NULL, &r[8]);
        SDL_RenderCopy(renderer, texture_rotation_locale, NULL, &r[9]);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    // Libération
    SDL_DestroyTexture(texture_orig);
    SDL_DestroyTexture(texture_zoom_brut);
    SDL_DestroyTexture(texture_zoom);
    SDL_DestroyTexture(texture_rotation);
    SDL_DestroyTexture(texture_zoom_partiel);
    SDL_DestroyTexture(texture_rotation_partielle);
    SDL_DestroyTexture(texture_zoom_rot);
    SDL_DestroyTexture(texture_zoom_rot_trans);
    SDL_DestroyTexture(texture_translation);
    SDL_DestroyTexture(texture_rotation_locale);

    SDL_FreeSurface(original_surface);

    free(pixels_rotation);
    free(pixels_zoom);
    free(pixels_translation);
    free(pixels_rotation_partielle);
    free(pixels_zoom_rot);
    free(pixels_zoom_rot_trans);
    free(pixels_zoom_brut);
    free(pixels_zoom_partiel);
    free(pixels_rotation_locale);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}
