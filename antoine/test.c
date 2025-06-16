#include <SDL2/SDL.h>
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    float x, y;      // Position
    float vx, vy;    // Vitesse
    int size;
} Cube;

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Gravité Contrôlée",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    Cube cube = {WIDTH / 2.0, HEIGHT / 2.0, 0, 0, 40};

    float gravityX = 0.0, gravityY = 0.5; // gravité initiale vers le bas
    float speedLimit = 5.0;

    bool quit = false;
    SDL_Event event;

    while (!quit) {
        // Gérer les événements
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                quit = true;
            else if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_UP: gravityX = 0; gravityY = -0.5; break;
                    case SDLK_DOWN: gravityX = 0; gravityY = 0.5; break;
                    case SDLK_LEFT: gravityX = -0.5; gravityY = 0; break;
                    case SDLK_RIGHT: gravityX = 0.5; gravityY = 0; break;
                }
            }
        }

        // Appliquer la gravité
        cube.vx += gravityX;
        cube.vy += gravityY;

        // Limiter la vitesse
        if (cube.vx > speedLimit) cube.vx = speedLimit;
        if (cube.vx < -speedLimit) cube.vx = -speedLimit;
        if (cube.vy > speedLimit) cube.vy = speedLimit;
        if (cube.vy < -speedLimit) cube.vy = -speedLimit;

        // Déplacer le cube
        cube.x += cube.vx;
        cube.y += cube.vy;

        // Collisions avec les bords (rebond simple)
        if (cube.x < 0) { cube.x = 0; cube.vx = -cube.vx * 0.7; }
        if (cube.y < 0) { cube.y = 0; cube.vy = -cube.vy * 0.7; }
        if (cube.x + cube.size > WIDTH) { cube.x = WIDTH - cube.size; cube.vx = -cube.vx * 0.7; }
        if (cube.y + cube.size > HEIGHT) { cube.y = HEIGHT - cube.size; cube.vy = -cube.vy * 0.7; }

        // Dessin
        SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
        SDL_RenderClear(renderer);

        SDL_Rect rect = { (int)cube.x, (int)cube.y, cube.size, cube.size };
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_RenderFillRect(renderer, &rect);

        SDL_RenderPresent(renderer);

        SDL_Delay(16); // environ 60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
