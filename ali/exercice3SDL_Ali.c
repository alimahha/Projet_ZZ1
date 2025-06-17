#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>
#include <math.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define NUM_LAYERS 6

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

enum AnimType {
    IDLE, WALK_A, WALK_B, CLIMB_A, CLIMB_B, JUMP, HIT, NUM_ANIMATIONS
};

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);

    SDL_Window *window = SDL_CreateWindow("Camera & Parallax", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    const char *filenames[NUM_LAYERS] = {"0.png", "1.png", "2.png", "3.png", "4.png", "5.png"};
    ParallaxLayer layers[NUM_LAYERS];

    for (int i = 0; i < NUM_LAYERS; ++i) {
        SDL_Surface *surface = IMG_Load(filenames[i]);
        layers[i].texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
        SDL_QueryTexture(layers[i].texture, NULL, NULL, &layers[i].width, &layers[i].height);
        layers[i].scroll_factor = 0.2f + 0.15f * i;
        layers[i].offset = 0;
    }

    // Load character animations (1 frame each for simplicity)
    SDL_Texture *idle_frames[1] = { IMG_LoadTexture(renderer, "character_yellow_idle.png") };
    SDL_Texture *walk_a_frames[1] = { IMG_LoadTexture(renderer, "character_yellow_walk_a.png") };
    SDL_Texture *walk_b_frames[1] = { IMG_LoadTexture(renderer, "character_yellow_walk_b.png") };
    SDL_Texture *climb_a_frames[1] = { IMG_LoadTexture(renderer, "character_yellow_climb_a.png") };
    SDL_Texture *climb_b_frames[1] = { IMG_LoadTexture(renderer, "character_yellow_climb_b.png") };
    SDL_Texture *jump_frames[1] = { IMG_LoadTexture(renderer, "character_yellow_jump.png") };
    SDL_Texture *hit_frames[1] = { IMG_LoadTexture(renderer, "character_yellow_hit.png") };

    Animation animations[NUM_ANIMATIONS] = {
        [IDLE] = {idle_frames, 1, 1000},
        [WALK_A] = {walk_a_frames, 1, 150},
        [WALK_B] = {walk_b_frames, 1, 150},
        [CLIMB_A] = {climb_a_frames, 1, 200},
        [CLIMB_B] = {climb_b_frames, 1, 200},
        [JUMP] = {jump_frames, 1, 1000},
        [HIT] = {hit_frames, 1, 1000}
    };

    int sol_layer_index = NUM_LAYERS - 1;
    int sol_y = SCREEN_HEIGHT - layers[sol_layer_index].height + 18;
    float ground_level = (float)(sol_y - 128 + 5);

    SDL_Rect dest = {100, (int)ground_level, 128, 128};
    float posY = ground_level;

    enum AnimType current_animation = IDLE;
    int current_frame = 0;
    Uint32 last_frame_time = SDL_GetTicks();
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
            if (event.type == SDL_QUIT) running = false;
        }

        const Uint8 *keys = SDL_GetKeyboardState(NULL);
        Uint32 now = SDL_GetTicks();
        Uint32 current_time = SDL_GetTicks();
        float delta_time = (current_time - last_time) / 1000.0f;
        last_time = current_time;

        if (keys[SDL_SCANCODE_SPACE] && onGround) {
            velY = -15.0f; onGround = false; current_animation = JUMP;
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
            } else dest.y = (int)ground_level;
        } else {
            if (onGround) current_animation = IDLE;
            toggle_walk = false; toggle_climb = false;
        }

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

        camera_x = dest.x - SCREEN_WIDTH / 2 + dest.w / 2;

        SDL_RenderClear(renderer);

        for (int i = 0; i < NUM_LAYERS - 1; ++i) {
            layers[i].offset = fmodf(camera_x * layers[i].scroll_factor, (float)SCREEN_WIDTH);
            if (layers[i].offset < 0) layers[i].offset += SCREEN_WIDTH;

            for (int x = -(int)layers[i].offset; x < SCREEN_WIDTH; x += SCREEN_WIDTH) {
                SDL_Rect dest_rect = {x, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
                SDL_RenderCopy(renderer, layers[i].texture, NULL, &dest_rect);
            }
        }

        int i = sol_layer_index;
        layers[i].offset = fmodf(camera_x * layers[i].scroll_factor, (float)layers[i].width);
        if (layers[i].offset < 0) layers[i].offset += layers[i].width;

        for (int x = -layers[i].width + (int)layers[i].offset; x < SCREEN_WIDTH; x += layers[i].width) {
            SDL_Rect dest = {x, sol_y, layers[i].width, layers[i].height};
            SDL_RenderCopy(renderer, layers[i].texture, NULL, &dest);
        }

        Animation anim = animations[current_animation];
        if (anim.frame_count > 1 && now - last_frame_time >= (Uint32)anim.frame_duration) {
            current_frame = (current_frame + 1) % anim.frame_count;
            last_frame_time = now;
        } else {
            current_frame = 0;
        }

        SDL_Rect screen_dest = {SCREEN_WIDTH/2 - dest.w/2, dest.y, dest.w, dest.h};
        SDL_RenderCopy(renderer, anim.frames[current_frame], NULL, &screen_dest);
        SDL_RenderPresent(renderer);

        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return 0;
}