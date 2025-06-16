#include <SDL2/SDL.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

typedef struct
{
    float x, y;
    float vx, vy;
    int rayon;
} cercle;

void draw_circle(SDL_Renderer *renderer, int cx, int cy, int radius)
{
    for (int y = -radius; y <= radius; y++)
    {
        for (int x = -radius; x <= radius; x++)
        {
            if (x * x + y * y <= radius * radius)
            {
                SDL_RenderDrawPoint(renderer, cx + x, cy + y);
            }
        }
    }
}

void random_color(Uint8 *r, Uint8 *g, Uint8 *b)
{
    *r = rand() % 256;
    *g = rand() % 256;
    *b = rand() % 256;
}

int main(int argc, char *argv[])
{
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("Erreur d'initialisation de SDL: %s\n", SDL_GetError());
        return 1;
    }
    window = SDL_CreateWindow("Balle rebondissante",
                              SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED,
                              800, 600,
                              SDL_WINDOW_SHOWN);

    if (!window)
    {
        printf("Erreur de création de la fenêtre: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        printf("Erreur de création du renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;
    int posx, posy;
    cercle c = {5, 5, 0, 0.5, 40};    // cercle de centre (50,50) et de rayon 40 avec vitesse de 0 en x et 0.5 en y -> la balle tombe vers la bas au départ
    float gravityX = 0, gravityY = 0; // gravité
    float vitessemax = 5;
    Uint8 r = 0, g = 0, b = 0; // Couleur de la balle;
    int mur_x = 400;
    int mur_largeur = 10;
    int mur_hauteur = 600;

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
                    if (c.rayon > 5)
                    {
                        c.rayon = c.rayon - 5;
                    }
                }
                else if (event.wheel.y > 0)
                {
                    if (c.rayon < 100)
                    {
                        c.rayon = c.rayon + 5;
                    }
                }
                break;

            case SDL_KEYDOWN:
                switch (event.key.keysym.sym)
                {
                case SDLK_UP:
                    c.vy += -0.3;
                    break;
                case SDLK_DOWN:
                    c.vy += 0.3;
                    break;
                case SDLK_LEFT:
                    c.vx += -0.3;
                    break;
                case SDLK_RIGHT:
                    c.vx += 0.3;
                    break;
                case SDLK_ESCAPE:
                    program_on = SDL_FALSE;
                    break;
                }
                break;
            }
        }
        // limite de la vitesse
        if (c.vx > vitessemax)
            c.vx = vitessemax;
        if (c.vx < -vitessemax)
            c.vx = -vitessemax;
        if (c.vy > vitessemax)
            c.vy = vitessemax;
        if (c.vy < -vitessemax)
            c.vy = -vitessemax;
        c.x += c.vx;
        c.y += c.vy;
        if (c.x - c.rayon < 0) // si la balle dépasse le bord gauche alors la valeur en x=0 et la vitesse en x est opposée mais moins vite (*0,7) pour permettre un rebond
        {
            c.x = c.rayon;
            c.vx = -c.vx * 0.7;
            random_color(&r, &g, &b);
        }
        if (c.y - c.rayon < 0) // de la meme facon si la balle depasse le bord en haut
        {
            c.y = c.rayon;
            c.vy = -c.vy * 0.7;
            random_color(&r, &g, &b);
        }
        if (c.x + c.rayon > 800)
        {
            c.x = 800 - c.rayon;
            c.vx = -c.vx * 0.7;
            random_color(&r, &g, &b);
        }
        if (c.y + c.rayon > 600)
        {
            c.y = 600 - c.rayon;
            c.vy = -c.vy * 0.7;
            random_color(&r, &g, &b);
        }

        int trou_hauteur = c.rayon * 3;
        int trou_y = 300 - trou_hauteur / 2;

        // Vérifie si le centre de la balle est bien dans le trou verticalement
        int dans_trou = (c.y-c.rayon >= trou_y) && (c.y+c.rayon <= trou_y + trou_hauteur);

        if (c.x + c.rayon > mur_x && c.x - c.rayon < mur_x + mur_largeur && !dans_trou)
        {
            // Si la balle va vers la droite
            if (c.vx > 0 && c.x < mur_x)
            {
                c.x = mur_x - c.rayon;
                c.vx = -c.vx * 0.7;
                random_color(&r, &g, &b);
            }
            // Si la balle va vers la gauche
            else if (c.vx < 0 && c.x > mur_x + mur_largeur)
            {
                c.x = mur_x + mur_largeur + c.rayon;
                c.vx = -c.vx * 0.7;
                random_color(&r, &g, &b);
            }
        }

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);
        // Mur haut
        SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
        SDL_Rect mur_haut = {mur_x, 0, mur_largeur, trou_y};
        SDL_RenderFillRect(renderer, &mur_haut);

        // Mur bas
        SDL_Rect mur_bas = {mur_x, trou_y + trou_hauteur, mur_largeur, mur_hauteur - (trou_y + trou_hauteur)};
        SDL_RenderFillRect(renderer, &mur_bas);

        // couleur de dessin
        SDL_SetRenderDrawColor(renderer, r, g, b, 255);

        // Dessiner le cercle noir
        draw_circle(renderer, c.x, c.y, c.rayon);

        // Afficher le rendu
        SDL_RenderPresent(renderer);
    }
    // Nettoyage
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}