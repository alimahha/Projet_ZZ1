#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure représentant un segment (position x, y)
typedef struct
{
    int x, y;
} Segment;

// Fonction pour dessiner un cercle plein (rempli) avec l'algorithme de Bresenham
void drawCircle(SDL_Renderer *renderer, int centerX, int centerY, int radius)
{
    int dx = 0;
    int dy = radius;
    int d = 3 - 2 * radius;

    // Tant que dx <= dy, on dessine les segments horizontaux symétriques pour remplir le cercle
    while (dy >= dx)
    {
        // Ligne horizontale entre les points symétriques pour chaque octant du cercle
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

    (void)argc;
    (void)argv;
    // Initialisation de la SDL (vidéo)
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("Erreur SDL_Init : %s\n", SDL_GetError());
        return 1;
    }

    const int SEG_SIZE = 40;       // Taille d'un segment / case
    const int WINDOW_WIDTH = 1728; // Largeur fenêtre
    const int WINDOW_HEIGHT = 972; // Hauteur fenêtre

    // Création de la fenêtre SDL
    SDL_Window *window = SDL_CreateWindow("Serpent",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    if (!window)
    {
        printf("Erreur SDL_CreateWindow : %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // Création du renderer pour dessiner dans la fenêtre
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        printf("Erreur SDL_CreateRenderer : %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Initialisation du serpent (tableau de segments)
    Segment snake[100];
    int length = 3; // Longueur initiale du serpent

    // Position initiale du serpent : tête au centre, les deux segments suivants à gauche
    snake[0].x = WINDOW_WIDTH / 2;
    snake[0].y = WINDOW_HEIGHT / 2;
    snake[1].x = snake[0].x - SEG_SIZE;
    snake[1].y = snake[0].y;
    snake[2].x = snake[1].x - SEG_SIZE;
    snake[2].y = snake[1].y;

    // Couleur du serpent
    int snakeColorR = 0;
    int snakeColorG = 255;
    int snakeColorB = 0;

    int running = 1; // Variable contrôle de la boucle principale
    SDL_Event e;     // Événements SDL (clavier, fermeture...)

    int dirX = 1; // Direction initiale horizontale (vers la droite)
    int dirY = 0; // Pas de déplacement vertical au départ

    int numApples = 10; // Nombre initial de pommes
    Segment apples[25]; // Tableau des positions des pommes

    srand(time(NULL)); // Initialisation de la graine aléatoire

    // Placement aléatoire des pommes (centrées dans les cases)
    for (int i = 0; i < numApples; i++)
    {
        apples[i].x = (rand() % ((WINDOW_WIDTH / SEG_SIZE) - 1)) * SEG_SIZE + SEG_SIZE / 2;
        apples[i].y = (rand() % ((WINDOW_HEIGHT / SEG_SIZE) - 1)) * SEG_SIZE + SEG_SIZE / 2;
    }

    // Boucle principale du jeu
    while (running)
    {
        // Effacer l'écran (noir)
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Dessiner le serpent (en vert, rectangles pleins)
        SDL_SetRenderDrawColor(renderer, snakeColorR, snakeColorG, snakeColorB, 255);
        for (int i = 0; i < length; i++)
        {
            SDL_Rect rect = {snake[i].x, snake[i].y, SEG_SIZE, SEG_SIZE};
            SDL_RenderFillRect(renderer, &rect);
        }

        // Dessiner les pommes (en rouge, cercles pleins)
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        for (int i = 0; i < numApples; i++)
        {
            drawCircle(renderer, apples[i].x, apples[i].y, SEG_SIZE / 2);
        }

        // Gestion des événements (fermeture fenêtre, clavier)
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT) // Fermeture fenêtre
                running = 0;
            else if (e.type == SDL_KEYDOWN) // Touche clavier enfoncée
            {
                switch (e.key.keysym.sym)
                {
                case SDLK_e: // Quitter avec la touche 'e'
                    running = 0;
                    break;
                case SDLK_UP:
                    if (dirY == 0) // Empêche de faire demi-tour verticalement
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
                    if (dirX == 0) // Empêche demi-tour horizontalement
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

        // Détection collision entre la tête du serpent et une pomme
        SDL_Rect headRect = {snake[0].x, snake[0].y, SEG_SIZE, SEG_SIZE};
        for (int i = 0; i < numApples; i++)
        {
            SDL_Rect appleRect = {apples[i].x - SEG_SIZE / 2, apples[i].y - SEG_SIZE / 2, SEG_SIZE, SEG_SIZE};
            if (SDL_HasIntersection(&headRect, &appleRect))
            {
                // Suppression de la pomme mangée (décalage du tableau)
                for (int j = i; j < numApples - 1; j++)
                {
                    apples[j] = apples[j + 1];
                }
                numApples--;

                // Allonger le serpent (en ajoutant un segment identique au dernier)
                if (length < 100)
                {
                    snake[length] = snake[length - 1];
                    length++;
                }
                
                // Changement de couleur lors de la collision
                snakeColorR = 50 + rand() % 206;
                snakeColorG = 50 + rand() % 206;
                snakeColorB = 50 + rand() % 206;

                break; // Sortir de la boucle pour ne pas vérifier plusieurs pommes en même temps
            }
        }

        // Si toutes les pommes sont mangées, victoire
        if (numApples == 0)
        {
            printf("Bravo, tu as mangé toutes les pommes !\n");
            running = 0;
        }

        // Déplacement du serpent : chaque segment prend la place du précédent
        for (int i = length - 1; i > 0; i--)
        {
            snake[i] = snake[i - 1];
        }

        // Déplacement de la tête dans la direction choisie
        snake[0].x += dirX * SEG_SIZE;
        snake[0].y += dirY * SEG_SIZE;

        // Vérification des collisions avec les bords de la fenêtre (fin de partie)
        if (snake[0].x < 0 || snake[0].x >= WINDOW_WIDTH || snake[0].y < 0 || snake[0].y >= WINDOW_HEIGHT)
        {
            printf("Game Over\n");
            running = 0;
        }

        // Afficher tout ce qui a été dessiné
        SDL_RenderPresent(renderer);

        // Petite pause pour contrôler la vitesse du jeu (100 ms)
        SDL_Delay(100);
    }

    // Nettoyage SDL avant la fermeture
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
