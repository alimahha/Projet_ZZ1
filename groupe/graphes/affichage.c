#include "affichage.h"
#include "../parcoursgraphe/bfs.h"
// PASSAGE DROIT : 8, BAS : 4, HAUT : 2, GAUCHE : 1
int **Creatematrix(graphe_aretes *g, int nbcol, int nbligne)
{
    int **tab = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++)
    {
        tab[i] = malloc(nbcol * sizeof(int));
        for (int j = 0; j < nbcol; j++)
        {
            tab[i][j] = 15;
        }
    }

    for (int i = 0; i < g->nb_aretes; i++)
    {
        if (g->aretes[i].b == g->aretes[i].a + 1)
        {
            // mur vertical
            tab[g->aretes[i].a / nbcol][g->aretes[i].a % nbcol] -= 8;
            tab[g->aretes[i].b / nbcol][g->aretes[i].b % nbcol] -= 1;
        }
        else
        {
            // mur horizontal
            tab[g->aretes[i].a / nbcol][g->aretes[i].a % nbcol] -= 4;
            tab[g->aretes[i].b / nbcol][g->aretes[i].b % nbcol] -= 2;
        }
    }

    return tab;
}

void afficheMatrice(graphe_aretes *g, int nbcol, int nbligne)
{
    printf("Matrice des murs :\n");
    int **matrice = Creatematrix(g, nbcol, nbligne);
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            printf("%2d ", matrice[i][j]);
        }
        printf("\n");
    }
}

void afficheMatriceUTF8(graphe_aretes *g, int nbcol, int nbligne, int x1, int y1, int x2, int y2, int **path)
{
    int **matrice = Creatematrix(g, nbcol, nbligne);
    printf("\nAFFICHAGE AVEC CARACTERE UTF8\n");
    for (int i = 0; i < nbligne; i++)
    {
        // Ligne du haut (murs hauts)
        for (int j = 0; j < nbcol; j++)
        {
            if (j == 0 || matrice[i][j - 1] & DROIT) // si on est tout à gauche ou la case a gauche a un mur droit
            {
                if (i == 0 || matrice[i - 1][j] & BAS)
                {
                    printf("┌");
                }
                else
                {
                    printf("│");
                }
            }
            else
            {
                if (i == 0 || matrice[i - 1][j] & BAS)
                {
                    if (j == 0 || matrice[i][j - 1] & DROIT)
                    {
                        printf("┌");
                    }
                    else
                    {
                        printf("─");
                    }
                }
                else
                {
                    if (j == 0 || matrice[i][j - 1] & DROIT)
                    {
                        printf("│");
                    }
                    else
                    {
                        printf("┘");
                    }
                }
            } // Premier caractere en haut a gauche de la case

            if (matrice[i][j] & HAUT) // SI LE BIT 2 A EST A 1 ALORS ON A UN MUR HAUT
            {
                printf("───");
            }
            else
            {
                printf("   ");
            } // Second caractere en haut de la case
            if (j == nbcol - 1 || matrice[i][j + 1] & GAUCHE)
            {
                if (j == nbcol - 1 || matrice[i][j + 1] & GAUCHE) // si on est tout à gauche ou la case a gauche a un mur droit
                {
                    if (i == 0 || matrice[i - 1][j] & BAS)
                    {
                        printf("┐");
                    }
                    else
                    {
                        printf("│");
                    }
                }
            }
            else
            {
                if (i == 0 || matrice[i - 1][j] & BAS) // On regarde le coin en haut a droite de la position(i,j)
                {
                    if (j == nbcol - 1 || matrice[i][j + 1] & GAUCHE)
                    {
                        printf("┐");
                    }
                    else
                    {
                        printf("─");
                    }
                }
                else
                {
                    if (j == nbcol - 1 || matrice[i][j + 1] & GAUCHE)
                    {
                        printf("│");
                    }
                    else
                    {
                        printf("└");
                    }
                }
            }
        } // Troisième caractère en haut a droite de la case
        printf("\n");

        // Ligne du milieu (mur gauche, espace, mur droit)
        for (int j = 0; j < nbcol; j++)
        {
            if (matrice[i][j] & GAUCHE) // SI LE BIT DE POIDS FAIBLE EST A EST A 1 ALORS ON A UN GAUCHE
            {
                printf("│");
            }
            else
            {
                printf(" ");
            } // caractere au milieu a gauche

            if (i == x1 && j == y1)
            {
                printf(" d "); // caractere au milieu
            }
            else if (i == x2 && j == y2)
            {
                printf(" s ");
            }
            else if (path[i][j] != -1)
            {
                printf(" . ");
            }
            else
            {
                printf("   ");
            }
            if (matrice[i][j] & DROIT)
            {
                printf("│");
            }
            else
            {
                printf(" ");
            } // caractere au milieu a droite
        }
        printf("\n");

        // Ligne du bas (murs bas)
        for (int j = 0; j < nbcol; j++)
        {
            if (j == 0 || matrice[i][j - 1] & DROIT) // si on est tout à gauche ou la case a gauche a un mur droit
            {
                if (i == nbligne - 1 || matrice[i + 1][j] & HAUT)
                {
                    printf("└");
                }
                else
                {
                    printf("│");
                }
            }
            else
            {
                if (i == nbligne - 1 || matrice[i + 1][j] & HAUT)
                {
                    if (j == 0 || matrice[i][j - 1] & DROIT)
                    {
                        printf("└");
                    }
                    else
                    {
                        printf("─");
                    }
                }
                else
                {
                    if (j == 0 || matrice[i][j - 1] & DROIT)
                    {
                        printf("│");
                    }
                    else
                    {
                        printf("┐");
                    }
                }
            } // caractere en bas a gauche
            if (matrice[i][j] & BAS)
            {
                printf("───");
            }
            else
            {
                printf("   ");
            } // caractere en bas au milieu
            if (j == nbcol - 1 || matrice[i][j + 1] & GAUCHE)
            {
                if (i == nbligne - 1 || matrice[i + 1][j] & HAUT)
                {
                    printf("┘");
                }
                else
                {
                    printf("│");
                }
            }
            else
            {
                if (i == nbligne - 1 || matrice[i + 1][j] & HAUT) // On regarde le coin en bas a gauche de la position(i,j)
                {
                    if (j == nbcol - 1 || matrice[i][j + 1] & GAUCHE)
                    {
                        printf("┘");
                    }
                    else
                    {
                        printf("─");
                    }
                }
                else
                {
                    if (j == nbcol - 1 || matrice[i][j + 1] & GAUCHE)
                    {
                        printf("│");
                    }
                    else
                    {
                        printf("┌");
                    }
                }
            } // caractere en bas a droite
        }

        printf("\n");
    }
}

void deplacementsUTF8(graphe_aretes *g, int nbcol, int nbligne)
{
    int **matrice = Creatematrix(g, nbcol, nbligne);

    int a = 0; // ligne du joueur
    int b = 0; // colonne du joueur
    int **path = getpath(matrice, nbligne, nbcol, a, b, a, b);
    // Affiche la position initiale
    afficheMatriceUTF8(g, nbcol, nbligne, a, b, a, b, path);

    while (1)
    {
        int c = fgetc(stdin);
        if (c == EOF)
            break;

        char ch = (char)c;

        int moved = 0;

        if (ch == 'b')
        { // Sortie
            printf("Sortie de la boucle.\n");
            break;
        }
        else if (ch == 'z')
        { // haut
            if (a > 0 && !(matrice[a][b] & HAUT))
            {
                a--;
                moved = 1;
            }
        }
        else if (ch == 's')
        { // bas
            if (a < nbligne - 1 && !(matrice[a][b] & BAS))
            {
                a++;
                moved = 1;
            }
        }
        else if (ch == 'q')
        { // gauche (attention: 'q' est aussi sortie, ici à changer si besoin)
            if (b > 0 && !(matrice[a][b] & GAUCHE))
            {
                b--;
                moved = 1;
            }
        }
        else if (ch == 'd')
        { // droite
            if (b < nbcol - 1 && !(matrice[a][b] & DROIT))
            {
                b++;
                moved = 1;
            }
        }

        if (moved)
        {
            afficheMatriceUTF8(g, nbcol, nbligne, a, b, a, b, path);
        }
    }

    for (int i = 0; i < nbligne; i++)
    {
        free(matrice[i]);
    }
    free(matrice);
}

SDL_Rect *getrect()
{
    SDL_Rect *r;
    r = malloc(50 * sizeof(SDL_Rect));
    r[0] = (SDL_Rect){34, 136, 16, 16}; // sans wall
    r[1] = (SDL_Rect){17, 136, 16, 16}; // mur gauche avec pilar
    r[2] = (SDL_Rect){34, 119, 16, 16}; // mur haut avec pilar
    r[3] = (SDL_Rect){17, 119, 16, 16}; // virage en Γ avec pilar
    r[4] = (SDL_Rect){34, 153, 16, 16}; // mur bas avec pilar
    r[5] = (SDL_Rect){17, 153, 16, 16}; // virage en L avec pilar
    r[6] = (SDL_Rect){34, 102, 16, 16};
    r[7] = (SDL_Rect){17, 102, 16, 16};
    r[8] = (SDL_Rect){51, 136, 16, 16}; // mur droit avec pilar
    r[9] = (SDL_Rect){0, 136, 16, 16};
    r[10] = (SDL_Rect){51, 119, 16, 16}; // virage ┐ avec pilar
    r[11] = (SDL_Rect){0, 119, 16, 16};
    r[12] = (SDL_Rect){51, 153, 16, 16}; // virage ┘ avec pilar
    r[13] = (SDL_Rect){0, 153, 16, 16};
    r[14] = (SDL_Rect){51, 102, 16, 16};
    r[15] = (SDL_Rect){0, 102, 16, 16}; // full wall

    r[16] = (SDL_Rect){68, 102, 16, 16}; // virage L sans pilar
    r[17] = (SDL_Rect){68, 119, 16, 16}; // virage en Γ sans pilar
    r[18] = (SDL_Rect){68, 136, 16, 16}; // virage en ┐ sans pilar
    r[19] = (SDL_Rect){68, 153, 16, 16}; // virage en ┘ sans pilar

    r[20] = (SDL_Rect){85, 119, 16, 16}; // mur haut sans pilar
    r[21] = (SDL_Rect){85, 136, 16, 16}; // mur haut avec pilar en bas a droite
    r[22] = (SDL_Rect){85, 153, 16, 16}; // mur haut avec pilar en bas a gauche

    r[23] = (SDL_Rect){102, 119, 16, 16}; // mur bas sans pilar
    r[24] = (SDL_Rect){102, 136, 16, 16}; // mur bas avec pilar en haut a droite
    r[25] = (SDL_Rect){102, 153, 16, 16}; // mur bas avec pilar en haut a gauche

    r[26] = (SDL_Rect){119, 119, 16, 16}; // mur droit sans pilar
    r[28] = (SDL_Rect){119, 136, 16, 16}; // mur droit avec pilar en bas a gauche
    r[27] = (SDL_Rect){119, 153, 16, 16}; // mur droit avec pilar en haut a gauche

    r[29] = (SDL_Rect){136, 119, 16, 16}; // mur gauche sans pilar
    r[30] = (SDL_Rect){136, 136, 16, 16}; // mur gauche avec pilar en bas a droite
    r[31] = (SDL_Rect){136, 153, 16, 16}; // mur gauche avec pilar en haut a droite
    
    r[32]=(SDL_Rect){221, 153, 16, 16}; //ouvert sans pilar
    return r;
}

int choose(int **matrix, int nbcol, int nbligne, int i, int j)
{
    switch (matrix[i][j])
    {
    case 5:
        if (!(matrix[i - 1][j + 1] & GAUCHE || matrix[i - 1][j + 1] & BAS))
        {
            // virage en L
            return 16;
        }
        break;

    case 3:
        if (!(matrix[i + 1][j + 1] & GAUCHE || matrix[i + 1][j + 1] & HAUT))
        {
            // virage en Γ
            return 17;
        }
        break;

    case 10:
        if (!(matrix[i + 1][j - 1] & DROIT || matrix[i + 1][j - 1] & HAUT))
        {
            // virage en ┐
            return 18;
        }
        break;

    case 12:
        if (!(matrix[i - 1][j - 1] & DROIT || matrix[i - 1][j - 1] & BAS))
        {
            // virage en ┘
            return 19;
        }
        break;

    case 2:
        // mur haut
        if (!(matrix[i + 1][j - 1] & DROIT || matrix[i + 1][j - 1] & HAUT))
        {
            if (!(matrix[i + 1][j + 1] & GAUCHE || matrix[i + 1][j + 1] & HAUT))
            {
                return 20;
            }
            else
            {
                return 21;
            }
        }
        else if (!(matrix[i + 1][j + 1] & GAUCHE || matrix[i + 1][j + 1] & HAUT))
        {
            return 22;
        }
    case 4:
        // mur bas
        if (!(matrix[i - 1][j - 1] & DROIT || matrix[i - 1][j - 1] & BAS))
        {
            if (!(matrix[i - 1][j + 1] & GAUCHE || matrix[i - 1][j + 1] & BAS))
            {
                return 23;
            }
            else
            {
                return 24;
            }
        }
        else if (!(matrix[i - 1][j + 1] & GAUCHE || matrix[i - 1][j + 1] & BAS))
        {
            return 25;
        }

    case 8:
        if (!(matrix[i - 1][j - 1] & DROIT || matrix[i - 1][j - 1] & BAS))
        {
            if (!(matrix[i + 1][j - 1] & DROIT || matrix[i + 1][j - 1] & HAUT))
            {
                return 26;
            }
            else
            {
                return 27;
            }
        }
        else if (!(matrix[i + 1][j - 1] & DROIT || matrix[i + 1][j - 1] & HAUT))
        {
            return 28;
        }
    case 1:
        if (!(matrix[i - 1][j + 1] & GAUCHE || matrix[i - 1][j + 1] & BAS))
        {
            if (!(matrix[i + 1][j + 1] & GAUCHE || matrix[i + 1][j + 1] & HAUT))
            {
                return 29;
            }
            else
            {
                return 30;
            }
        }
        else if (!(matrix[i + 1][j + 1] & GAUCHE || matrix[i + 1][j + 1] & HAUT))
        {
            return 31;
        }
    case 0:
        if (!(matrix[i - 1][j - 1] & DROIT || matrix[i - 1][j - 1] & BAS))
        {
            if (!(matrix[i - 1][j + 1] & GAUCHE || matrix[i - 1][j + 1] & BAS))
            {
                if (!(matrix[i + 1][j - 1] & DROIT || matrix[i + 1][j - 1] & HAUT))
                {
                    if (!(matrix[i + 1][j + 1] & GAUCHE || matrix[i + 1][j + 1] & HAUT))
                    {
                        return 32;
                    }
                }
            }
        }
    }
    return matrix[i][j];
}

SDL_Renderer *afficheSDL(graphe_aretes *g, int nbcol, int nbligne, SDL_Renderer *renderer, int w, int h, int car_x, int car_y, int offset[2], SDL_Texture *current_car)
{
    int **tab = Creatematrix(g, nbcol, nbligne);
    SDL_Texture *map = IMG_LoadTexture(renderer, "tilemap.png");
    SDL_Rect *tabrect = getrect();
    int tile_width = w / nbcol;
    int tile_height = h / nbligne;

    // Clear le renderer
    SDL_RenderClear(renderer);

    // Dessin du labyrinthe (tiles)
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            SDL_Rect dest = {
                .x = j * tile_width,
                .y = i * tile_height,
                .w = tile_width,
                .h = tile_height};
            int k = choose(tab, nbcol, nbligne, i, j);
            SDL_RenderCopy(renderer, map, &tabrect[k], &dest);
        }
    }

    // Taille et position de la voiture
    float scale = 0.1f;
    int tex_w, tex_h;
    SDL_QueryTexture(current_car, NULL, NULL, &tex_w, &tex_h);
    int car_w = (int)(tex_w * scale);
    int car_h = (int)(tex_h * scale);

    // Appliquer les offsets ici :
    int car_x_pos = car_x * tile_width + (tile_width - car_w) / 2 + offset[1];
    int car_y_pos = car_y * tile_height + (tile_height - car_h) / 2 - offset[0];

    SDL_Rect car_rect = {
        .x = car_x_pos,
        .y = car_y_pos,
        .w = car_w,
        .h = car_h};

    SDL_RenderCopy(renderer, current_car, NULL, &car_rect);
    SDL_RenderPresent(renderer);

    // Libérations
    for (int i = 0; i < nbligne; i++)
        free(tab[i]);
    free(tab);
    free(tabrect);
    SDL_DestroyTexture(map);

    return renderer;
}

void drawline(SDL_Renderer *renderer, int x1, int y1, int x2, int y2, int thickness)
{
    if (x1 == x2) // ligne verticale
    {
        SDL_Rect rect = {x1 - thickness / 2, y1, thickness, y2 - y1};
        if (rect.h < 0)
        {
            rect.y += rect.h;
            rect.h = -rect.h;
        }
        SDL_RenderFillRect(renderer, &rect);
    }
    else if (y1 == y2) // ligne horizontale
    {
        SDL_Rect rect = {x1, y1 - thickness / 2, x2 - x1, thickness};
        if (rect.w < 0)
        {
            rect.x += rect.w;
            rect.w = -rect.w;
        }
        SDL_RenderFillRect(renderer, &rect);
    }
}

SDL_Renderer *affichedroite(int **tab, int **dist, int nbcol, int nbligne, SDL_Renderer *renderer, int w, int h)
{
    int cell_width = w / nbcol;
    int cell_height = h / nbligne;
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // fond blanc
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // lignes noires

    int vmax = 1;
    for (int i = 0; i < nbligne; i++)
        for (int j = 0; j < nbcol; j++)
            if (dist[i][j] > vmax)
                vmax = dist[i][j];

    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            if (dist[i][j] != -1)
            {
                float ratio = (float)dist[i][j] / vmax;

                SDL_Rect rect = {j * cell_width, i * cell_height, cell_width, cell_height};
                SDL_SetRenderDrawColor(renderer, (Uint8)(255 * (1 - ratio)), 0, (Uint8)(255 * ratio), 255);
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // lignes noires
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            int x = j * cell_width;
            int y = i * cell_height;

            if (tab[i][j] & GAUCHE)
            {
                drawline(renderer, x, y, x, y + cell_height, 3);
            }
            if (tab[i][j] & HAUT)
            {
                drawline(renderer, x, y, x + cell_width, y, 3);
            }
            if (tab[i][j] & BAS)
            {
                drawline(renderer, x, y + cell_height, x + cell_width, y + cell_height, 3);
            }
            if (tab[i][j] & DROIT)
            {
                drawline(renderer, x + cell_width, y, x + cell_width, y + cell_height, 3);
            }
        }
    }
    return renderer;
}

void ajouterPoidsTerrain(int **mur, int nbligne, int nbcol)
{
    srand(time(NULL)); // Initialise le générateur aléatoire (une fois par exécution)

    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            int r = rand() % 100; // Tire un nombre aléatoire entre 0 et 99

            if (r < 60)
            {
                // 60 % des cases : ROUTE (pas besoin d’ajouter car ROUTE = 0)
            }
            else if (r < 90)
            {
                // 30 % des cases : ajouter le terrain HERBE (bit 16)
                mur[i][j] |= HERBE;
            }
            else
            {
                // 10 % des cases : ajouter le terrain EAU (bit 32)
                mur[i][j] |= EAU;
            }
        }
    }
}

SDL_Renderer *affichedroiteDijkstra(graphe_aretes *g, int nbcol, int nbligne, SDL_Renderer *renderer, int w, int h,
                                    int startx, int starty, int endx, int endy, int **path)
{
    int **tab = Creatematrix(g, nbcol, nbligne);
    int cell_width = w / nbcol;
    int cell_height = h / nbligne;

    // Efface avec fond rouge
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // fond rouge
    SDL_RenderClear(renderer);

    // Dessin des cases
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            SDL_Rect rect = {j * cell_width, i * cell_height, cell_width, cell_height};

            if ((i == startx && j == starty) || (i == endx && j == endy))
            {
                SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // ✅ Départ ou arrivée : bleu
            }
            else if (path != NULL && path[i][j] != -1)
            {
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // ✅ Chemin : noir
            }
            else
            {
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // ✅ Fond : rouge
            }

            SDL_RenderFillRect(renderer, &rect);
        }
    }

    // Dessin des murs en blanc
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // ✅ Murs : blanc
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            int x = j * cell_width;
            int y = i * cell_height;

            if (tab[i][j] & GAUCHE)
                drawline(renderer, x, y, x, y + cell_height, 3);
            if (tab[i][j] & HAUT)
                drawline(renderer, x, y, x + cell_width, y, 3);
            if (tab[i][j] & BAS)
                drawline(renderer, x, y + cell_width, x + cell_width, y + cell_height, 3);
            if (tab[i][j] & DROIT)
                drawline(renderer, x + cell_width, y, x + cell_width, y + cell_height, 3);
        }
    }

    SDL_RenderPresent(renderer);

    // Libérations
    for (int i = 0; i < nbligne; i++)
    {
        free(tab[i]);
    }
    free(tab);

    return renderer;
}