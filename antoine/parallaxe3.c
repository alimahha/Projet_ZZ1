#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct bird {
    int x, y;
    int spritenumber;
} bird;

typedef struct coin {
    int x, y;
    int speed;
    SDL_Rect src;
} coin;

// Ajoute ici les fonctions `ajoutefond`, `afficheElementScroll`, et `font` (identiques à celles de ton code précédent)

void ajoutefond(
    int *scroll_x, int speed,
    int posxsrc, int posysrc,
    int widthsrc, int heightsrc,
    int heightdest,
    SDL_Texture *sprite, SDL_Renderer *renderer,
    Uint8 r, Uint8 g, Uint8 b)
{
    *scroll_x += speed;
    if (*scroll_x >= widthsrc)
        *scroll_x = 0;

    SDL_SetTextureColorMod(sprite, r, g, b);

    SDL_Rect src1 = {*scroll_x, posysrc, widthsrc - *scroll_x, heightsrc};
    SDL_Rect dest1 = {0, heightdest, widthsrc - *scroll_x, heightsrc};
    SDL_RenderCopy(renderer, sprite, &src1, &dest1);

    if (*scroll_x > 0) {
        SDL_Rect src2 = {posxsrc, posysrc, *scroll_x, heightsrc};
        SDL_Rect dest2 = {widthsrc - *scroll_x, heightdest, *scroll_x, heightsrc};
        SDL_RenderCopy(renderer, sprite, &src2, &dest2);
    }
}

void afficheElementScroll(
    int *scroll_x, int speed,
    int x_dans_fond, int y_ecran,
    SDL_Rect *src, SDL_Texture *texture,
    SDL_Renderer *renderer,
    int largeur_fond)
{
    *scroll_x += speed;
    if (*scroll_x >= largeur_fond)
        *scroll_x = 0;

    int x_ecran = x_dans_fond - *scroll_x;
    if (x_ecran < -src->w)
        x_ecran += largeur_fond;

    SDL_Rect dest = {x_ecran, y_ecran, src->w, src->h};
    SDL_RenderCopy(renderer, texture, src, &dest);

    if (x_ecran + src->w < largeur_fond) {
        SDL_Rect dest2 = {x_ecran + largeur_fond, y_ecran, src->w, src->h};
        SDL_RenderCopy(renderer, texture, src, &dest2);
    }
}

void font(SDL_Renderer *renderer, SDL_Texture *background, int *bg_1, int *bg_2, int *bg_3, int *maison, SDL_Rect *src_maison)
{
    SDL_SetRenderDrawColor(renderer, 135, 206, 235, 255);
    SDL_RenderClear(renderer);
    ajoutefond(bg_3, 1, 0, 208, 1000, 169, 340, background, renderer, 200, 200, 200);
    ajoutefond(bg_2, 2, 0, 380, 1000, 120, 440, background, renderer, 0, 200, 0);
    SDL_SetTextureColorMod(background, 255, 255, 255);

    afficheElementScroll(maison, 2, 500, 400, src_maison, background, renderer, 1000);
    ajoutefond(bg_1, 4, 1, 380, 1000, 120, 480, background, renderer, 0, 255, 0);
}

int check_collision(SDL_Rect a, SDL_Rect b) {
    return SDL_HasIntersection(&a, &b);
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);
    srand(time(NULL));

    SDL_Window *window = SDL_CreateWindow("Oiseau & Pièces", 100, 100, 800, 600, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    SDL_Texture *background = IMG_LoadTexture(renderer, "bgElements_spritesheet.png");
    SDL_Texture *imgbirds = IMG_LoadTexture(renderer, "birds.png");
    SDL_Texture *imgapple = IMG_LoadTexture(renderer, "apple.png");

    int *bg_1 = malloc(sizeof(int));
    int *bg_2 = malloc(sizeof(int));
    int *bg_3 = malloc(sizeof(int));
    int *maison = malloc(sizeof(int));
    *bg_1 = *bg_2 = *bg_3 = *maison = 0;

    SDL_Rect *src_maison = malloc(sizeof(SDL_Rect));
    *src_maison = (SDL_Rect){535, 885, 188, 122};

    bird *mybird = malloc(sizeof(bird));
    *mybird = (bird){100, 100, 0};

    coin *coins = malloc(sizeof(coin) * 5);
    for (int i = 0; i < 5; i++) {
        coins[i].x = rand() % 800;
        coins[i].y = rand() % 200 - 300; // Position initiale au-dessus de l'écran
        coins[i].speed = 3 + rand() % 3;
        coins[i].src = (SDL_Rect){0, 0, 360, 360}; // ajuster selon la taille réelle de votre sprite
    }

    SDL_Event event;
    SDL_bool program_on = SDL_TRUE;
    int descend = 0, depbirdx = -200, count = 0;

    while (program_on) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                program_on = SDL_FALSE;
            else if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_UP) descend = 1;
                else if (event.key.keysym.sym == SDLK_DOWN) descend = -1;
                else if (event.key.keysym.sym == SDLK_RIGHT) descend = 0;
            }
        }

        font(renderer, background, bg_1, bg_2, bg_3, maison, src_maison);

        if (descend == -1) {
            depbirdx++;
            if (mybird->y < 300) mybird->y += 5;
            else descend = 0;
        } else if (descend == 1) {
            depbirdx++;
            if (mybird->y > 0) mybird->y -= 5;
            else descend = 0;
        } else {
            depbirdx += 5;
        }

        count++;
        if (count >= 7) {
            mybird->spritenumber = (1 + mybird->spritenumber) % 6;
            count = 0;
        }
        if (depbirdx > 900) depbirdx = -200;

        SDL_Rect src1 = {
            (mybird->spritenumber % 3) * 1000,
            (mybird->spritenumber / 3) * 1000,
            1000, 1000
        };
        SDL_Rect dest1 = {depbirdx, mybird->y, 200, 210};
        SDL_RenderCopy(renderer, imgbirds, &src1, &dest1);

        // Dessin des pomme
        for (int i = 0; i < 5; i++) {
            coins[i].y += coins[i].speed;
            if (coins[i].y > 600) {
                coins[i].y = -rand() % 300;
                coins[i].x = rand() % 800;
            }

            SDL_Rect dest_coin = {coins[i].x, coins[i].y, 40, 40};
            SDL_RenderCopy(renderer, imgapple, &coins[i].src, &dest_coin);

            if (check_collision(dest1, dest_coin)) {
                coins[i].y = -rand() % 300;
                coins[i].x = rand() % 800;
                printf("Pomme attrapée !\n");
            }
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    free(bg_1); free(bg_2); free(bg_3); free(maison); free(src_maison); free(mybird); free(coins);
    SDL_DestroyTexture(background);
    SDL_DestroyTexture(imgbirds);
    SDL_DestroyTexture(imgapple);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return 0;
}
