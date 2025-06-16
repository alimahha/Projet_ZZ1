#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_WINDOWS 9 // Constante de préprocesseur qui vaut le nombre max de fenêtres
#define MOVE_STEP 20 // Constante de préprocesseur qui indique le pas de déplacement des fenêtres

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        SDL_Log("SDL_Init Error: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    SDL_Window *windows[MAX_WINDOWS] = {NULL};
    int window_count = 0; // Compteur de nombre de fenêtres
    int selected_window = -1; // Entier valant la fenêtre actuelle sélectionnée, -1 par défaut
    int w,h;
    int x,y;
    SDL_bool running = SDL_TRUE;
    SDL_Event event;

    // Création fenêtre initiale
    windows[0] = SDL_CreateWindow(
        "Fenêtre 0 (auto)",
        100, 100,
        300, 200,
        SDL_WINDOW_RESIZABLE);

    if (!windows[0])
    {
        SDL_Log("Erreur création fenêtre initiale : %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }
    // Création d'une fenêtre initiale
    window_count = 1;
    SDL_Log("Fenêtre 0 créée.\n");

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_QUIT:
                running = SDL_FALSE;
                break;

            case SDL_KEYDOWN:
            {
                // Gestion sélection fenêtre par touche 0-9 (attention, pas les touches du pavé numérique)
                if (event.key.keysym.sym >= SDLK_0 && event.key.keysym.sym <= SDLK_9)
                {
                    selected_window = event.key.keysym.sym - SDLK_0;
                    if (selected_window >= window_count)
                    {
                        SDL_Log("Fenetre %d pas cree\n", selected_window);
                        selected_window = -1; // désélection si inexistante
                    }
                    else
                    {
                        SDL_Log("Fenetre %d selectionnee\n", selected_window);
                    }
                    break; // sort du switch SDL_KEYDOWN après sélection
                }

                // Autres touches
                switch (event.key.keysym.sym)
                {
                case SDLK_ESCAPE:
                    running = SDL_FALSE;
                    break;

                // Cas permettant de créer de nouvelles fenêtres
                case SDLK_n:
                    // Si le maximum est atteint, on ferme toutes les fenêtres
                    if (window_count > MAX_WINDOWS)
                    {
                        for (int i = 0; i < window_count; ++i)
                        {
                            if (windows[i])
                            {
                                SDL_DestroyWindow(windows[i]);
                                windows[i] = NULL;
                            }
                        }
                        window_count = 0;
                        selected_window = -1;
                        running = SDL_FALSE;
                    }
                    else
                    {
                        // Sinon, on crée une nouvelle fenêtre en la décalant par rapport aux précédentes grâce à window_count
                        char title[64];
                        snprintf(title, sizeof(title), "Fenêtre %d", window_count);
                        SDL_Window *new_window = SDL_CreateWindow(
                            title,
                            100 + 50 * window_count,
                            100 + 50 * window_count,
                            300, 200,
                            SDL_WINDOW_RESIZABLE);
                        if (!new_window)
                        {
                            SDL_Log("Erreur création fenêtre %d : %s\n", window_count, SDL_GetError());
                        }
                        else
                        {
                            windows[window_count++] = new_window;
                            SDL_Log("Fenêtre %d créée.\n", window_count - 1);
                        }
                    }
                    break;
                // Gestion des déplacements de la fenêtre sélectionnée avec les flèches du clavier
                case SDLK_LEFT:
                case SDLK_RIGHT:
                case SDLK_UP:
                case SDLK_DOWN:
                    if (selected_window >= 0 && selected_window < window_count)
                    {
                        SDL_GetWindowPosition(windows[selected_window], &x, &y);

                        SDL_GetWindowSize(windows[selected_window], &w, &h);

                        SDL_DisplayMode mode;
                        if (SDL_GetCurrentDisplayMode(0, &mode) != 0)
                        {
                            SDL_Log("Erreur SDL_GetCurrentDisplayMode: %s\n", SDL_GetError());
                            break;
                        }

                        switch (event.key.keysym.sym)
                        {
                        case SDLK_LEFT:
                            x -= MOVE_STEP;
                            break;
                        case SDLK_RIGHT:
                            x += MOVE_STEP;
                            break;
                        case SDLK_UP:
                            y -= MOVE_STEP;
                            break;
                        case SDLK_DOWN:
                            y += MOVE_STEP;
                            break;
                        }

                        // Appliquer les limites (ne pas sortir de l'écran)
                        if (x < 0)
                            x = 0;
                        if (y < 0)
                            y = 0;
                        if (x + w > mode.w)
                            x = mode.w - w;
                        if (y + h > mode.h)
                            y = mode.h - h;

                        SDL_SetWindowPosition(windows[selected_window], x, y);
                        SDL_Log("Fenêtre %d déplacée à (%d, %d)\n", selected_window, x, y);
                    }
                    break;

                default:
                    break;
                }
                break;
            }

            // Agrandissement ou rétrécissement de la fenêtre sélectionnée grâce à la molette
            case SDL_MOUSEWHEEL:
                if (selected_window >= 0 && selected_window < window_count)
                {
                    SDL_GetWindowSize(windows[selected_window], &w, &h);

                    if (event.wheel.y > 0)
                    {
                        w += 20;
                        h += 15;
                    }
                    else if (event.wheel.y < 0)
                    {
                        w -= 20;
                        h -= 15;
                        if (w < 100)
                            w = 100;
                        if (h < 100)
                            h = 100;
                    }

                    SDL_SetWindowSize(windows[selected_window], w, h);
                    SDL_Log("Taille de la fenêtre %d : %dx%d\n", selected_window, w, h);
                }
                break;

            default:
                break;
            }
        }

        SDL_Delay(50);
    }

    // Nettoyage final
    for (int i = 0; i < window_count; ++i)
    {
        if (windows[i])
        {
            SDL_DestroyWindow(windows[i]);
        }
    }

    SDL_Quit();
    return 0;
}
