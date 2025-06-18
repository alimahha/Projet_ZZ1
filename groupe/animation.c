#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "Effets_SpeciauxAli.h"

#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Initialisation de la SDL Video et SDL_image pour PNG/JPG
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG);

    // Chargement de l’image "capture.png"
    SDL_Surface *loaded_surface = IMG_Load("capture.png");
    if (!loaded_surface)
    {
        printf("Erreur IMG_Load: %s\n", IMG_GetError());
        return 1;
    }

    // Conversion de la surface en format RGBA32 (32 bits)
    SDL_Surface *original_surface = SDL_ConvertSurfaceFormat(loaded_surface, SDL_PIXELFORMAT_RGBA32, 0);
    SDL_FreeSurface(loaded_surface); // Libération de la surface originale chargée
    if (!original_surface)
    {
        printf("Erreur conversion surface : %s\n", SDL_GetError());
        return 1;
    }

    int width = original_surface->w;   // largeur de l’image
    int height = original_surface->h;  // hauteur de l’image
    Uint32 *pixels_src = (Uint32 *)original_surface->pixels; // accès direct aux pixels

    // Création d’une fenêtre SDL de largeur 7 fois la largeur de l’image pour afficher toutes les transformations côte à côte
    SDL_Window *window = SDL_CreateWindow("Originale | Rotation | Zoom | Translation | Rotation Partielle | Zoom+Rotation | Zoom+Rotation+Translation",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          width * 7, height, 0);
    // Création du renderer pour le rendu accéléré matériellement
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // Création de la texture SDL initiale à partir de la surface originale
    SDL_Texture *texture_orig = SDL_CreateTextureFromSurface(renderer, original_surface);

    // Allocation dynamique de buffers pixels pour stocker les différentes images transformées
    Uint32 *pixels_rotation = malloc(sizeof(Uint32) * width * height);
    Uint32 *pixels_zoom = malloc(sizeof(Uint32) * width * height);
    Uint32 *pixels_translation = malloc(sizeof(Uint32) * width * height);
    Uint32 *pixels_rotation_partielle = malloc(sizeof(Uint32) * width * height);
    Uint32 *pixels_zoom_rot = malloc(sizeof(Uint32) * width * height);
    Uint32 *pixels_zoom_rot_trans = malloc(sizeof(Uint32) * width * height);

    // Pointeurs texture pour afficher les images transformées
    SDL_Texture *texture_rotation = NULL;
    SDL_Texture *texture_zoom = NULL;
    SDL_Texture *texture_translation = NULL;
    SDL_Texture *texture_rotation_partielle = NULL;
    SDL_Texture *texture_zoom_rot = NULL;
    SDL_Texture *texture_zoom_rot_trans = NULL;

    // Définition du centre pour transformations complexes (centre de l’image)
    complexe z0;
    z0.est_polaire = 0;
    z0.data.cart.a = width / 2.0;
    z0.data.cart.b = height / 2.0;
    update_complexe(&z0);

    // Couleur par défaut pour les pixels hors limites (noir opaque)
    Uint32 default_color = SDL_MapRGBA(original_surface->format, 0, 0, 0, 255);

    // Variables d’animation : angles, zoom, translation et leurs incréments
    double theta = 0.0;
    double theta_step = 0.01;
    double alpha = 1.0;
    double alpha_max = 4.0;
    double alpha_step = 0.01;
    double tx = 0.0, ty = 0.0;
    double t_step = 0.5;

    // Zone rectangulaire pour rotation partielle (au centre de l’image)
    SDL_Rect zone_rot = {width / 4, height / 4, width / 2, height / 2};

    int quit = 0;
    SDL_Event e;

    // Boucle principale d’événements et rendu
    while (!quit)
    {
        // Gestion des événements SDL (fermeture fenêtre)
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                quit = 1;
        }

        // Mise à jour des paramètres de transformation
        theta += theta_step;          // angle rotation
        if (alpha < alpha_max)
            alpha += alpha_step;      // facteur de zoom croissant
        tx += t_step;                 // translation x croissante
        ty += 0.2;                   // translation y croissante

        // Application des transformations successives (zoom puis rotation puis translation)
        zoom_continu(pixels_src, pixels_zoom, width, height, alpha, z0, default_color);
        rotation_seule(pixels_zoom, pixels_zoom_rot, width, height, theta, z0, default_color);
        translation_simple(pixels_zoom_rot, pixels_zoom_rot_trans, width, height, tx, ty, default_color);

        // Transformations simples indépendantes sur image originale
        rotation_seule(pixels_src, pixels_rotation, width, height, theta, z0, default_color);
        translation_simple(pixels_src, pixels_translation, width, height, tx, ty, default_color);
        rotation_partielle(pixels_src, pixels_rotation_partielle, width, height, theta, z0, zone_rot, default_color);

        // Création des surfaces SDL à partir des buffers pixels modifiés
        SDL_Surface *surf_rot = SDL_CreateRGBSurfaceWithFormatFrom(pixels_rotation, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);
        SDL_Surface *surf_zoom = SDL_CreateRGBSurfaceWithFormatFrom(pixels_zoom, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);
        SDL_Surface *surf_trans = SDL_CreateRGBSurfaceWithFormatFrom(pixels_translation, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);
        SDL_Surface *surf_rot_part = SDL_CreateRGBSurfaceWithFormatFrom(pixels_rotation_partielle, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);
        SDL_Surface *surf_zoom_rot = SDL_CreateRGBSurfaceWithFormatFrom(pixels_zoom_rot, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);
        SDL_Surface *surf_zoom_rot_trans = SDL_CreateRGBSurfaceWithFormatFrom(pixels_zoom_rot_trans, width, height, 32, width * 4, SDL_PIXELFORMAT_RGBA32);

        // Destruction des anciennes textures pour éviter fuites mémoire
        if (texture_rotation) SDL_DestroyTexture(texture_rotation);
        if (texture_zoom) SDL_DestroyTexture(texture_zoom);
        if (texture_translation) SDL_DestroyTexture(texture_translation);
        if (texture_rotation_partielle) SDL_DestroyTexture(texture_rotation_partielle);
        if (texture_zoom_rot) SDL_DestroyTexture(texture_zoom_rot);
        if (texture_zoom_rot_trans) SDL_DestroyTexture(texture_zoom_rot_trans);

        // Création des textures SDL à partir des surfaces pour affichage
        texture_rotation = SDL_CreateTextureFromSurface(renderer, surf_rot);
        texture_zoom = SDL_CreateTextureFromSurface(renderer, surf_zoom);
        texture_translation = SDL_CreateTextureFromSurface(renderer, surf_trans);
        texture_rotation_partielle = SDL_CreateTextureFromSurface(renderer, surf_rot_part);
        texture_zoom_rot = SDL_CreateTextureFromSurface(renderer, surf_zoom_rot);
        texture_zoom_rot_trans = SDL_CreateTextureFromSurface(renderer, surf_zoom_rot_trans);

        // Libération des surfaces temporaires
        SDL_FreeSurface(surf_rot);
        SDL_FreeSurface(surf_zoom);
        SDL_FreeSurface(surf_trans);
        SDL_FreeSurface(surf_rot_part);
        SDL_FreeSurface(surf_zoom_rot);
        SDL_FreeSurface(surf_zoom_rot_trans);

        // Effacement du renderer pour préparer l’affichage
        SDL_RenderClear(renderer);

        // Définition des rectangles où dessiner chaque texture (7 images côte à côte)
        SDL_Rect r0 = {0 * width, 0, width, height};
        SDL_Rect r1 = {1 * width, 0, width, height};
        SDL_Rect r2 = {2 * width, 0, width, height};
        SDL_Rect r3 = {3 * width, 0, width, height};
        SDL_Rect r4 = {4 * width, 0, width, height};
        SDL_Rect r5 = {5 * width, 0, width, height};
        SDL_Rect r6 = {6 * width, 0, width, height};

        // Affichage des textures dans les rectangles définis
        SDL_RenderCopy(renderer, texture_orig, NULL, &r0);
        SDL_RenderCopy(renderer, texture_rotation, NULL, &r1);
        SDL_RenderCopy(renderer, texture_zoom, NULL, &r2);
        SDL_RenderCopy(renderer, texture_translation, NULL, &r3);
        SDL_RenderCopy(renderer, texture_rotation_partielle, NULL, &r4);
        SDL_RenderCopy(renderer, texture_zoom_rot, NULL, &r5);
        SDL_RenderCopy(renderer, texture_zoom_rot_trans, NULL, &r6);

        // Présentation à l’écran (swap buffers)
        SDL_RenderPresent(renderer);

        // Pause (~16ms) pour ~60 FPS
        SDL_Delay(16);
    }

    // Libération des ressources allouées avant fermeture du programme
    SDL_DestroyTexture(texture_orig);
    SDL_DestroyTexture(texture_rotation);
    SDL_DestroyTexture(texture_zoom);
    SDL_DestroyTexture(texture_translation);
    SDL_DestroyTexture(texture_rotation_partielle);
    SDL_DestroyTexture(texture_zoom_rot);
    SDL_DestroyTexture(texture_zoom_rot_trans);
    SDL_FreeSurface(original_surface);

    free(pixels_rotation);
    free(pixels_zoom);
    free(pixels_translation);
    free(pixels_rotation_partielle);
    free(pixels_zoom_rot);
    free(pixels_zoom_rot_trans);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}
