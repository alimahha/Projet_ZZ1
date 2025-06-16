#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    SDL_Window *window_1 = NULL, *window_2 = NULL;
    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("Error : SDL initialisation - %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    window_1 = SDL_CreateWindow(
        "Fenêtre à gauche", 0, 0, 400, 300, SDL_WINDOW_RESIZABLE);
    if (window_1 == NULL) {
        SDL_Log("Error : SDL window 1 creation - %s\n", SDL_GetError());
        SDL_Quit();
        exit(EXIT_FAILURE);
    }

    // Boucle d'événements principale
    while (program_on) {
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    program_on = SDL_FALSE;
                    break;
                case SDL_KEYDOWN:
                    switch (event.key.keysym.sym) {
                        case SDLK_ESCAPE:
                            program_on = SDL_FALSE;
                            break;
                        default:
                            break;
                        case SDLK_n:
                            
                    }
                    break;
                default:
                    break;
            }
        }

        SDL_Delay(10); // Petite pause pour ne pas saturer le CPU
    }

    SDL_DestroyWindow(window_2);
    SDL_DestroyWindow(window_1);
    SDL_Quit();

    return 0;
}
