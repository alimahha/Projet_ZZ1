#include <SDL2/SDL.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
    SDL_Init(SDL_INIT_VIDEO);
    // Création de la fenêtre principale
    SDL_Window *mainWin = SDL_CreateWindow("Fenêtre principale",
                                           SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                           1920, 1080,
                                           SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);


    Uint32 mainWinID = SDL_GetWindowID(mainWin);

    int running = 1;
    SDL_Event e;

    while (running)
    {
        while (SDL_PollEvent(&e))
        {
            switch (e.type)
            {
            case SDL_QUIT: // Fermeture via la croix de la fenêtre
                running = 0;
                break;
            }
        }
    }
}