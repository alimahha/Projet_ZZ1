#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void end_sdl(char ok, const char *msg, SDL_Window *window, SDL_Renderer *renderer)
{
    char msg_formated[255];
    int l;

    if (!ok)
    {
        strncpy(msg_formated, msg, 250);
        l = strlen(msg_formated);
        strcpy(msg_formated + l, " : %s\n");
        SDL_Log(msg_formated, SDL_GetError());
    }

    if (renderer != NULL)
        SDL_DestroyRenderer(renderer);
    if (window != NULL)
        SDL_DestroyWindow(window);

    SDL_Quit();

    if (!ok)
        exit(EXIT_FAILURE);
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_DisplayMode screen;

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
        end_sdl(0, "ERROR SDL INIT", window, renderer);

    SDL_GetCurrentDisplayMode(0, &screen);
    int win_width = screen.w * 0.66;
    int win_height = screen.h * 0.66;

    window = SDL_CreateWindow("Carré arc-en-ciel",
                              SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED,
                              win_width, win_height,
                              SDL_WINDOW_OPENGL);
    if (window == NULL)
        end_sdl(0, "ERROR WINDOW CREATION", window, renderer);

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (renderer == NULL)
        end_sdl(0, "ERROR RENDERER CREATION", window, renderer);

    SDL_Rect rectangle = {0, 0, 100, 100};
    int move_speed_x = 5;
    int move_speed_y = 5;

    Uint8 r = 255, g = 0, b = 0;

    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;

    while (program_on)
    {
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
                case SDL_QUIT:
                    program_on = SDL_FALSE;
                    break;

                case SDL_KEYDOWN:
                    switch (event.key.keysym.sym)
                    {
                        case SDLK_ESCAPE:
                            program_on = SDL_FALSE;
                            break;
                        case SDLK_UP:
                            if (abs(move_speed_x) < 20 && abs(move_speed_y) < 20)
                            {
                                move_speed_x += (move_speed_x > 0) ? 1 : -1;
                                move_speed_y += (move_speed_y > 0) ? 1 : -1;
                            }
                            break;
                        case SDLK_DOWN:
                            if (abs(move_speed_x) > 1 && abs(move_speed_y) > 1)
                            {
                                move_speed_x += (move_speed_x > 0) ? -1 : 1;
                                move_speed_y += (move_speed_y > 0) ? -1 : 1;
                            }
                            break;
                    }
                    break;

                default:
                    break;
            }
        }

        // Déplacement du carré
        rectangle.x += move_speed_x;
        rectangle.y += move_speed_y;

        // Rebond sur les bords de la fenêtre
        if (rectangle.x <= 0 || rectangle.x + rectangle.w >= win_width)
            move_speed_x = -move_speed_x;
        if (rectangle.y <= 0 || rectangle.y + rectangle.h >= win_height)
            move_speed_y = -move_speed_y;

        // Cycle RGB pour la couleur du carré
        if (r == 255 && g < 255 && b == 0) g += 5;
        else if (g == 255 && r > 0 && b == 0) r -= 5;
        else if (g == 255 && b < 255 && r == 0) b += 5;
        else if (b == 255 && g > 0 && r == 0) g -= 5;
        else if (b == 255 && r < 255 && g == 0) r += 5;
        else if (r == 255 && b > 0 && g == 0) b -= 5;

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, r, g, b, 255);
        SDL_RenderFillRect(renderer, &rectangle);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    end_sdl(1, "Normal ending", window, renderer);
    return EXIT_SUCCESS;
}
