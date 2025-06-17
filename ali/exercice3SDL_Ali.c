#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define NUM_LAYERS 6

typedef struct
{
    SDL_Texture *texture;
    float scroll_speed;
    float offset;
    int width, height;
} ParallaxLayer;

// Structure pour une animation
typedef struct
{
    SDL_Texture **frames; // tableau de textures (les images de l'animation)
    int frame_count;      // nombre de frames
    int frame_duration;   // durée d'affichage de chaque frame (en ms)
} Animation;

// Types d'animations disponibles
enum AnimType
{
    IDLE,
    WALK_A,
    WALK_B,
    CLIMB_A,
    CLIMB_B,
    JUMP,
    HIT,
    NUM_ANIMATIONS // sert à définir la taille du tableau d'animations
};

int main()
{
    // Initialisation SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        SDL_Log("SDL_Init error: %s", SDL_GetError());
        return 1;
    }

    // Initialisation de SDL_image pour PNG
    if (IMG_Init(IMG_INIT_PNG) != IMG_INIT_PNG)
    {
        SDL_Log("IMG_Init error: %s", IMG_GetError());
        SDL_Quit();
        return 1;
    }

    // Création de la fenêtre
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

    const char *filenames[NUM_LAYERS] = {
        "0.png", "1.png", "2.png",
        "3.png", "4.png", "5.png"};

    ParallaxLayer layers[NUM_LAYERS];

    // Création du renderer
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        SDL_Log("SDL_CreateRenderer error: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    for (int i = 0; i < NUM_LAYERS; ++i)
    {
        SDL_Surface *surface = IMG_Load(filenames[i]);
        if (!surface)
        {
            SDL_Log("Erreur de chargement %s : %s", filenames[i], IMG_GetError());
            return 1;
        }

        layers[i].texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);

        SDL_QueryTexture(layers[i].texture, NULL, NULL, &layers[i].width, &layers[i].height);
        layers[i].offset = 0;
        layers[i].scroll_speed = 0.2f + 0.15f * i;
    }

    // Chargement des frames de chaque animation (1 image par animation ici)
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

    // Vérification que toutes les textures ont bien été chargées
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

    // Initialisation des animations
    Animation animations[NUM_ANIMATIONS] = {
        [IDLE] = {idle_frames, 1, 1000},
        [WALK_A] = {walk_a_frames, 1, 150},
        [WALK_B] = {walk_b_frames, 1, 150},
        [CLIMB_A] = {climb_a_frames, 1, 200},
        [CLIMB_B] = {climb_b_frames, 1, 200},
        [JUMP] = {jump_frames, 1, 1000},
        [HIT] = {hit_frames, 1, 1000}};

    // Position du personnage
    int sol_layer_index = NUM_LAYERS - 1; // Layer 5
    int sol_y = SCREEN_HEIGHT - layers[sol_layer_index].height + 8;
    float ground_level = (float)(sol_y - 128 + 18);

    SDL_Rect dest = {100, (int)ground_level, 128, 128}; // rectangle de destination pour afficher le sprite
    float posY = ground_level;                          // position Y réelle (float pour le saut)

    // Animation courante
    enum AnimType current_animation = IDLE;
    int current_frame = 0;
    Uint32 last_frame_time = SDL_GetTicks(); // pour l'animation

    // Variables pour alterner marche/grimpe
    bool toggle_walk = false;
    bool toggle_climb = false;

    Uint32 last_walk_toggle_time = 0;
    Uint32 last_climb_toggle_time = 0;

    // Variables du saut
    float velY = 0.0f;
    const float gravity = 0.5f;
    bool onGround = true;

    // Boucle principale
    bool running = true;
    SDL_Event event;
    Uint32 last_time = SDL_GetTicks();

    while (running)
    {
        // Gestion des événements
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = false;
        }

        const Uint8 *keys = SDL_GetKeyboardState(NULL); // récupération des touches

        Uint32 now = SDL_GetTicks();
        Uint32 current_time = SDL_GetTicks();
        float delta_time = (current_time - last_time) / 1000.0f;
        last_time = current_time;
        SDL_RenderClear(renderer);

        // Gestion des mouvements

        // Saut
        if (keys[SDL_SCANCODE_SPACE] && onGround)
        {
            velY = -15.0f;
            onGround = false;
            current_animation = JUMP;
        }
        // Attaque
        else if (keys[SDL_SCANCODE_A])
        {
            current_animation = HIT;
        }
        // Marche à droite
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
        // Marche à gauche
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
        // Monter (grimper)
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
        // Descendre (jusqu’au sol)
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
        // Sinon, état par défaut (idle)
        else
        {
            if (onGround)
                current_animation = IDLE;

            toggle_walk = false;
            toggle_climb = false;
        }

        // Gestion du saut (physique)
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

        // Affichage des 5 fonds étirés (layers 0 à 4)
        for (int i = 0; i < NUM_LAYERS - 1; ++i)
        {
            layers[i].offset += layers[i].scroll_speed;
            if (layers[i].offset >= SCREEN_WIDTH)
                layers[i].offset -= SCREEN_WIDTH;

            SDL_Rect dest1 = {-(int)layers[i].offset, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
            SDL_Rect dest2 = {SCREEN_WIDTH - (int)layers[i].offset, 0, SCREEN_WIDTH, SCREEN_HEIGHT};

            SDL_RenderCopy(renderer, layers[i].texture, NULL, &dest1);
            SDL_RenderCopy(renderer, layers[i].texture, NULL, &dest2);
        }

        // Affichage du sol (layer 5) avec taille réelle, répété horizontalement
        int i = NUM_LAYERS - 1;
        layers[i].offset += layers[i].scroll_speed;
        if (layers[i].offset >= layers[i].width)
            layers[i].offset -= layers[i].width;

        int sol_y = SCREEN_HEIGHT - layers[i].height + 18;

        for (int x = -layers[i].width + (int)layers[i].offset; x < SCREEN_WIDTH; x += layers[i].width)
        {
            SDL_Rect dest = {
                x,
                sol_y,
                layers[i].width,
                layers[i].height};
            SDL_RenderCopy(renderer, layers[i].texture, NULL, &dest);
        }

        // Mise à jour des frames d'animation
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

        // Rendu
        SDL_RenderCopy(renderer, anim.frames[current_frame], NULL, &dest);
        SDL_RenderPresent(renderer);

        SDL_Delay(16); // ~60 FPS
    }

    // Libération des textures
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

    for (int i = 0; i < NUM_LAYERS; ++i)
    {
        SDL_DestroyTexture(layers[i].texture);
    }

    // Libération des ressources SDL
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}
