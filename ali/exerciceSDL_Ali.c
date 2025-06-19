#include <SDL2/SDL.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
    SDL_Init(SDL_INIT_VIDEO); // Initialisation de la SDL pour la gestion vidéo

    (void)argc;
    (void)argv;
    // Dimensions de la fenêtre principale
    int mainWinW = 800;
    int mainWinH = 600;

    // Création de la fenêtre principale
    SDL_Window *mainWin = SDL_CreateWindow("Fenêtre principale",
                                           SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                           mainWinW, mainWinH,
                                           SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

    Uint32 mainWinID = SDL_GetWindowID(mainWin); // Identifiant unique de la fenêtre principale

    SDL_Window *miniWindows[4] = {NULL}; // Tableau pour stocker les 4 mini-fenêtres
    int mainWindowOpen = 1;              // Booléen indiquant si la fenêtre principale est ouverte
    int running = 1;                     // Booléen pour maintenir la boucle principale

    SDL_Event e; // Variable pour récupérer les événements

    // Ratios pour calculer les dimensions des mini-fenêtres
    float ratioW = 0.5f;
    float ratioH = 0.5f;

    // Espacements entre fenêtres
    int spacing = 10;
    int extraVerticalSpacing = 40;

    // Valeurs de déplacement et redimensionnement
    const int RESIZE_DELTA = 20;
    const int MOVE_DELTA = 10;

    int invertResize = 0; // 0 = agrandir, 1 = rétrécir

    // Fonction utilitaire : retourne la SDL_Window* correspondant à un ID donné
    SDL_Window *getWindowByID(Uint32 id)
    {
        if (mainWindowOpen && SDL_GetWindowID(mainWin) == id)
            return mainWin;
        for (int i = 0; i < 4; i++)
        {
            if (miniWindows[i] && SDL_GetWindowID(miniWindows[i]) == id)
                return miniWindows[i];
        }
        return NULL;
    }

    // Boucle principale
    while (running)
    {
        while (SDL_PollEvent(&e))
        {
            switch (e.type)
            {
            case SDL_QUIT: // Fermeture via la croix de la fenêtre
                running = 0;
                break;

            case SDL_KEYDOWN: // Lorsqu'une touche est enfoncée
                // Quitter avec la touche 'E'
                if (e.key.keysym.sym == SDLK_e)
                {
                    running = 0;
                    break;
                }

                // Inverser le mode redimensionnement avec la touche 'T'
                if (e.key.keysym.sym == SDLK_t)
                {
                    invertResize = !invertResize;
                    printf("Mode redimensionnement : %s\n", invertResize ? "Réduction" : "Agrandissement");
                    break;
                }

                // Fermer la fenêtre active avec la touche 'Y'
                if (e.key.keysym.sym == SDLK_y)
                {
                    SDL_Window *win = getWindowByID(e.key.windowID);
                    if (win)
                    {
                        if (mainWindowOpen && win == mainWin)
                        {
                            SDL_DestroyWindow(mainWin);
                            mainWin = NULL;
                            mainWindowOpen = 0;
                        }
                        else
                        {
                            for (int i = 0; i < 4; i++)
                            {
                                if (miniWindows[i] == win)
                                {
                                    SDL_DestroyWindow(miniWindows[i]);
                                    miniWindows[i] = NULL;
                                    break;
                                }
                            }
                        }
                    }
                    break;
                }

                // Déplacement et redimensionnement
                SDL_Window *win = getWindowByID(e.key.windowID);
                if (win)
                {
                    int x, y, w, h;
                    SDL_GetWindowPosition(win, &x, &y);
                    SDL_GetWindowSize(win, &w, &h);

                    // Déplacement avec ZQSD
                    switch (e.key.keysym.sym)
                    {
                    case SDLK_z:
                        y -= MOVE_DELTA;
                        break;
                    case SDLK_s:
                        y += MOVE_DELTA;
                        break;
                    case SDLK_q:
                        x -= MOVE_DELTA;
                        break;
                    case SDLK_d:
                        x += MOVE_DELTA;
                        break;
                    }

                    // Redimensionnement avec les flèches
                    if (!invertResize)
                    {
                        // Mode agrandissement
                        switch (e.key.keysym.sym)
                        {
                        case SDLK_UP:
                            y -= RESIZE_DELTA;
                            h += RESIZE_DELTA;
                            break;
                        case SDLK_DOWN:
                            h += RESIZE_DELTA;
                            break;
                        case SDLK_LEFT:
                            x -= RESIZE_DELTA;
                            w += RESIZE_DELTA;
                            break;
                        case SDLK_RIGHT:
                            w += RESIZE_DELTA;
                            break;
                        }
                    }
                    else
                    {
                        // Mode réduction
                        switch (e.key.keysym.sym)
                        {
                        case SDLK_UP:
                            y += RESIZE_DELTA;
                            h -= RESIZE_DELTA;
                            break;
                        case SDLK_DOWN:
                            h -= RESIZE_DELTA;
                            break;
                        case SDLK_LEFT:
                            x += RESIZE_DELTA;
                            w -= RESIZE_DELTA;
                            break;
                        case SDLK_RIGHT:
                            w -= RESIZE_DELTA;
                            break;
                        }
                    }

                    // Empêcher la fenêtre de devenir trop petite
                    if (w < 50)
                        w = 50;
                    if (h < 50)
                        h = 50;

                    SDL_SetWindowPosition(win, x, y);
                    SDL_SetWindowSize(win, w, h);
                }
                break;

            case SDL_MOUSEBUTTONDOWN: // Clic dans la fenêtre principale
                if (mainWindowOpen && e.button.windowID == mainWinID)
                {
                    // Obtenir position et taille de la fenêtre principale
                    int mainX, mainY;
                    SDL_GetWindowPosition(mainWin, &mainX, &mainY);
                    SDL_GetWindowSize(mainWin, &mainWinW, &mainWinH);

                    // Calculer taille et position des mini-fenêtres
                    int miniW = (int)(mainWinW * ratioW);
                    int miniH = (int)(mainWinH * ratioH);
                    int totalMiniHeight = 2 * miniH + spacing + extraVerticalSpacing;
                    int miniTopY = mainY + (mainWinH - totalMiniHeight) / 2;

                    // Supprimer la fenêtre principale
                    SDL_DestroyWindow(mainWin);
                    mainWindowOpen = 0;

                    // Créer les 4 mini-fenêtres autour de l'emplacement de la fenêtre principale
                    miniWindows[0] = SDL_CreateWindow("Mini fenêtre haut gauche",
                                                      mainX - miniW - spacing,
                                                      miniTopY,
                                                      miniW, miniH, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

                    miniWindows[2] = SDL_CreateWindow("Mini fenêtre bas gauche",
                                                      mainX - miniW - spacing,
                                                      miniTopY + miniH + spacing + extraVerticalSpacing,
                                                      miniW, miniH, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

                    miniWindows[1] = SDL_CreateWindow("Mini fenêtre haut droite",
                                                      mainX + mainWinW + spacing,
                                                      miniTopY,
                                                      miniW, miniH, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

                    miniWindows[3] = SDL_CreateWindow("Mini fenêtre bas droite",
                                                      mainX + mainWinW + spacing,
                                                      miniTopY + miniH + spacing + extraVerticalSpacing,
                                                      miniW, miniH, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
                }
                break;
            }
        }

        SDL_Delay(10); // Petite pause pour éviter une boucle trop rapide
    }

    // Nettoyage des mini-fenêtres restantes
    for (int i = 0; i < 4; i++)
    {
        if (miniWindows[i])
            SDL_DestroyWindow(miniWindows[i]);
    }

    SDL_Quit(); // Libération des ressources SDL
    return 0;
}
