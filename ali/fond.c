#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define NUM_LAYERS 6

typedef struct {
    SDL_Texture* texture;
    float scroll_speed;
    float offset;
    int width, height;
} ParallaxLayer;

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);

    SDL_Window* window = SDL_CreateWindow("Parallax avec sol",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    const char* filenames[NUM_LAYERS] = {
        "0.png", "1.png", "2.png",
        "3.png", "4.png", "5.png"
    };

    ParallaxLayer layers[NUM_LAYERS];

    for (int i = 0; i < NUM_LAYERS; ++i) {
        SDL_Surface* surface = IMG_Load(filenames[i]);
        if (!surface) {
            SDL_Log("Erreur de chargement %s : %s", filenames[i], IMG_GetError());
            return 1;
        }

        layers[i].texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);

        SDL_QueryTexture(layers[i].texture, NULL, NULL, &layers[i].width, &layers[i].height);
        layers[i].offset = 0;
        layers[i].scroll_speed = 0.2f + 0.15f * i;
    }

    bool running = true;
    SDL_Event event;
    Uint32 last_time = SDL_GetTicks();

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = false;
        }

        Uint32 current_time = SDL_GetTicks();
        float delta_time = (current_time - last_time) / 1000.0f;
        last_time = current_time;

        SDL_RenderClear(renderer);

        // Affichage des 5 fonds étirés (layers 0 à 4)
        for (int i = 0; i < NUM_LAYERS - 1; ++i) {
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

        int sol_y = SCREEN_HEIGHT - layers[i].height + 8; // 🔽 ajustement vertical du sol (+8 pixels)

        for (int x = -layers[i].width + (int)layers[i].offset; x < SCREEN_WIDTH; x += layers[i].width) {
            SDL_Rect dest = {
                x,
                sol_y,
                layers[i].width,
                layers[i].height
            };
            SDL_RenderCopy(renderer, layers[i].texture, NULL, &dest);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // ~60 FPS
    }

    // Nettoyage
    for (int i = 0; i < NUM_LAYERS; ++i) {
        SDL_DestroyTexture(layers[i].texture);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return 0;
}
