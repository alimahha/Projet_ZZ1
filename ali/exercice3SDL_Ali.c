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
#define REQUIRED_COINS  15     
#define TIME_LIMIT_MS   30000

// Pièces
#define MAX_COINS               20      
#define LEVEL_WIDTH             (SCREEN_WIDTH * 5)
#define COIN_SPREAD             (LEVEL_WIDTH / MAX_COINS)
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

    // Animations personnage (inchangé)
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

    // Initialisation des pièces avec hauteur aléatoire
    SDL_Texture *coinTex = IMG_LoadTexture(renderer, "coin.png");
    Coin coins[MAX_COINS];
    for (int i = 0; i < MAX_COINS; i++) {
        coins[i].tex       = coinTex;
        coins[i].collected = false;
        coins[i].rect.w    = COIN_SIZE;
        coins[i].rect.h    = COIN_SIZE;

        // position X échelonnée + jitter
        int baseX  = i * COIN_SPREAD + COIN_SPREAD/2;
        int jitterX = (rand() % (COIN_SPREAD/3)) - (COIN_SPREAD/6);
        coins[i].rect.x = baseX + jitterX;

        // position Y variable : jusqu'à MAX_COIN_HEIGHT_OFFSET au-dessus du sol
        int offsetY = rand() % MAX_COIN_HEIGHT_OFFSET;
        coins[i].rect.y = (int)ground_level - COIN_SIZE - offsetY;
        if (coins[i].rect.y < 0) coins[i].rect.y = 0;
    }

    GameState gameState    = STATE_PLAYING;
    int coinsCollected     = 0;
    Uint32 startTime       = SDL_GetTicks();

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

        // delta time & timer
        Uint32 now     = SDL_GetTicks();
        float delta    = (now - last_time) / 1000.0f;
        last_time      = now;
        Uint32 elapsed = now - startTime;
        if (elapsed >= TIME_LIMIT_MS) {
            gameState = STATE_LOST;
            continue;
        }

        // gestion des entrées et animations (inchangé)
        const Uint8 *keys = SDL_GetKeyboardState(NULL);
        if (keys[SDL_SCANCODE_SPACE] && onGround) {
            velY = -15.0f; onGround = false;
            current_animation = JUMP;
        } else if (keys[SDL_SCANCODE_A]) {
            current_animation = HIT;
        } else if (keys[SDL_SCANCODE_RIGHT]) {
            dest.x += 3;
            if (now - last_walk_toggle_time > 150) {
                toggle_walk = !toggle_walk;
                last_walk_toggle_time = now;
            }
            current_animation = toggle_walk ? WALK_A : WALK_B;
        } else if (keys[SDL_SCANCODE_LEFT]) {
            dest.x -= 3;
            if (now - last_walk_toggle_time > 150) {
                toggle_walk = !toggle_walk;
                last_walk_toggle_time = now;
            }
            current_animation = toggle_walk ? WALK_A : WALK_B;
        } else if (keys[SDL_SCANCODE_UP]) {
            dest.y -= 3;
            if (now - last_climb_toggle_time > 200) {
                toggle_climb = !toggle_climb;
                last_climb_toggle_time = now;
            }
            current_animation = toggle_climb ? CLIMB_A : CLIMB_B;
        } else if (keys[SDL_SCANCODE_DOWN]) {
            if (dest.y + 3 <= (int)ground_level) {
                dest.y += 3;
                if (now - last_climb_toggle_time > 200) {
                    toggle_climb = !toggle_climb;
                    last_climb_toggle_time = now;
                }
                current_animation = toggle_climb ? CLIMB_A : CLIMB_B;
            } else {
                dest.y = (int)ground_level;
            }
        } else {
            if (onGround) current_animation = IDLE;
            toggle_walk = toggle_climb = false;
        }

        // gravité
        if (!onGround) {
            velY += gravity;
            posY += velY;
            if (posY >= ground_level) {
                posY = ground_level; velY = 0; onGround = true;
            }
            dest.y = (int)posY;
        } else {
            posY = (float)dest.y;
        }

        // collision & collecte (hitbox réduite)
        SDL_Rect playerBox = {
            dest.x + dest.w/4,
            dest.y + dest.h/4,
            dest.w/2,
            dest.h/2
        };
        for (int i = 0; i < MAX_COINS; i++) {
            if (!coins[i].collected && SDL_HasIntersection(&coins[i].rect, &playerBox)) {
                coins[i].collected = true;
                coinsCollected++;
                if (coinsCollected >= REQUIRED_COINS) {
                    gameState = STATE_WON;
                    break;
                }
            }
        }

        // caméra
        camera_x = dest.x - SCREEN_WIDTH/2 + dest.w/2;

        // rendu
        SDL_RenderClear(renderer);
        // parallaxe
        for (int i = 0; i < NUM_LAYERS-1; ++i) {
            layers[i].offset = fmodf(camera_x * layers[i].scroll_factor, SCREEN_WIDTH);
            if (layers[i].offset < 0) layers[i].offset += SCREEN_WIDTH;
            for (int x = -(int)layers[i].offset; x < SCREEN_WIDTH; x += SCREEN_WIDTH) {
                SDL_Rect dr = {x, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
                SDL_RenderCopy(renderer, layers[i].texture, NULL, &dr);
            }
        }
        // sol
        {
            int i = sol_layer_index;
            layers[i].offset = fmodf(-camera_x * layers[i].scroll_factor, layers[i].width);
            if (layers[i].offset < 0) layers[i].offset += layers[i].width;
            for (int x = -layers[i].width + (int)layers[i].offset;
                 x < SCREEN_WIDTH; x += layers[i].width) {
                SDL_Rect dr = {x, sol_y, layers[i].width, layers[i].height};
                SDL_RenderCopy(renderer, layers[i].texture, NULL, &dr);
            }
        }
        // pièces
        for (int j = 0; j < MAX_COINS; j++) {
            if (!coins[j].collected) {
                SDL_Rect screenPos = coins[j].rect;
                screenPos.x -= (int)camera_x;
                SDL_RenderCopy(renderer, coins[j].tex, NULL, &screenPos);
            }
        }
        // personnage
        Animation anim = animations[current_animation];
        if (anim.frame_count > 1 && now - last_frame_time >= (Uint32)anim.frame_duration) {
            current_frame = (current_frame + 1) % anim.frame_count;
            last_frame_time = now;
        } else {
            current_frame = 0;
        }
        SDL_Rect screen_dest = {SCREEN_WIDTH/2 - dest.w/2, dest.y, dest.w, dest.h};
        SDL_RenderCopy(renderer, anim.frames[current_frame], NULL, &screen_dest);

        // HUD : timer MM:SS
        {
            int remainingMs = (int)(TIME_LIMIT_MS - elapsed);
            if (remainingMs < 0) remainingMs = 0;
            int remMin = remainingMs / 60000;
            int remSec = (remainingMs % 60000) / 1000;
            char buf[64];
            sprintf(buf, "Time: %02d:%02d", remMin, remSec);
            SDL_Surface *tf = TTF_RenderText_Blended(font, buf, white);
            SDL_Texture *tt = SDL_CreateTextureFromSurface(renderer, tf);
            SDL_FreeSurface(tf);
            SDL_Rect tr = {10, 10, 0, 0};
            SDL_QueryTexture(tt,NULL,NULL,&tr.w,&tr.h);
            SDL_RenderCopy(renderer, tt, NULL, &tr);
            SDL_DestroyTexture(tt);
        }

        // HUD : compteur de pièces
        {
            char buf[64];
            sprintf(buf, "Coins: %d/%d", coinsCollected, REQUIRED_COINS);
            SDL_Surface *tf = TTF_RenderText_Blended(font, buf, white);
            SDL_Texture *tt = SDL_CreateTextureFromSurface(renderer, tf);
            SDL_FreeSurface(tf);
            SDL_Rect tr = {10, 10 + 24 + 5, 0,0};
            SDL_QueryTexture(tt,NULL,NULL,&tr.w,&tr.h);
            SDL_RenderCopy(renderer, tt, NULL, &tr);
            SDL_DestroyTexture(tt);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    // cleanup
    SDL_DestroyTexture(coinTex);
    TTF_CloseFont(font);
    IMG_Quit();
    TTF_Quit();
    SDL_Quit();
    return 0;
}
