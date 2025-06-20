#include "complexes.h"
#include <math.h>
#include <stdio.h>

int main() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("Erreur SDL: %s\n", SDL_GetError());
        return 1;
    }

    if (!IMG_Init(IMG_INIT_PNG)) {
        printf("Erreur SDL_image\n");
        SDL_Quit();
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("IMAGE|ROTATION|ZOOM|TRANSLATION|ROTATION PARTIEL|ROTATION PARTIEL + ROTATION|ZOOM PARTIEL", 
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
        1600, 300, SDL_WINDOW_SHOWN);
    if (!window) {
        printf("Erreur création fenêtre: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        printf("Erreur création renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        return 1;
    }

    SDL_Surface* image = IMG_Load("image.png");
    if (!image) {
        printf("Erreur chargement image: %s\n", IMG_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        return 1;
    }

    int cx = image->w / 2;
    int cy = image->h / 2;
    double angle = 0;
    double angle2 = 0;
    double zoom_phase = 0;
    int dx = 0;
    int dx_dir = 1;

    SDL_Event e;
    int quit = 0;

        while (!quit) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) quit = 1;
        }

        // Animation params
        angle += 1.0;
        angle2 += 1.5;
        if (angle >= 360.0) angle -= 360.0;
        if (angle2 >= 360.0) angle2 -= 360.0;

        zoom_phase += 0.05;
        double facteur = 1.0 + 0.5 * sin(zoom_phase);
        double f2=1+10*sin(zoom_phase);
        if (f2<-4){
            f2=-3;
        }
        dx += dx_dir;
        if (dx > 30 || dx < -30) dx_dir *= -1;

        // Transformations
        SDL_Surface* rotated      = rotate(image, angle, cx, cy);
        SDL_Surface* zoomed       = zoom(image, facteur, cx, cy);
        SDL_Surface* translated   = translation(image, dx * 5, dx * 5);
        SDL_Surface* partial_rot  = rotationpartiel(image, angle2, cx, cy, 200);
        SDL_Surface* zoom_partial = zoompartiel(image, f2, cx, cy, 200);

        SDL_Surface * trpartiel=translationpartiel(image,dx*5,dx*5);
        SDL_Surface* temp         = rotationpartiel(image, -angle, cx, cy,200);
        SDL_Surface* combo        = rotate(temp, angle, cx, cy);
        SDL_FreeSurface(temp);

        // Affichage
        SDL_RenderClear(renderer);

        SDL_Texture* textures[8];
        SDL_Surface* surfaces[8] = {image, rotated, zoomed, translated, partial_rot, combo, zoom_partial,trpartiel};
        for (int i = 0; i < 8; i++) {
            textures[i] = SDL_CreateTextureFromSurface(renderer, surfaces[i]);
            SDL_Rect dest = {i * (1600/8), 0,1600/8, 1600/8};
            SDL_RenderCopy(renderer, textures[i], NULL, &dest);
            SDL_DestroyTexture(textures[i]);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(5); // ~60 FPS

        // Free sauf image originale
        SDL_FreeSurface(rotated);
        SDL_FreeSurface(zoomed);
        SDL_FreeSurface(translated);
        SDL_FreeSurface(partial_rot);
        SDL_FreeSurface(combo);
        SDL_FreeSurface(zoom_partial);
    }


    // Nettoyage
    SDL_FreeSurface(image);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return 0;
}
