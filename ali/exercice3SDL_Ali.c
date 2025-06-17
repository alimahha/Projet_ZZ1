#include <SDL2/SDL_image.h>
#include <stdbool.h>

#define SCREEN_WIDTH 1920
#define SCREEN_HEIGHT 1080

typedef struct
{
    SDL_Texture **frames;
    int frame_count;
    int frame_duration;
} Animation;

enum AnimType
{
    IDLE,
    WALK_A,
    WALK_B,
    CLIMB_A,
    CLIMB_B,
    JUMP,
    HIT,
    NUM_ANIMATIONS
};

int main()
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        SDL_Log("SDL_Init error: %s", SDL_GetError());
        return 1;
    }
    if (IMG_Init(IMG_INIT_PNG) != IMG_INIT_PNG)
    {
        SDL_Log("IMG_Init error: %s", IMG_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Animation Sprite",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    if (!window)
    {
        SDL_Log("SDL_CreateWindow error: %s", SDL_GetError());
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        SDL_Log("SDL_CreateRenderer error: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Texture *idle_frames[1];
    idle_frames[0] = IMG_LoadTexture(renderer, "character_yellow_idle.png");

    SDL_Texture *walk_a_frames[1];
    walk_a_frames[0] = IMG_LoadTexture(renderer, "character_yellow_walk_a.png");

    SDL_Texture *walk_b_frames[1];
    walk_b_frames[0] = IMG_LoadTexture(renderer, "character_yellow_walk_b.png");

    SDL_Texture *climb_a_frames[1];
    climb_a_frames[0] = IMG_LoadTexture(renderer, "character_yellow_climb_a.png");

    SDL_Texture *climb_b_frames[1];
    climb_b_frames[0] = IMG_LoadTexture(renderer, "character_yellow_climb_b.png");

    SDL_Texture *jump_frames[1];
    jump_frames[0] = IMG_LoadTexture(renderer, "character_yellow_jump.png");

    SDL_Texture *hit_frames[1];
    hit_frames[0] = IMG_LoadTexture(renderer, "character_yellow_hit.png");

    Animation animations[NUM_ANIMATIONS] = {
        [IDLE] = {idle_frames, 1, 1000},
        [WALK_A] = {walk_a_frames, 1, 150},
        [WALK_B] = {walk_b_frames, 1, 150},
        [CLIMB_A] = {climb_a_frames, 1, 200},
        [CLIMB_B] = {climb_b_frames, 1, 200},
        [JUMP] = {jump_frames, 1, 1000},
        [HIT] = {hit_frames, 1, 1000}};

    // Nettoyage
    for (int i = 0; i < 1; i++)
        SDL_DestroyTexture(idle_frames[i]);
    for (int i = 0; i < 1; i++)
    {
        SDL_DestroyTexture(walk_a_frames[i]);
        SDL_DestroyTexture(walk_b_frames[i]);
        SDL_DestroyTexture(climb_a_frames[i]);
        SDL_DestroyTexture(climb_b_frames[i]);
    }
    for (int i = 0; i < 1; i++)
    {
        SDL_DestroyTexture(jump_frames[i]);
        SDL_DestroyTexture(hit_frames[i]);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}
