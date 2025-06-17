#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>

#define SCREEN_WIDTH 1920
#define SCREEN_HEIGHT 1080

typedef struct
{
    SDL_Texture **frames; // tableau des frames
    int frame_count;
    int frame_duration; // en ms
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

    SDL_Window *window = SDL_CreateWindow("Multiple Animations",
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

    // Chargement des textures (1 frame par animation)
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

    // Vérification du chargement
    SDL_Texture *all_textures[] = {
        idle_frames[0],
        walk_a_frames[0],
        walk_b_frames[0],
        climb_a_frames[0],
        climb_b_frames[0],
        jump_frames[0],
        hit_frames[0]};
    int num_textures = sizeof(all_textures) / sizeof(all_textures[0]);

    for (int i = 0; i < num_textures; i++)
    {
        if (!all_textures[i])
        {
            SDL_Log("Erreur chargement texture %d : %s", i, SDL_GetError());
            for (int j = 0; j < i; j++)
                SDL_DestroyTexture(all_textures[j]);
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            IMG_Quit();
            SDL_Quit();
            return 1;
        }
    }

    Animation animations[NUM_ANIMATIONS] = {
        [IDLE] = {idle_frames, 1, 1000},
        [WALK_A] = {walk_a_frames, 1, 150},
        [WALK_B] = {walk_b_frames, 1, 150},
        [CLIMB_A] = {climb_a_frames, 1, 200},
        [CLIMB_B] = {climb_b_frames, 1, 200},
        [JUMP] = {jump_frames, 1, 1000},
        [HIT] = {hit_frames, 1, 1000}};

    float ground_level = (float)(SCREEN_HEIGHT - 128 - 100);
    SDL_Rect dest = {100, (int)ground_level, 128, 128};
    float posY = ground_level;

    enum AnimType current_animation = IDLE;
    int current_frame = 0;
    Uint32 last_frame_time = SDL_GetTicks();

    // Variables pour toggle animation marche / grimpe
    bool toggle_walk = false;
    bool toggle_climb = false;

    // Pour contrôle timing animation
    Uint32 last_walk_toggle_time = 0;
    Uint32 last_climb_toggle_time = 0;

    // Variables saut
    float velY = 0.0f;
    const float gravity = 0.5f;
    bool onGround = true;

    bool running = true;
    SDL_Event event;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = false;
        }

        const Uint8 *keys = SDL_GetKeyboardState(NULL);

        Uint32 now = SDL_GetTicks();

        // Saut
        if (keys[SDL_SCANCODE_SPACE] && onGround)
        {
            velY = -10.0f;
            onGround = false;
            current_animation = JUMP;
        }
        else if (keys[SDL_SCANCODE_A])
        {
            current_animation = HIT;
        }
        // Déplacement horizontal marche
        else if (keys[SDL_SCANCODE_RIGHT])
        {
            dest.x += 3;

            if (now - last_walk_toggle_time > 150)
            {
                toggle_walk = !toggle_walk;
                last_walk_toggle_time = now;
            }
            current_animation = toggle_walk ? WALK_A : WALK_B;
        }
        else if (keys[SDL_SCANCODE_LEFT])
        {
            dest.x -= 3;

            if (now - last_walk_toggle_time > 150)
            {
                toggle_walk = !toggle_walk;
                last_walk_toggle_time = now;
            }
            current_animation = toggle_walk ? WALK_A : WALK_B;
        }
        // Déplacement vertical grimpe (limité par le sol)
        else if (keys[SDL_SCANCODE_UP])
        {
            dest.y -= 3;

            if (now - last_climb_toggle_time > 200)
            {
                toggle_climb = !toggle_climb;
                last_climb_toggle_time = now;
            }
            current_animation = toggle_climb ? CLIMB_A : CLIMB_B;
        }
        else if (keys[SDL_SCANCODE_DOWN])
        {

            if (dest.y + 3 <= (int)ground_level)
            {
                dest.y += 3;

                if (now - last_climb_toggle_time > 200)
                {
                    toggle_climb = !toggle_climb;
                    last_climb_toggle_time = now;
                }
                current_animation = toggle_climb ? CLIMB_A : CLIMB_B;
            }
            else
            {

                dest.y = (int)ground_level;
            }
        }
        else
        {
            if (onGround)
                current_animation = IDLE;

            toggle_walk = false;
            toggle_climb = false;
        }

        // Mise à jour verticale saut
        if (!onGround)
        {
            velY += gravity;
            posY += velY;

            if (posY >= ground_level)
            {
                posY = ground_level;
                velY = 0;
                onGround = true;
            }
            dest.y = (int)posY;
        }
        else
        {
            posY = (float)dest.y;
        }

        Animation anim = animations[current_animation];

        if (anim.frame_count > 1)
        {
            if (now - last_frame_time >= (Uint32)anim.frame_duration)
            {
                current_frame = (current_frame + 1) % anim.frame_count;
                last_frame_time = now;
            }
        }
        else
        {
            current_frame = 0;
        }

        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, anim.frames[current_frame], NULL, &dest);
        SDL_RenderPresent(renderer);

        SDL_Delay(16); // ~60 FPS
    }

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
