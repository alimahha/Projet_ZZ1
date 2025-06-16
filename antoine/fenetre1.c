#include <SDL2/SDL.h>
#include <stdio.h>

int verifinto(SDL_Window *window_1, int newx, int newy)
{
    SDL_DisplayMode dm;
    SDL_GetCurrentDisplayMode(0, &dm);

    int windoww, windowh;
    SDL_GetWindowSize(window_1, &windoww, &windowh);

    if (newx < 0 || newx + windoww > dm.w || newy < 0 || newy + windowh > dm.h)
    {
        return -1;
    }
    return 0;
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        SDL_Log("Error : SDL initialisation - %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window_1 = SDL_CreateWindow(
        "ma window",
        0, 0,
        400, 300,
        SDL_WINDOW_RESIZABLE);

    if (window_1 == NULL)
    {
        SDL_Log("Error : SDL window 1 creation - %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;

    int posx, posy;
    SDL_GetWindowPosition(window_1, &posx, &posy);

    int windoww, windowh;
    SDL_GetWindowSize(window_1, &windoww, &windowh);

    while (program_on)
    {
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_QUIT:
                program_on = SDL_FALSE;
                break;

            case SDL_MOUSEWHEEL:
                if (event.wheel.y < 0)
                {
                    if (verifinto(window_1, posx, posy + 10) == 0)
                    {
                        SDL_SetWindowPosition(window_1, posx, posy + 10);
                        SDL_GetWindowPosition(window_1, &posx, &posy);
                    }
                }
                else if (event.wheel.y > 0)
                {
                    if (verifinto(window_1, posx, posy - 10) == 0)
                    {
                        SDL_SetWindowPosition(window_1, posx, posy - 10);
                        SDL_GetWindowPosition(window_1, &posx, &posy);
                    }
                }
                break;

            case SDL_KEYDOWN:
                switch (event.key.keysym.sym)
                {
                case SDLK_LEFT:
                    if (verifinto(window_1, posx - 10, posy) == 0)
                    {
                        SDL_SetWindowPosition(window_1, posx - 10, posy);
                        SDL_GetWindowPosition(window_1, &posx, &posy);
                    }
                    break;

                case SDLK_RIGHT:
                    if (verifinto(window_1, posx + 10, posy) == 0)
                    {
                        SDL_SetWindowPosition(window_1, posx + 10, posy);
                        SDL_GetWindowPosition(window_1, &posx, &posy);
                    }
                    break;

                case SDLK_UP:
                    SDL_SetWindowSize(window_1, windoww + 10, windowh + 10);
                    SDL_GetWindowSize(window_1, &windoww, &windowh);
                    break;

                case SDLK_DOWN:
                    if (windowh > 20)
                    {
                        SDL_SetWindowSize(window_1, windoww - 10, windowh - 10);
                        SDL_GetWindowSize(window_1, &windoww, &windowh);
                    }
                    break;
                case SDLK_SPACE:
                    SDL_Window *w2;
                    int x,y,w,h;
                    w2 = SDL_CreateWindow(
                        "w2",
                        posx, posy,
                        windoww, windowh,
                        SDL_WINDOW_RESIZABLE);

                    if (w2 == NULL)
                    {
                        SDL_Log("Error : SDL window 1 creation - %s\n", SDL_GetError());
                        SDL_Quit();
                        return 1;
                    }
                    SDL_GetWindowPosition(w2,&x,&y);
                    SDL_GetWindowSize(w2,&w,&h);
                    while(verifinto(w2,x+10,y)==0){
                        SDL_SetWindowPosition(w2,x+10,y);
                        SDL_SetWindowSize(w2, w - 3, h - 3);
                        w=w-3;
                        h=h-3;
                        x=x+10;
                        SDL_Delay(5);
                    }
                    SDL_DestroyWindow(w2);
                    break;
                case SDLK_ESCAPE:
                    program_on = SDL_FALSE;
                    break;
                }
                break;
            }
        }
        SDL_Delay(16);
    }

    SDL_DestroyWindow(window_1);
    SDL_Quit();

    return 0;
}
