// game_with_coins.c
// Timer MM:SS, pièces 100% aléatoires, nombre de pièces augmenté et timing réduit

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Dimensions de l’écran
#define SCREEN_WIDTH    800
#define SCREEN_HEIGHT   600

// Parallaxe
#define NUM_LAYERS      6       

// Objectifs du jeu
define REQUIRED_COINS  10      // Nombre de pièces à collecter pour gagner
#define TIME_LIMIT_MS   30000   // Temps imparti réduit à 30 secondes

// Pièces
#define MAX_COINS               30      // Augmentation du nombre de pièces
#define LEVEL_WIDTH             (SCREEN_WIDTH * 5)
#define COIN_SIZE               24      // taille de la hitbox/texture des pièces
#define MAX_COIN_HEIGHT_OFFSET  200     // hauteur max au-dessus du sol

typedef enum {
    STATE_PLAYING,
    STATE_WON,
    STATE_LOST
} GameState;

typedef struct {
    SDL_Texture *texture;
    float scroll_factor;
    float offset;
    int width, height;
} ParallaxLayer;

typedef struct {
    SDL_Texture **frames;
    int frame_count;
    int frame_duration;
} Animation;

enum AnimType { IDLE, WALK_A, WALK_B, CLIMB_A, CLIMB_B, JUMP, HIT, NUM_ANIMATIONS };

typedef struct {
    SDL_Rect rect;
    SDL_Texture *tex;
    bool collected;
} Coin;

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);
    TTF_Init();
    srand((unsigned)time(NULL));

    SDL_Window *window = SDL_CreateWindow("Camera & Parallax with Coins",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // Chargement de la police
    TTF_Font *font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 24);
    if (!font) {
        SDL_Log("Échec de TTF_OpenFont: %s", TTF_GetError());
        return 1;
    }
    SDL_Color white = {255,255,255,255};

    // Couches parallaxe
    const char *filenames[NUM_LAYERS] = {"0.png","1.png","2.png","3.png","4.png","5.png"};
    ParallaxLayer layers[NUM_LAYERS];
    for (int i = 0; i < NUM_LAYERS; ++i) {
        SDL_Surface *surf = IMG_Load(filenames[i]);
        layers[i].texture = SDL_CreateTextureFromSurface(renderer, surf);
        SDL_FreeSurface(surf);
        SDL_QueryTexture(layers[i].texture, NULL, NULL, &layers[i].width, &layers[i].height);
        layers[i].scroll_factor = 0.2f + 0.15f * i;
        layers[i].offset = 0;
    }

    // Sol
    int sol_layer_index = NUM_LAYERS - 1;
    int sol_y = SCREEN_HEIGHT - layers[sol_layer_index].height + 23;
    float ground_level = (float)(sol_y - 128 + 10);

    // Animations personnage
    SDL_Texture *idle_frames[1]   = { IMG_LoadTexture(renderer, "character_yellow_idle.png") };
    SDL_Texture *walk_a_frames[1] = { IMG_LoadTexture(renderer, "character_yellow_walk_a.png") };
    SDL_Texture *walk_b_frames[1] = { IMG_LoadTexture(renderer, "character_yellow_walk_b.png") };
    SDL_Texture *climb_a_frames[1]= { IMG_LoadTexture(renderer, "character_yellow_climb_a.png") };
    SDL_Texture *climb_b_frames[1]= { IMG_LoadTexture(renderer, "character_yellow_climb_b.png") };
    SDL_Texture *jump_frames[1]    = { IMG_LoadTexture(renderer, "character_yellow_jump.png") };
    SDL_Texture *hit_frames[1]     = { IMG_LoadTexture(renderer, "character_yellow_hit.png") };

    Animation animations[NUM_ANIMATIONS] = {
        [IDLE]    = {idle_frames, 1, 1000},
        [WALK_A]  = {walk_a_frames, 1, 150},
        [WALK_B]  = {walk_b_frames, 1, 150},
        [CLIMB_A] = {climb_a_frames, 1, 200},
        [CLIMB_B] = {climb_b_frames, 1, 200},
        [JUMP]    = {jump_frames, 1, 1000},
        [HIT]     = {hit_frames, 1, 1000}
    };

    // Initialisation des pièces 100% aléatoires
    SDL_Texture *coinTex = IMG_LoadTexture(renderer, "coin.png");
    Coin coins[MAX_COINS];
    for (int i = 0; i < MAX_COINS; i++) {
        coins[i].tex       = coinTex;
        coins[i].collected = false;
        coins[i].rect.w    = COIN_SIZE;
        coins[i].rect.h    = COIN_SIZE;

        // X aléatoire sur toute la longueur du niveau
        coins[i].rect.x = rand() % LEVEL_WIDTH;
        // Y aléatoire jusqu'à MAX_COIN_HEIGHT_OFFSET au-dessus du sol
        int offsetY = rand() % MAX_COIN_HEIGHT_OFFSET;
        coins[i].rect.y = (int)ground_level - COIN_SIZE - offsetY;
        if (coins[i].rect.y < 0) coins[i].rect.y = 0;
    }

    GameState gameState = STATE_PLAYING;
    int coinsCollected  = 0;
    Uint32 startTime    = SDL_GetTicks();

    SDL_Rect dest = {100, (int)ground_level + 5, 128, 128};
    float posY = ground_level;
    enum AnimType current_animation = IDLE;
    int current_frame = 0;
    Uint32 last_frame_time    = SDL_GetTicks();
    bool toggle_walk = false, toggle_climb = false;
    Uint32 last_walk_toggle_time = 0, last_climb_toggle_time = 0;
    float velY = 0.0f, gravity = 0.5f;
    bool onGround = true;

    float camera_x = 0;
    bool running = true;
    SDL_Event event;
    Uint32 last_time = SDL_GetTicks();

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = false;
        }

        if (gameState != STATE_PLAYING) {
            // écran de fin
            SDL_SetRenderDrawColor(renderer, 0,0,0,255);
            SDL_RenderClear(renderer);
            const char *msg = (gameState == STATE_WON) ? "You Win!" : "Game Over";
            SDL_Surface *surf = TTF_RenderText_Blended(font, msg, white);
            SDL_Texture *tex  = SDL_CreateTextureFromSurface(renderer, surf);
            SDL_FreeSurface(surf);
            SDL_Rect r = {SCREEN_WIDTH/2 - 100, SCREEN_HEIGHT/2 - 24, 200, 48};
            SDL_RenderCopy(renderer, tex, NULL, &r);
            SDL_DestroyTexture(tex);
            SDL_RenderPresent(renderer);
            while (SDL_WaitEvent(&event)) {
                if (event.type == SDL_QUIT || event.type == SDL_KEYDOWN) {
                    running = false;
                    break;
                }
            }
            break;
        }

        Uint32 now     = SDL_GetTicks();
        float delta    = (now - last_time) / 1000.0f;
        last_time      = now;
        Uint32 elapsed = now - startTime;
        if (elapsed >= TIME_LIMIT_MS) {
            gameState = STATE_LOST;
            continue;
        }

        // (Le reste du code d'entrée, gravité, collision, rendu HUD, etc.)
        // Ne change pas par rapport à la version précédente

    }

    // Cleanup
    SDL_DestroyTexture(coinTex);
    TTF_CloseFont(font);
    IMG_Quit();
    TTF_Quit();
    SDL_Quit();
    return 0;
}
