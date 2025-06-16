#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct
{
    int x, y;
} Segment;



void drawCircle(SDL_Renderer *renderer, int centerX, int centerY, int radius)
{
    int dx = 0;
    int dy = radius;
    int d = 3 - 2 * radius;

    while (dy >= dx)
    {
        SDL_RenderDrawLine(renderer, centerX - dx, centerY - dy, centerX + dx, centerY - dy);
        SDL_RenderDrawLine(renderer, centerX - dy, centerY - dx, centerX + dy, centerY - dx);
        SDL_RenderDrawLine(renderer, centerX - dx, centerY + dy, centerX + dx, centerY + dy);
        SDL_RenderDrawLine(renderer, centerX - dy, centerY + dx, centerX + dy, centerY + dx);

        if (d < 0)
        {
            d = d + 4 * dx + 6;
        }
        else
        {
            d = d + 4 * (dx - dy) + 10;
            dy--;
        }
        dx++;
    }
}



int main(int argc, char *argv[])
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("Erreur SDL_Init : %s\n", SDL_GetError());
        return 1;
    }

    const int SEG_SIZE = 40;
    const int WINDOW_WIDTH = 1920;
    const int WINDOW_HEIGHT = 1080;

    SDL_Window *window = SDL_CreateWindow("Serpent",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    if (!window)
    {
        printf("Erreur SDL_CreateWindow : %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        printf("Erreur SDL_CreateRenderer : %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    Segment snake[100];
    int length = 3;
    snake[0].x = WINDOW_WIDTH / 2;
    snake[0].y = WINDOW_HEIGHT / 2;
    snake[1].x = snake[0].x - SEG_SIZE;
    snake[1].y = snake[0].y;
    snake[2].x = snake[1].x - SEG_SIZE;
    snake[2].y = snake[1].y;

    int running = 1;
    SDL_Event e;

    int dirX = 1;
    int dirY = 0;
    int numApples = 10;
    Segment apples[25];

    srand(time(NULL));
    for (int i = 0; i < numApples; i++)
    {
        apples[i].x = (rand() % ((WINDOW_WIDTH / SEG_SIZE) - 1)) * SEG_SIZE + SEG_SIZE / 2; // centré sur la case
        apples[i].y = (rand() % ((WINDOW_HEIGHT / SEG_SIZE) - 1)) * SEG_SIZE + SEG_SIZE / 2;
    }

    while (running)
    {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Dessiner le serpent en rectangles verts
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        for (int i = 0; i < length; i++)
        {
            SDL_Rect rect = {snake[i].x, snake[i].y, SEG_SIZE, SEG_SIZE};
            SDL_RenderFillRect(renderer, &rect);
        }

        // Dessiner les pommes en cercles rouges
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        for (int i = 0; i < numApples; i++)
        {
            drawCircle(renderer, apples[i].x, apples[i].y, SEG_SIZE / 2);
        }

        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                running = 0;
            else if (e.type == SDL_KEYDOWN)
            {
                switch (e.key.keysym.sym)
                {
                case SDLK_e:
                    running = 0;
                    break;
                case SDLK_UP:
                    if (dirY == 0)
                    {
                        dirX = 0;
                        dirY = -1;
                    }
                    break;
                case SDLK_DOWN:
                    if (dirY == 0)
                    {
                        dirX = 0;
                        dirY = 1;
                    }
                    break;
                case SDLK_LEFT:
                    if (dirX == 0)
                    {
                        dirX = -1;
                        dirY = 0;
                    }
                    break;
                case SDLK_RIGHT:
                    if (dirX == 0)
                    {
                        dirX = 1;
                        dirY = 0;
                    }
                    break;
                }
            }
        }

        SDL_Rect headRect = {snake[0].x, snake[0].y, SEG_SIZE, SEG_SIZE};
        for (int i = 0; i < numApples; i++)
        {
            SDL_Rect appleRect = {apples[i].x - SEG_SIZE / 2, apples[i].y - SEG_SIZE / 2, SEG_SIZE, SEG_SIZE};
            if (SDL_HasIntersection(&headRect, &appleRect))
            {
                for (int j = i; j < numApples - 1; j++)
                {
                    apples[j] = apples[j + 1];
                }
                numApples--;

                if (length < 100)
                {
                    snake[length] = snake[length - 1];
                    length++;
                }
                break;
            }
        }

        if (numApples == 0)
        {
            printf("Bravo, tu as mangé toutes les pommes !\n");
            running = 0;
        }

        for (int i = length - 1; i > 0; i--)
        {
            snake[i] = snake[i - 1];
        }

        snake[0].x += dirX * SEG_SIZE;
        snake[0].y += dirY * SEG_SIZE;

        if (snake[0].x < 0 || snake[0].x >= WINDOW_WIDTH || snake[0].y < 0 || snake[0].y >= WINDOW_HEIGHT)
        {
            printf("Game Over\n");
            running = 0;
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(100);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
