#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct { double a, b; } cartesien;
typedef struct { double r, theta; } polaire;

typedef union { cartesien cart; polaire pol; } complexeunion;

typedef struct {
    complexeunion x;
    int etat; // 0 = cartésien, 1 = polaire
} complexe;

cartesien pol_to_cart(polaire p) {
    cartesien res;
    res.a = p.r * cos(p.theta);
    res.b = p.r * sin(p.theta);
    return res;
}

polaire cart_to_pol(cartesien c) {
    polaire res;
    res.r = sqrt(c.a * c.a + c.b * c.b);
    res.theta = atan2(c.b, c.a);
    return res;
}

complexe *rotationorigine(complexe *nb, double theta) {
    if (nb->etat == 0) {
        nb->x.pol = cart_to_pol(nb->x.cart);
        nb->etat = 1;
    }
    nb->x.pol.theta += theta;
    nb->x.cart = pol_to_cart(nb->x.pol);
    nb->etat = 0;
    return nb;
}

Uint32 get_pixel(SDL_Surface *surface, int x, int y) {
    Uint8 *p = (Uint8 *)surface->pixels + y * surface->pitch + x * surface->format->BytesPerPixel;
    Uint32 pixel;
    memcpy(&pixel, p, surface->format->BytesPerPixel);
    return pixel;
}

void set_pixel(SDL_Surface *surface, int x, int y, Uint32 pixel) {
    Uint8 *p = (Uint8 *)surface->pixels + y * surface->pitch + x * surface->format->BytesPerPixel;
    memcpy(p, &pixel, surface->format->BytesPerPixel);
}

SDL_Surface *zoom(SDL_Surface *src, double facteur, int cx, int cy) {
    SDL_Surface *zoomed = SDL_CreateRGBSurface(0, src->w, src->h, 32,
                                               src->format->Rmask,
                                               src->format->Gmask,
                                               src->format->Bmask,
                                               src->format->Amask);
    for (int y = 0; y < zoomed->h; y++) {
        for (int x = 0; x < zoomed->w; x++) {
            complexe nb;
            nb.x.cart.a = x - cx;
            nb.x.cart.b = y - cy;
            nb.etat = 0;

            nb.x.cart.a /= facteur;
            nb.x.cart.b /= facteur;

            int src_x = (int)(nb.x.cart.a + cx);
            int src_y = (int)(nb.x.cart.b + cy);

            if (src_x >= 0 && src_x < src->w && src_y >= 0 && src_y < src->h) {
                Uint32 pixel = get_pixel(src, src_x, src_y);
                set_pixel(zoomed, x, y, pixel);
            }
        }
    }
    return zoomed;
}

SDL_Surface *rotate(SDL_Surface *src, double angle_rad, int cx, int cy) {
    SDL_Surface *rotated = SDL_CreateRGBSurface(0, src->w, src->h, 32,
                                                src->format->Rmask,
                                                src->format->Gmask,
                                                src->format->Bmask,
                                                src->format->Amask);

    for (int y = 0; y < rotated->h; y++) {
        for (int x = 0; x < rotated->w; x++) {
            complexe nb;
            nb.x.cart.a = x - cx;
            nb.x.cart.b = y - cy;
            nb.etat = 0;

            rotationorigine(&nb, -angle_rad); // rotation inverse
            int src_x = (int)(nb.x.cart.a + cx);
            int src_y = (int)(nb.x.cart.b + cy);

            if (src_x >= 0 && src_x < src->w && src_y >= 0 && src_y < src->h) {
                Uint32 pixel = get_pixel(src, src_x, src_y);
                set_pixel(rotated, x, y, pixel);
            }
        }
    }
    return rotated;
}

int main() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("Erreur SDL: %s\n", SDL_GetError());
        return 1;
    }

    if (!IMG_Init(IMG_INIT_PNG)) {
        printf("Erreur SDL_image\n");
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Zoom + Rotation", 100, 100, 800, 600, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    SDL_Surface *image = IMG_Load("image.png");
    if (!image) {
        printf("Erreur chargement image: %s\n", IMG_GetError());
        return 1;
    }

    SDL_Event e;
    int quit = 0;
    double facteur = 1.0;
    const double facteur_max = 1.5;
    const int cx = image->w / 2, cy = image->h / 2;
    double angle = 0.0;

    SDL_Surface *zoomed = NULL;

    while (!quit) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) quit = 1;
        }

        if (facteur < facteur_max) {
            facteur += 0.01;
            if (zoomed) SDL_FreeSurface(zoomed);
            zoomed = zoom(image, facteur, cx, cy);
        } else {
            // rotation continue
            angle += 0.02;
        }

        SDL_Surface *display = NULL;
        if (facteur < facteur_max) {
            display = zoomed;
        } else {
            display = rotate(zoomed, angle, cx, cy);
        }

        SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, display);
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);
        SDL_DestroyTexture(texture);
        if (facteur >= facteur_max) SDL_FreeSurface(display);

        SDL_Delay(16); // ~60 FPS
    }

    if (zoomed) SDL_FreeSurface(zoomed);
    SDL_FreeSurface(image);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return 0;
}
