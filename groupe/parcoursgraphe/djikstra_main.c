#include "Djikstra.h"
#include <time.h>
#define LARGEUR_FENETRE 600
#define HAUTEUR_FENETRE 600

void afficher_exploration(int **mur_connu, int **mur_reel,
                          int **visite,
                          int nbligne, int nbcol,
                          int x_start, int y_start,
                          int x_dest,  int y_dest,
                          int pos_x,   int pos_y,
                          SDL_Renderer *renderer,
                          int w, int h)
{
    int cell_w = w / nbcol;
    int cell_h = h / nbligne;

    // 1) Fond blanc
    SDL_SetRenderDrawColor(renderer, 255,255,255,255);
    SDL_RenderClear(renderer);

    // 2) Grille
    SDL_SetRenderDrawColor(renderer, 0,0,0,255);
    for(int i = 0; i <= nbligne; i++) {
        SDL_RenderDrawLine(renderer, 0, i * cell_h, w, i * cell_h);
    }
    for(int j = 0; j <= nbcol; j++) {
        SDL_RenderDrawLine(renderer, j * cell_w, 0, j * cell_w, h);
    }

    // 3) Chemin parcouru (visité) en bleu clair
    SDL_SetRenderDrawColor(renderer, 100,100,255,255);
    for(int i = 0; i < nbligne; i++) {
        for(int j = 0; j < nbcol; j++) {
            if(visite[i][j]) {
                SDL_Rect r = { j * cell_w + 1, i * cell_h + 1, cell_w - 2, cell_h - 2 };
                SDL_RenderFillRect(renderer, &r);
            }
        }
    }

    // 4) Point de départ en vert
    SDL_SetRenderDrawColor(renderer, 0,255,0,255);
    SDL_Rect rs = { y_start * cell_w + 1, x_start * cell_h + 1, cell_w - 2, cell_h - 2 };
    SDL_RenderFillRect(renderer, &rs);

    // 5) Point d'arrivée en rouge
    SDL_SetRenderDrawColor(renderer, 255,0,0,255);
    SDL_Rect rd = { y_dest * cell_w + 1, x_dest * cell_h + 1, cell_w - 2, cell_h - 2 };
    SDL_RenderFillRect(renderer, &rd);

    // 6) Indicateur de position actuelle en jaune (petit carré centré)
    SDL_SetRenderDrawColor(renderer, 255,255,0,255);
    SDL_Rect rc = { pos_y * cell_w + cell_w/4, pos_x * cell_h + cell_h/4, cell_w/2, cell_h/2 };
    SDL_RenderFillRect(renderer, &rc);

    // 7) Murs découverts en noir épais
    SDL_SetRenderDrawColor(renderer, 0,0,0,255);
    for(int i = 0; i < nbligne; i++) {
        for(int j = 0; j < nbcol; j++) {
            int x0 = j * cell_w, y0 = i * cell_h;
            if(mur_connu[i][j] & GAUCHE)
                drawline(renderer, x0, y0, x0, y0 + cell_h, 4);
            if(mur_connu[i][j] & HAUT)
                drawline(renderer, x0, y0, x0 + cell_w, y0, 4);
            if(mur_connu[i][j] & BAS)
                drawline(renderer, x0, y0 + cell_h, x0 + cell_w, y0 + cell_h, 4);
            if(mur_connu[i][j] & DROIT)
                drawline(renderer, x0 + cell_w, y0, x0 + cell_w, y0 + cell_h, 4);
        }
    }

    SDL_RenderPresent(renderer);
}

// Exploration avec suivi du chemin et affichage simplifié
void explorer_labyrinthe_destination_connue(int **mur_reel,
                                            int nbligne, int nbcol,
                                            int x_start, int y_start,
                                            int x_dest,  int y_dest,
                                            SDL_Renderer *renderer,
                                            int w, int h)
{
    int **mur_connu = malloc(nbligne * sizeof(int*));
    for(int i = 0; i < nbligne; i++) {
        mur_connu[i] = malloc(nbcol * sizeof(int));
        for(int j = 0; j < nbcol; j++)
            mur_connu[i][j] = mur_reel[i][j] & (HERBE | EAU);
    }

    int **visite = malloc(nbligne * sizeof(int*));
    for(int i = 0; i < nbligne; i++) {
        visite[i] = calloc(nbcol, sizeof(int));
    }

    int pos_x = x_start, pos_y = y_start;
    visite[pos_x][pos_y] = 1;
    int running = 1;
    SDL_Event e;

    while(running) {
        while(SDL_PollEvent(&e)) {
            if(e.type == SDL_QUIT) { running = 0; break; }
        }
        if(!running) break;

        if(pos_x == x_dest && pos_y == y_dest) {
            printf("Destination atteinte !\n");
            break;
        }

        int **dist = dijkstra(mur_connu, nbligne, nbcol, x_dest, y_dest);

        int dx[4] = { -1, 1, 0, 0 };
        int dy[4] = {  0, 0,-1, 1 };
        int murs_dir[4] = { HAUT, BAS, GAUCHE, DROIT };
        int best_d = INF, best_dir = -1, nx, ny;
        for(int d = 0; d < 4; d++) {
            int tx = pos_x + dx[d], ty = pos_y + dy[d];
            if(tx < 0 || tx >= nbligne || ty < 0 || ty >= nbcol) continue;
            if(mur_connu[pos_x][pos_y] & murs_dir[d]) continue;
            if(dist[tx][ty] < best_d) { best_d = dist[tx][ty]; best_dir = d; nx = tx; ny = ty; }
        }

        if(best_dir != -1 && (mur_reel[pos_x][pos_y] & murs_dir[best_dir])) {
            mur_connu[pos_x][pos_y] |= murs_dir[best_dir];
            int opp[4] = { BAS, HAUT, DROIT, GAUCHE };
            mur_connu[nx][ny] |= opp[best_dir];
        } else if(best_dir != -1) {
            pos_x = nx; pos_y = ny;
            visite[pos_x][pos_y] = 1;
        }

        afficher_exploration(mur_connu, mur_reel, visite,
                             nbligne, nbcol,
                             x_start, y_start,
                             x_dest,  y_dest,
                             pos_x,   pos_y,
                             renderer, w, h);

        for(int i = 0; i < nbligne; i++) free(dist[i]);
        free(dist);
        SDL_Delay(200);
    }

    for(int i = 0; i < nbligne; i++) {
        free(mur_connu[i]); free(visite[i]);
    }
    free(mur_connu); free(visite);
}

int main() {
    int nbligne = LIGNES, nbcol = COLONNES;
    graphe_aretes *g = genere_graphe_laby(nbcol, nbligne);
    Kruskal(g, &g->nb_aretes);
    genere_graphe_aretes(g);
    int **mur = Creatematrix(g, nbcol, nbligne);
    ajouterPoidsTerrain(mur, nbligne, nbcol);

    srand((unsigned int)time(NULL));
    int x_start = rand() % nbligne;
    int y_start = rand() % nbcol;
    int x_dest, y_dest;
    do { x_dest = rand() % nbligne; y_dest = rand() % nbcol; } while(x_dest == x_start && y_dest == y_start);

    if(SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "Erreur SDL_Init: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }
    SDL_Window *window = SDL_CreateWindow("Exploration Labyrinthe",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        LARGEUR_FENETRE, HAUTEUR_FENETRE, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    printf("Départ : (%d,%d)\nArrivée : (%d,%d)\n", x_start, y_start, x_dest, y_dest);
    explorer_labyrinthe_destination_connue(
        mur, nbligne, nbcol,
        x_start, y_start, x_dest, y_dest,
        renderer, LARGEUR_FENETRE, HAUTEUR_FENETRE);

    SDL_Event e; int attente = 1;
    printf("Destination atteinte ! Fermez la fenêtre SDL pour quitter.\n");
    while(attente) {
        while(SDL_PollEvent(&e)) if(e.type == SDL_QUIT) attente = 0;
        SDL_Delay(100);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    for(int i = 0; i < nbligne; i++) free(mur[i]); free(mur);
    libere_graphe_aretes(g);
    return EXIT_SUCCESS;
}

