#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>  // rand, srand
#include <time.h>    // time

// Constantes de pré-processeur pour la taille de la fenetre
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define SCALE 0.25f // Facteur multiplicateur de réduction des images
#define LAYER_COUNT 6 // Nombre de couches dans le parallaxe
#define BIRD_FRAME_COUNT 9 // Nombre de sprite pour l'oiseau
#define MAX_COINS 100 // nombre max de pièces


// Structure pour représenter une pièce
typedef struct {
    SDL_Rect dst;
    bool visible;
} Coin;

// Fonction permettant l'affichage du score du joueur en temps réel
void renderScore(SDL_Renderer *renderer, TTF_Font *font, int score)
{
    char scoreText[64];
    snprintf(scoreText, sizeof(scoreText), "Score: %d", score);

    SDL_Color white = {255, 255, 255, 255};

    SDL_Surface *surface = TTF_RenderText_Blended(font, scoreText, white);
    if (!surface)
    {
        printf("TTF_RenderText_Blended Error: %s\n", TTF_GetError());
        return;
    }

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    if (!texture)
    {
        printf("SDL_CreateTextureFromSurface Error: %s\n", SDL_GetError());
        return;
    }

    int texW = 0, texH = 0;
    SDL_QueryTexture(texture, NULL, NULL, &texW, &texH);
    SDL_Rect dstRect = {10, 10, texW, texH};

    SDL_RenderCopy(renderer, texture, NULL, &dstRect);
    SDL_DestroyTexture(texture);
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    // Initialisations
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

    if (TTF_Init() == -1)
    {
        printf("TTF_Init Error: %s\n", TTF_GetError());
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Minijeu",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          WINDOW_WIDTH, WINDOW_HEIGHT,
                                          SDL_WINDOW_OPENGL);
    if (!window)
    {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        TTF_Quit();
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
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    // Chargement de la police
    TTF_Font *font = TTF_OpenFont("arial.ttf", 24);
    if (!font)
    {
        printf("TTF_OpenFont Error: %s\n", TTF_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    // Tableau contenant les chemins pour accéder aux images pour le fond
    char *layerFiles[LAYER_COUNT] = {
        "assets/forest/forest_moon.png",
        "assets/forest/forest_mountain.png",
        "assets/forest/forest_back.png",
        "assets/forest/forest_mid.png",
        "assets/forest/forest_long.png",
        "assets/forest/forest_short.png"};

    // Tableau contenant les vitesses de mouvement de chaque couche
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

    // Chargement des textures pour le fond
    for (int i = 0; i < LAYER_COUNT; i++)
    {
        SDL_Surface *surface = IMG_Load(layerFiles[i]);
        // Traitement en cas d'erreur
        if (!surface)
        {
            printf("IMG_Load Error on %s: %s\n", layerFiles[i], IMG_GetError());
            for (int j = 0; j < i; j++){
                SDL_DestroyTexture(textures[j]);
            }
            TTF_CloseFont(font);
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            TTF_Quit();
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
    SDL_Texture *bird_frames[BIRD_FRAME_COUNT];
    int bird_w, bird_h;

    // Boucle permettant de load les surfaces grâces aux différentes tiles
    for (int i = 0; i < BIRD_FRAME_COUNT; i++)
    {
        char filename[64];
        snprintf(filename, sizeof(filename), "sprite/t%d.png", i + 1);

        SDL_Surface *surface = IMG_Load(filename);
        // Traitement en cas d'erreur
        if (!surface)
        {
            printf("IMG_Load Error on %s: %s\n", filename, IMG_GetError());
            // On détruit toutes les textures pour l'oiseau crées jusque là
            for (int j = 0; j < i; j++){
                SDL_DestroyTexture(bird_frames[j]);
            }
            // On détruit toutes les textures pour les couches
            for (int j = 0; j < LAYER_COUNT; j++){
                SDL_DestroyTexture(textures[j]);
            }
            TTF_CloseFont(font);
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            TTF_Quit();
            IMG_Quit();
            SDL_Quit();
            return 1;
        }
        // Si tout s'est bien passé on crée les textures grâce aux surfaces
        bird_frames[i] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_QueryTexture(bird_frames[i], NULL, NULL, &bird_w, &bird_h);
        SDL_FreeSurface(surface);
    }

    // Chargement de la pièce 
    SDL_Surface *coinSurface = IMG_Load("coin.png");
    // Traitement en cas d'erreur
    if (!coinSurface)
    {
        printf("IMG_Load Error on coin.png: %s\n", IMG_GetError());
        for (int i = 0; i < BIRD_FRAME_COUNT; ++i)
            SDL_DestroyTexture(bird_frames[i]);
        for (int i = 0; i < LAYER_COUNT; ++i)
            SDL_DestroyTexture(textures[i]);
        TTF_CloseFont(font);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }
    // Si tout s'est bien passé on crée la texture de la pièce
    SDL_Texture *coin_texture = SDL_CreateTextureFromSurface(renderer, coinSurface);
    int coin_w, coin_h;
    SDL_QueryTexture(coin_texture, NULL, NULL, &coin_w, &coin_h);
    SDL_FreeSurface(coinSurface);

    // On déclare un tableau qui contiendra toutes les pièces du jeu
    Coin coins[MAX_COINS];
    int coinSpacing = 200; // Espace entre chaque pièce
    srand((unsigned int)time(NULL));

    // Boucle permettant d'initialiser chaque pièce
    for (int i = 0; i < MAX_COINS; i++)
    {
        coins[i].dst.x = i * coinSpacing + WINDOW_WIDTH; // Coord x
        coins[i].dst.y = 50 + rand() % (WINDOW_HEIGHT - 100); // Coord y aléatoire
        coins[i].dst.w = (int)(coin_w * SCALE);
        coins[i].dst.h = (int)(coin_h * SCALE);
        coins[i].visible = true;
    }

    // Variables utiles pour la mise a jour de l'animation 
    Uint32 last_frame_time = SDL_GetTicks();
    Uint32 frame_delay = 100;
    int current_bird_frame = 0;

    // Création de l'oiseau en le centrant
    SDL_Rect bird_dst = {
        20,
        WINDOW_HEIGHT / 2 - bird_h / 2,
        bird_w / 1.5,
        bird_h / 1.5};

    // Variable simulant une caméra, en réalité elle permet juste d'implémenter le décalage des différentes images vers la gauche
    float cameraX = 0.0f;
    float cameraSpeedPerFrame = 5.0f;
    SDL_bool running = SDL_TRUE;

    int score = 0;

    while (running)
    {
        // Gestion des événements
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT){
                running = false;
            }
        }

        const Uint8 *keyboard = SDL_GetKeyboardState(NULL);

        // Déplacement vertical de l'oiseau
        if (keyboard[SDL_SCANCODE_UP]){
            bird_dst.y -= 10;
        }if (keyboard[SDL_SCANCODE_DOWN]){
            bird_dst.y += 10;
        }

        // Empêche l'oiseau de sortir de l'écran
        if (bird_dst.y < 0){
            bird_dst.y = 0;
        }if (bird_dst.y + bird_dst.h > WINDOW_HEIGHT){
            bird_dst.y = WINDOW_HEIGHT - bird_dst.h;
        }

        // On augmente la valeur de la camera pour simuler l'avancement vers la droite
        cameraX += cameraSpeedPerFrame;

        SDL_SetRenderDrawColor(renderer, 135, 206, 255, 255); // Ciel bleu clair
        SDL_RenderClear(renderer);

        // Rendu des couches avec effet parallaxe
        for (int i = 0; i < LAYER_COUNT; i++)
        {
            // Calcul de l'offset (décalage) pour chaque couche, le coefficient multiplicateur permet d'implémenter l'effet parallaxe avec différentes vitesses
            int offset = ((int)(cameraX * assetsSpeeds[i])) % texWidths[i]; // Le modulo permet de cycler l'offset pour qu'il ne dépasse pas la weight de la texture
            int w = texWidths[i] * SCALE;
            int h = texHeights[i] * SCALE;
            
            // La boucle permet de faire 3 copies décalées tout les w, de manière à ce qu'il y ait toujours quelque chose d'affiché
            for (int j = 0; j <= 1; j++)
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
        // On crée la frame à afficher
        SDL_RenderCopy(renderer, bird_frames[current_bird_frame], NULL, &bird_dst);


        // Boucle gérant l'affichage des pièces
        for (int i = 0; i < MAX_COINS; i++)
        {
            if (coins[i].visible)
            {
                // Calcul de la position de la pièce par rapport à la caméra
                int screenX = coins[i].dst.x - (int)cameraX;
                // Condition pour ne pas afficher les pièces hors écran
                if (screenX + coins[i].dst.w < 0 || screenX > WINDOW_WIDTH)
                    continue;

                // Création du rectangle contenant la pièce
                SDL_Rect coinScreenRect = {screenX, coins[i].dst.y, coins[i].dst.w / 5, coins[i].dst.h / 5};

            // Vérif d'intersection entre l'oiseau et la pièce
            if (SDL_HasIntersection(&bird_dst, &coinScreenRect))
            {
                // Si l'oiseau la touche, on la rend invisible, on augmente son score et on accélère légérement la vitesse de défilement
                coins[i].visible = false;
                score++;
                cameraSpeedPerFrame += 0.1;
            }
            // Si pas de collision, on crée l'élément à afficher
            else{
                SDL_RenderCopy(renderer, coin_texture, NULL, &coinScreenRect);
            }
            }
        }

        renderScore(renderer, font, score); // Affichage du score

        // Affichage du rendu
        SDL_RenderPresent(renderer);
    }

    // On supprime les différentes textures, renderer et window avant de quitter le programme
    SDL_DestroyTexture(coin_texture);
    for (int i = 0; i < BIRD_FRAME_COUNT; ++i)
        SDL_DestroyTexture(bird_frames[i]);
    for (int i = 0; i < LAYER_COUNT; ++i)
        SDL_DestroyTexture(textures[i]);

    TTF_CloseFont(font);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_Quit();
    IMG_Quit();
    SDL_Quit();

    return 0;
}
