#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Fonction pour quitter proprement la SDL en cas d'erreur
void end_sdl(char ok, const char *msg, SDL_Window *window, SDL_Renderer *renderer) {
    char msg_formated[255];
    int l;

    if (!ok) {
        strncpy(msg_formated, msg, 250);
        l = strlen(msg_formated);
        strcpy(msg_formated + l, " : %s\n");
        SDL_Log(msg_formated, SDL_GetError());
    }

    if (renderer != NULL){
        SDL_DestroyRenderer(renderer);
        renderer = NULL;
    }
    if (window != NULL){
        SDL_DestroyWindow(window);
        window=NULL;
    }

    SDL_Quit();
    if (!ok){
        exit(EXIT_FAILURE);
    }
}

// Fonction permettant de tracer un cercle
void draw_circle(SDL_Renderer *renderer, int x, int y, int radius) {
    // On parcourt un carré englobant le cercle
    for (int dx = -radius; dx <= radius; dx++) {
        for (int dy = -radius; dy <= radius; dy++) {
            if ((dx * dx + dy * dy) <= (radius * radius)) { // On vérifie que la distance au centre est bien inférieure au rayon au carré
                SDL_RenderDrawPoint(renderer, x + dx, y + dy);
            }
        }
    }
}

// Fonction permettant de faire réapparaître la balle après qu'elle soit sortie de l'écran
void reset_ball(SDL_Rect *ball, int win_width, int win_height, int *move_speed_x, int *move_speed_y) {
    // On la replace au milieu en la centrant
    ball->x = win_width / 2 - ball->w / 2;
    ball->y = win_height / 2 - ball->h / 2;
    // On réinitialise sa vitesse en veillant à conserver le sens dans lequel elle allait avant disparition
    *move_speed_x = (*move_speed_x > 0) ? 5 : -5;
    *move_speed_y = (*move_speed_y > 0) ? 5 : -5;
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_DisplayMode screen;
    int backgroundBlack = 1; // Booléen qui va permettre d'alterner la couleur du fond
    int paddleWhite = 1;     // Booléen qui va permettre d'alterner la couleur des paddles

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
        end_sdl(0, "ERROR SDL INIT", window, renderer);

    SDL_GetCurrentDisplayMode(0, &screen);
    int win_width = screen.w * 0.66;
    int win_height = screen.h * 0.66;

    window = SDL_CreateWindow("Pong",
                              SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              win_width, win_height, SDL_WINDOW_OPENGL);
    if (window == NULL)
        end_sdl(0, "ERROR WINDOW CREATION", window, renderer);

    renderer = SDL_CreateRenderer(window, -1,
                                  SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (renderer == NULL)
        end_sdl(0, "ERROR RENDERER CREATION", window, renderer);

    // Balle
    SDL_Rect ball = {win_width / 2 - 15, win_height / 2 - 15, 30, 30}; // Utilisation d'un rectangle pour faciliter la gestion
    int move_speed_x = 5, move_speed_y = 5;

    // Paddles (raquettes)
    SDL_Rect left_paddle = {50, win_height / 2 - 60, 20, 120};
    SDL_Rect right_paddle = {win_width - 70, win_height / 2 - 60, 20, 120};
    int paddle_speed = 8;

    // Limites tailles paddles
    int min_paddle_height = 20;
    int max_paddle_height = win_height / 2;

    // Vies
    int lives = 3;
    SDL_Rect life_icons[3]; // On utilise un tableau de rectangles qui va stocker les 3 vies
    int spacing = 10;
    for (int i = 0; i < 3; i++) {
        life_icons[i].w = 15;
        life_icons[i].h = 15;
        life_icons[i].x = win_width / 2 - 25 + i * (life_icons[i].w + spacing); // Centrage des coordonnées des vies
        life_icons[i].y = 10;
    }

    Uint8 r = 255, g = 0, b = 0; // Variables permettant de gérer la couleur de la balle
    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;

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
                    }
                    break;

                case SDL_MOUSEWHEEL:
                    // Gestion redimensionnement paddles avec la molette
                    if (event.wheel.y > 0) {
                        // Augmente la hauteur des paddles sans dépasser max_paddle_height
                        left_paddle.h = SDL_min(left_paddle.h + 5, max_paddle_height);
                        right_paddle.h = SDL_min(right_paddle.h + 5, max_paddle_height);
                    } else if (event.wheel.y < 0) {
                        // Diminue la hauteur sans descendre en dessous du min
                        left_paddle.h = SDL_max(left_paddle.h - 5, min_paddle_height);
                        right_paddle.h = SDL_max(right_paddle.h - 5, min_paddle_height);
                    }

                    // On ajuste la position y pour que le paddle ne dépasse pas en bas après changement de taille
                    if (left_paddle.y + left_paddle.h > win_height){
                        left_paddle.y = win_height - left_paddle.h;
                    }if (right_paddle.y + right_paddle.h > win_height){
                        right_paddle.y = win_height - right_paddle.h;
                    }
                    break;

                default:
                    break;
            }
        }

        // Contrôles des paddles (utilisation de GetKeyboardState pour résoudre le problème de fluidité)
        const Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_W] && left_paddle.y > 0){
            left_paddle.y -= paddle_speed;
        }if (state[SDL_SCANCODE_S] && left_paddle.y + left_paddle.h < win_height){
            left_paddle.y += paddle_speed;
        }if (state[SDL_SCANCODE_UP] && right_paddle.y > 0){
            right_paddle.y -= paddle_speed;
        }if (state[SDL_SCANCODE_DOWN] && right_paddle.y + right_paddle.h < win_height){
            right_paddle.y += paddle_speed;
        }

        // Déplacement de la balle
        ball.x += move_speed_x;
        ball.y += move_speed_y;

        // Rebond haut/bas
        if (ball.y <= 0 || ball.y + ball.h >= win_height){
            move_speed_y = -move_speed_y;
        }

        // Rebond paddles
        if (SDL_HasIntersection(&ball, &left_paddle) || SDL_HasIntersection(&ball, &right_paddle)){
            move_speed_x = -move_speed_x;

            // Augmenter légèrement la vitesse en conservant le signe donc la direction
            if (move_speed_x > 0){
                move_speed_x += 1;
            }
            else{
                move_speed_x -= 1;
            }

            if (move_speed_y > 0){
                move_speed_y += 1;
            }
            else{
                move_speed_y -= 1;
            }

            backgroundBlack = !backgroundBlack;
            paddleWhite = !paddleWhite;
        }

        // Collision avec bordures gauche/droite (perte de vie)
        if (ball.x <= 0 || ball.x + ball.w >= win_width) {
            lives--;
            if (lives <= 0){
                program_on = SDL_FALSE;
            }else{
                reset_ball(&ball, win_width, win_height, &move_speed_x, &move_speed_y);
            }
        }

        // Cycle de couleurs arc-en-ciel (on augmente d'abord la composante G, puis on réduit R, puis on augmente B, etc)
        if (r == 255 && g < 255 && b == 0) {
            g += 5;
        }else if (g == 255 && r > 0 && b == 0) {
            r -= 5;
        }else if (g == 255 && b < 255 && r == 0) {
        b += 5;
        }else if (b == 255 && g > 0 && r == 0) {
            g -= 5;
        }else if (b == 255 && r < 255 && g == 0) {
            r += 5;
        }else if (r == 255 && b > 0 && g == 0) {
            b -= 5;
        }


        // Affichage du fond avec gestion de l'alternance de couleur
        if (backgroundBlack) {
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);      // fond noir
        } else {
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // fond blanc
        }
        SDL_RenderClear(renderer);

        // Affichage de la balle en utilisant les composantes r,g,b calculées précédemment pour donner un effet multicolore
        SDL_SetRenderDrawColor(renderer, r, g, b, 255);
        draw_circle(renderer, ball.x + ball.w / 2, ball.y + ball.h / 2, ball.w / 2);

        // Affichage des paddle avec alternance de couleur en opposition avec le fond
        if (paddleWhite){
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        }
        else{
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        }
        SDL_RenderFillRect(renderer, &left_paddle);
        SDL_RenderFillRect(renderer, &right_paddle);

        // Affichage des vies restantes
        for (int i = 0; i < lives; i++) {
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            SDL_RenderFillRect(renderer, &life_icons[i]);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Délai assez court pour rendu fluide
    }

    end_sdl(1, "Normal ending", window, renderer);
    return EXIT_SUCCESS;
}
