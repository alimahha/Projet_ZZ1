#include <SDL2/SDL.h>
#include <stdio.h>

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);

    int mainWinW = 800;
    int mainWinH = 600;

    SDL_Window* mainWin = SDL_CreateWindow("Fenêtre principale",
                                           SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                           mainWinW, mainWinH,
                                           SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

    SDL_Renderer* mainRenderer = SDL_CreateRenderer(mainWin, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    Uint32 mainWinID = SDL_GetWindowID(mainWin);

    SDL_Window* miniWindows[4] = { NULL };
    SDL_Renderer* miniRenderers[4] = { NULL };

    int mainWindowOpen = 1;
    int running = 1;

    SDL_Event e;

    float ratioW = 0.5f;
    float ratioH = 0.5f;
    int spacing = 10;
    int extraVerticalSpacing = 40;

    const int RESIZE_DELTA = 20;
    const int MOVE_DELTA = 10;

    int invertResize = 0; // 0 = agrandir, 1 = rétrécir

    // Fonction pour récupérer fenêtre par ID
    SDL_Window* getWindowByID(Uint32 id) {
        if (mainWindowOpen && SDL_GetWindowID(mainWin) == id)
            return mainWin;
        for (int i = 0; i < 4; i++) {
            if (miniWindows[i] && SDL_GetWindowID(miniWindows[i]) == id)
                return miniWindows[i];
        }
        return NULL;
    }

    // Fonction pour récupérer renderer par fenêtre
    SDL_Renderer* getRendererByWindow(SDL_Window* win) {
        if (mainWindowOpen && win == mainWin)
            return mainRenderer;
        for (int i = 0; i < 4; i++) {
            if (miniWindows[i] == win)
                return miniRenderers[i];
        }
        return NULL;
    }

    while (running) {
        while (SDL_PollEvent(&e)) {
            switch (e.type) {
                case SDL_QUIT:
                    running = 0;
                    break;

                case SDL_KEYDOWN:
                    // Quitter avec E
                    if (e.key.keysym.sym == SDLK_e) {
                        running = 0;
                        break;
                    }

                    // Toggle invertResize avec T
                    if (e.key.keysym.sym == SDLK_t) {
                        invertResize = !invertResize;
                        printf("Mode redimensionnement : %s\n", invertResize ? "Réduction" : "Agrandissement");
                        break;
                    }

                    // Appliquer déplacement et redimensionnement
                    {
                        SDL_Window* win = getWindowByID(e.key.windowID);
                        if (win) {
                            int x, y, w, h;
                            SDL_GetWindowPosition(win, &x, &y);
                            SDL_GetWindowSize(win, &w, &h);

                            // Déplacement ZQSD (toujours même sens)
                            switch (e.key.keysym.sym) {
                                case SDLK_z: y -= MOVE_DELTA; break;
                                case SDLK_s: y += MOVE_DELTA; break;
                                case SDLK_q: x -= MOVE_DELTA; break;
                                case SDLK_d: x += MOVE_DELTA; break;
                            }

                            // Redimensionnement avec flèches (inversé si invertResize = 1)
                            if (!invertResize) {
                                switch (e.key.keysym.sym) {
                                    case SDLK_UP: y -= RESIZE_DELTA; h += RESIZE_DELTA; break;
                                    case SDLK_DOWN: h += RESIZE_DELTA; break;
                                    case SDLK_LEFT: x -= RESIZE_DELTA; w += RESIZE_DELTA; break;
                                    case SDLK_RIGHT: w += RESIZE_DELTA; break;
                                }
                            } else {
                                // Inversé : on réduit la taille au lieu d'agrandir
                                switch (e.key.keysym.sym) {
                                    case SDLK_UP: y += RESIZE_DELTA; h -= RESIZE_DELTA; break;
                                    case SDLK_DOWN: h -= RESIZE_DELTA; break;
                                    case SDLK_LEFT: x += RESIZE_DELTA; w -= RESIZE_DELTA; break;
                                    case SDLK_RIGHT: w -= RESIZE_DELTA; break;
                                }
                            }

                            // Limiter taille minimum à 50x50 pour éviter bugs
                            if (w < 50) w = 50;
                            if (h < 50) h = 50;

                            SDL_SetWindowPosition(win, x, y);
                            SDL_SetWindowSize(win, w, h);
                        }
                    }
                    break;

                case SDL_MOUSEBUTTONDOWN:
                    if (mainWindowOpen && e.button.windowID == mainWinID) {
                        int mainX, mainY;
                        SDL_GetWindowPosition(mainWin, &mainX, &mainY);
                        SDL_GetWindowSize(mainWin, &mainWinW, &mainWinH);

                        int miniW = (int)(mainWinW * ratioW);
                        int miniH = (int)(mainWinH * ratioH);

                        int totalMiniHeight = 2 * miniH + spacing + extraVerticalSpacing;
                        int miniTopY = mainY + (mainWinH - totalMiniHeight) / 2;

                        SDL_DestroyRenderer(mainRenderer);
                        SDL_DestroyWindow(mainWin);
                        mainWindowOpen = 0;

                        miniWindows[0] = SDL_CreateWindow("Mini fenêtre haut gauche",
                                                         mainX - miniW - spacing,
                                                         miniTopY,
                                                         miniW, miniH, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
                        miniRenderers[0] = SDL_CreateRenderer(miniWindows[0], -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

                        miniWindows[2] = SDL_CreateWindow("Mini fenêtre bas gauche",
                                                         mainX - miniW - spacing,
                                                         miniTopY + miniH + spacing + extraVerticalSpacing,
                                                         miniW, miniH, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
                        miniRenderers[2] = SDL_CreateRenderer(miniWindows[2], -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

                        miniWindows[1] = SDL_CreateWindow("Mini fenêtre haut droite",
                                                         mainX + mainWinW + spacing,
                                                         miniTopY,
                                                         miniW, miniH, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
                        miniRenderers[1] = SDL_CreateRenderer(miniWindows[1], -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

                        miniWindows[3] = SDL_CreateWindow("Mini fenêtre bas droite",
                                                         mainX + mainWinW + spacing,
                                                         miniTopY + miniH + spacing + extraVerticalSpacing,
                                                         miniW, miniH, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
                        miniRenderers[3] = SDL_CreateRenderer(miniWindows[3], -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
                    }
                    break;
            }
        }

        // Rendu noir sur toutes les fenêtres ouvertes
        if (mainWindowOpen) {
            SDL_SetRenderDrawColor(mainRenderer, 0, 0, 0, 255);
            SDL_RenderClear(mainRenderer);
            SDL_RenderPresent(mainRenderer);
        } else {
            for (int i = 0; i < 4; i++) {
                if (miniWindows[i]) {
                    SDL_SetRenderDrawColor(miniRenderers[i], 0, 0, 0, 255);
                    SDL_RenderClear(miniRenderers[i]);
                    SDL_RenderPresent(miniRenderers[i]);
                }
            }
        }

        SDL_Delay(10);
    }

    // Cleanup
    if (mainRenderer) SDL_DestroyRenderer(mainRenderer);
    for (int i = 0; i < 4; i++) {
        if (miniRenderers[i]) SDL_DestroyRenderer(miniRenderers[i]);
        if (miniWindows[i]) SDL_DestroyWindow(miniWindows[i]);
    }

    SDL_Quit();
    return 0;
}
