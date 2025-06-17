#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdbool.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define SCALE 0.25f // Zoom arrière
#define LAYER_COUNT 6
#define BIRD_FRAME_COUNT 9

int main(int argc, char *argv[])
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }

    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG))
    {
        printf("IMG_Init Error: %s\n", IMG_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("assets 6 Couches",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          WINDOW_WIDTH, WINDOW_HEIGHT,
                                          SDL_WINDOW_OPENGL);
    if (!window)
    {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1,
                                                SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer)
    {
        SDL_DestroyWindow(window);
        printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    // Tableau contenant les chemins pour accéder aux différentes images
    char *layerFiles[LAYER_COUNT] = {
        "assets/forest/forest_moon.png",
        "assets/forest/forest_mountain.png",
        "assets/forest/forest_back.png",
        "assets/forest/forest_mid.png",
        "assets/forest/forest_long.png",
        "assets/forest/forest_short.png"};

    // Tableau contenant les vitesses de déplacement de chaque couche        
    float assetsSpeeds[LAYER_COUNT] = {
        0.05f,
        0.2f,
        0.4f,
        0.6f,
        0.8f,
        1.0f};

    // On déclare un tableau de textures et deux tableaux contenants les dimensions de chaque texture
    SDL_Texture *textures[LAYER_COUNT];
    int texWidths[LAYER_COUNT], texHeights[LAYER_COUNT];

    // Chargement des textures
    for (int i = 0; i < LAYER_COUNT; ++i)
    {
        SDL_Surface *surface = IMG_Load(layerFiles[i]);
        // Traitement en cas d'erreur
        if (!surface)
        {
            printf("IMG_Load Error on %s: %s\n", layerFiles[i], IMG_GetError());
            for (int j = 0; j < i; ++j)
                SDL_DestroyTexture(textures[j]);
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            IMG_Quit();
            SDL_Quit();
            return 1;
        }
        // Si tout s'est bien passé, on remplit le tableau de textures avec la surface chargée
        textures[i] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_QueryTexture(textures[i], NULL, NULL, &texWidths[i], &texHeights[i]);
        SDL_FreeSurface(surface);
    }

    // Chargement des 9 sprites de l'oiseau
    SDL_Texture *bird_frames[BIRD_FRAME_COUNT]; // Tableau qui va contenir les 9 textures
    int bird_w, bird_h;

    // Boucle permettant de load les surfaces grâces aux différentes tiles
    for (int i = 0; i < BIRD_FRAME_COUNT; ++i)
    {
        char filename[64];
        snprintf(filename, sizeof(filename), "sprite/t%d.png", i + 1);

        SDL_Surface *surface = IMG_Load(filename);
        // Traitement en cas d'erreur
        if (!surface)
        {
            printf("IMG_Load Error on %s: %s\n", filename, IMG_GetError());
            for (int j = 0; j < i; ++j)
                SDL_DestroyTexture(bird_frames[j]);
            for (int j = 0; j < LAYER_COUNT; ++j)
                SDL_DestroyTexture(textures[j]);
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            IMG_Quit();
            SDL_Quit();
            return 1;
        }
        // Si tout s'est bien passé on crée les textures grâce aux surfaces
        bird_frames[i] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_QueryTexture(bird_frames[i], NULL, NULL, &bird_w, &bird_h);
        SDL_FreeSurface(surface);
    }

    Uint32 last_frame_time = SDL_GetTicks();
    Uint32 frame_delay = 100; // 100 ms par frame
    int current_bird_frame = 0;

    // Création de l'oiseau en le centrant
    SDL_Rect bird_dst = {
        WINDOW_WIDTH / 2 - bird_w / 2,
        WINDOW_HEIGHT / 2 - bird_h / 2,
        bird_w,
        bird_h};

    // Variable simulant une caméra, en réalité elle permet juste d'implémenter le décalage des différentes images vers la gauche
    float cameraX = 0.0f;
    float cameraSpeedPerFrame = 15.0f; // vitesse de défilement
    bool running = true;

    while (running)
    {
        // Gestion des événements
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = false;
        }

        const Uint8 *keyboard = SDL_GetKeyboardState(NULL);

        // Déplacement vertical de l'oiseau
        if (keyboard[SDL_SCANCODE_UP])
            bird_dst.y -= 5;
        if (keyboard[SDL_SCANCODE_DOWN])
            bird_dst.y += 5;

        // Empêche l'oiseau de sortir de l'écran
        if (bird_dst.y < 0)
            bird_dst.y = 0;
        if (bird_dst.y + bird_dst.h > WINDOW_HEIGHT)
            bird_dst.y = WINDOW_HEIGHT - bird_dst.h;

        // Avance le fond uniquement si flèche droite pressée
        if (keyboard[SDL_SCANCODE_RIGHT])
            cameraX += cameraSpeedPerFrame;

        SDL_SetRenderDrawColor(renderer, 135, 206, 255, 255); // bleu ciel
        SDL_RenderClear(renderer);

        // Rendu des couches avec effet parallaxe
        for (int i = 0; i < LAYER_COUNT; ++i)
        {
            // Calcul de l'offset (décalage) pour chaque couche, le coefficient multiplicateur permet d'implémenter l'effet parallaxe avec différentes vitesses
            int offset = ((int)(cameraX * assetsSpeeds[i])) % texWidths[i]; // Le modulo permet de cycler l'offset pour qu'il ne dépasse pas la weight de la texture
            // Mise à l'échelle des dimensions
            int w = texWidths[i] * SCALE;
            int h = texHeights[i] * SCALE;

            // La boucle permet de faire 3 copies décalées tout les w, de manière à ce qu'il y ait toujours quelque chose d'affiché
            for (int j = -1; j <= 1; ++j)
            {
                SDL_Rect dst = {
                    -offset * SCALE + j * w,
                    WINDOW_HEIGHT - h,
                    w,
                    h};
                SDL_RenderCopy(renderer, textures[i], NULL, &dst);
            }
        }

        // Mise à jour animation oiseau
        Uint32 current_time = SDL_GetTicks();
        if (current_time - last_frame_time >= frame_delay)
        {
            // Si assez de temps s'est écoulé, on change l'indice de frame de l'oiseau, on utilise le modulo pour cycler
            current_bird_frame = (current_bird_frame + 1) % BIRD_FRAME_COUNT;
            last_frame_time = current_time;
        }

        // On affiche la frame actuelle
        SDL_RenderCopy(renderer, bird_frames[current_bird_frame], NULL, &bird_dst);

        SDL_RenderPresent(renderer);
    }

    // On supprime les différentes textures, renderer et window avant de quitter le programme
    for (int i = 0; i < BIRD_FRAME_COUNT; ++i)
        SDL_DestroyTexture(bird_frames[i]);
    for (int i = 0; i < LAYER_COUNT; ++i)
        SDL_DestroyTexture(textures[i]);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}
