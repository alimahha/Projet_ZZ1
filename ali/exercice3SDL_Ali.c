#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>
#include <math.h>

// Définition des dimensions de l'écran
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define NUM_LAYERS 6 // Nombre de couches pour la parallaxe

// Structure représentant une couche de parallaxe
typedef struct
{
    SDL_Texture *texture; // Texture de la couche
    float scroll_factor;  // Facteur de défilement (plus petit = plus lent)
    float offset;         // Décalage horizontal
    int width, height;    // Dimensions de la texture
} ParallaxLayer;

// Structure pour une animation (ici, une seule image par animation)
typedef struct
{
    SDL_Texture **frames; // Pointeur vers tableau de frames (images)
    int frame_count;      // Nombre de frames
    int frame_duration;   // Durée entre chaque frame (en ms)
} Animation;

// Enumération des types d'animations du personnage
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
    // Initialisation des bibliothèques SDL
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);

    // Création de la fenêtre et du moteur de rendu
    SDL_Window *window = SDL_CreateWindow("Camera & Parallax", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // Chargement des images des couches de parallaxe
    const char *filenames[NUM_LAYERS] = {"0.png", "1.png", "2.png", "3.png", "4.png", "5.png"};
    ParallaxLayer layers[NUM_LAYERS];

    for (int i = 0; i < NUM_LAYERS; ++i)
    {
        SDL_Surface *surface = IMG_Load(filenames[i]);
        layers[i].texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
        SDL_QueryTexture(layers[i].texture, NULL, NULL, &layers[i].width, &layers[i].height);
        if (i == NUM_LAYERS - 1)
        {
            layers[i].scroll_factor = 0.6f;
        }
        else
        {
            layers[i].scroll_factor = 0.2f + 0.15f * i;
        }
        layers[i].scroll_factor = 0.2f + 0.15f * i; // plus le layer est proche, plus il bouge vite
        layers[i].offset = 0;
    }

    // Chargement des textures des animations du personnage
    SDL_Texture *idle_frames[1] = {IMG_LoadTexture(renderer, "character_yellow_idle.png")};
    SDL_Texture *walk_a_frames[1] = {IMG_LoadTexture(renderer, "character_yellow_walk_a.png")};
    SDL_Texture *walk_b_frames[1] = {IMG_LoadTexture(renderer, "character_yellow_walk_b.png")};
    SDL_Texture *climb_a_frames[1] = {IMG_LoadTexture(renderer, "character_yellow_climb_a.png")};
    SDL_Texture *climb_b_frames[1] = {IMG_LoadTexture(renderer, "character_yellow_climb_b.png")};
    SDL_Texture *jump_frames[1] = {IMG_LoadTexture(renderer, "character_yellow_jump.png")};
    SDL_Texture *hit_frames[1] = {IMG_LoadTexture(renderer, "character_yellow_hit.png")};

    // Définition des animations (chaque animation a une seule frame ici)
    Animation animations[NUM_ANIMATIONS] = {
        [IDLE] = {idle_frames, 1, 1000},
        [WALK_A] = {walk_a_frames, 1, 150},
        [WALK_B] = {walk_b_frames, 1, 150},
        [CLIMB_A] = {climb_a_frames, 1, 200},
        [CLIMB_B] = {climb_b_frames, 1, 200},
        [JUMP] = {jump_frames, 1, 1000},
        [HIT] = {hit_frames, 1, 1000}};

    // Définition de la position du sol à partir de la dernière couche
    int sol_layer_index = NUM_LAYERS - 1;
    int sol_y = SCREEN_HEIGHT - layers[sol_layer_index].height + 23;
    float ground_level = (float)(sol_y - 128 + 10);

    // Définition du rectangle du personnage
    SDL_Rect dest = {100, (int)ground_level + 5, 128, 128};
    float posY = ground_level;

    // Variables d’état du personnage
    enum AnimType current_animation = IDLE;
    int current_frame = 0;
    Uint32 last_frame_time = SDL_GetTicks();
    bool toggle_walk = false, toggle_climb = false;
    Uint32 last_walk_toggle_time = 0, last_climb_toggle_time = 0;
    float velY = 0.0f, gravity = 0.5f;
    bool onGround = true;

    // Variables de caméra
    float camera_x = 0;
    bool running = true;
    SDL_Event event;
    Uint32 last_time = SDL_GetTicks();

    // Boucle principale du jeu
    while (running)
    {
        // Traitement des événements (fermeture de fenêtre)
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = false;
        }

        // Récupération des touches clavier
        const Uint8 *keys = SDL_GetKeyboardState(NULL);
        Uint32 now = SDL_GetTicks();
        Uint32 current_time = SDL_GetTicks();
        float delta_time = (current_time - last_time) / 1000.0f;
        last_time = current_time;

        // Gestion des touches (saut, déplacement, actions)
        if (keys[SDL_SCANCODE_SPACE] && onGround)
        {
            velY = -15.0f;
            onGround = false;
            current_animation = JUMP;
        }
        else if (keys[SDL_SCANCODE_A])
        {
            current_animation = HIT;
        }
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
                dest.y = (int)ground_level;
        }
        else
        {
            if (onGround)
                current_animation = IDLE;
            toggle_walk = false;
            toggle_climb = false;
        }

        // Application de la gravité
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

        // Mise à jour de la position de la caméra en fonction du personnage
        camera_x = dest.x - SCREEN_WIDTH / 2 + dest.w / 2;

        SDL_RenderClear(renderer);

        // Rendu des couches de parallaxe (hors sol)
        for (int i = 0; i < NUM_LAYERS - 1; ++i)
        {
            layers[i].offset = fmodf(camera_x * layers[i].scroll_factor, (float)SCREEN_WIDTH);
            if (layers[i].offset < 0)
                layers[i].offset += SCREEN_WIDTH;

            for (int x = -(int)layers[i].offset; x < SCREEN_WIDTH; x += SCREEN_WIDTH)
            {
                SDL_Rect dest_rect = {x, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
                SDL_RenderCopy(renderer, layers[i].texture, NULL, &dest_rect);
            }
        }

        // Rendu de la couche du sol
        int i = sol_layer_index;
        layers[i].offset = fmodf(-camera_x * layers[i].scroll_factor, (float)layers[i].width);
        if (layers[i].offset < 0)
            layers[i].offset += layers[i].width;

        for (int x = -layers[i].width + (int)layers[i].offset; x < SCREEN_WIDTH; x += layers[i].width)
        {
            SDL_Rect dest = {x, sol_y, layers[i].width, layers[i].height};
            SDL_RenderCopy(renderer, layers[i].texture, NULL, &dest);
        }

        // Mise à jour de l’animation
        Animation anim = animations[current_animation];
        if (anim.frame_count > 1 && now - last_frame_time >= (Uint32)anim.frame_duration)
        {
            current_frame = (current_frame + 1) % anim.frame_count;
            last_frame_time = now;
        }
        else
        {
            current_frame = 0;
        }

        // Affichage du personnage au centre de l’écran
        SDL_Rect screen_dest = {SCREEN_WIDTH / 2 - dest.w / 2, dest.y, dest.w, dest.h};
        SDL_RenderCopy(renderer, anim.frames[current_frame], NULL, &screen_dest);

        // Affichage final
        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Limite à ~60 FPS
    }

    // Nettoyage
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return 0;
}
