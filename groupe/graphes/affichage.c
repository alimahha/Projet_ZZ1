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

int ispilar(int **mur, int i, int j, int which)
{ // on verifie si on affiche " " ou un coin selon si c'est un pilar ou non
    switch (which)
    {
    case 0: // cas ou on doit print un ┌ en bas a droite d'une case
        return !(mur[i][j + 1] & BAS) && !(mur[i + 1][j] & DROIT);
        break;
    case 1: // cas ou on doit print un ┐ en bas a gauche d'une case
        return !(mur[i][j - 1] & BAS) && !(mur[i + 1][j] & GAUCHE);
        break;
    case 2: // cas ou on doit print un ┘ en haut a gauche d'une case
        return !(mur[i][j - 1] & HAUT) && !(mur[i - 1][j] & GAUCHE);
        break;
    case 3:
        return !(mur[i][j + 1] & HAUT) && !(mur[i - 1][j] & DROIT);
        break;
    }
    return 0;
}

void afficheMatriceUTF8(int **matrice, int nbcol, int nbligne, int playerx, int playery,int botx1,int boty1,int botx2,int boty2,int bankx1,int banky1,int bankx2,int banky2,int basex1,int basey1,int basex2,int basey2)
{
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
                        if (ispilar(matrice, i, j, 2))
                        {
                            printf(" ");
                        }
                        else
                        {
                            printf("┘");
                        }
                    }
                }
            } // Premier caractere en haut a gauche de la case

            if (matrice[i][j] & HAUT || i == 0) // SI LE BIT 2 A EST A 1 ALORS ON A UN MUR HAUT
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
                        if (ispilar(matrice, i, j, 3))
                        {
                            printf(" ");
                        }
                        else
                        {
                            printf("└");
                        }
                    }
                }
            }
        } // Troisième caractère en haut a droite de la case
        printf("\n");

        // Ligne du milieu (mur gauche, espace, mur droit)
        for (int j = 0; j < nbcol; j++)
        {
            if (matrice[i][j] & GAUCHE || j == 0) // SI LE BIT DE POIDS FAIBLE EST A EST A 1 ALORS ON A UN GAUCHE
            {
                printf("│");
            }
            else
            {
                printf(" ");
            } // caractere au milieu a gauche
            if ((i==bankx1 && j==banky1 )|| (i==bankx2 && j==banky2)){
                printf("🏦");// banque
            }else if ((i==basex1 && j==basey1 )|| (i==basex2 && j==basey2)){
                printf("🏠"); //base
            }
            else if (matrice[i][j] >= 16)
            {
                if (matrice[i][j] & HERBE)
                    printf("🍀");
                else
                    printf("💧");
            }
            else
            {
                printf(" ");
            }
            if (playerx == i && playery == j)
            {

                printf("o"); // caractere au milieu ou il y a la voiture du joueur
            }
            else if ((i==botx1 && j==boty1 )|| (i==botx2 && j==boty2))
            {
                printf("v");
            }
            else
            {
                printf(" ");
            }
            if ((matrice[i][j] & HERBE) || (matrice[i][j] & EAU) || (i==basex1 && j==basey1 )|| (i==basex2 && j==basey2) || (i==bankx1 && j==banky1 )|| (i==bankx2 && j==banky2))
            {
            }
            else
            {
                printf(" ");
            }

            if (matrice[i][j] & DROIT || j == nbcol - 1)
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
                        if (ispilar(matrice, i, j, 1))
                        {
                            printf(" ");
                        }
                        else
                        {
                            printf("┐");
                        }
                    }
                }
            } // caractere en bas a gauche
            if (matrice[i][j] & BAS || i == nbligne - 1)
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
                        if (ispilar(matrice, i, j, 0))
                        {
                            printf(" ");
                        }
                        else
                        {
                            printf("┌");
                        }
                    }
                }
            } // caractere en bas a droite
        }

        printf("\n");
    }
}

SDL_Rect *getrect()
{
    SDL_Rect *r;
    r = malloc(49 * sizeof(SDL_Rect));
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

    r[32] = (SDL_Rect){221, 153, 16, 16}; // ouvert sans pilar
    r[33] = (SDL_Rect){204, 136, 16, 16}; // pilar en haut a gauche
    r[34] = (SDL_Rect){204, 153, 16, 16}; // pilar en haut a droite
    r[35] = (SDL_Rect){221, 136, 16, 16}; // pilar en bas a gauche
    r[36] = (SDL_Rect){221, 119, 16, 16}; // pilar en bas a droite

    r[37] = (SDL_Rect){187, 119, 16, 16}; // pilar hautgauche et hautdroite
    r[38] = (SDL_Rect){187, 136, 16, 16}; // pilar hautgauche et basgauche
    r[39] = (SDL_Rect){187, 153, 16, 16}; // pilar hautgauche basdroit
    r[40] = (SDL_Rect){170, 153, 16, 16}; // pilar hautdroit et basdroit
    r[41] = (SDL_Rect){204, 119, 16, 16}; // pilar hautdroit et basgauche
    r[42] = (SDL_Rect){170, 136, 16, 16}; // pilar basgauche et basdroit

    r[43] = (SDL_Rect){153, 119, 16, 16}; // pilar partout sauf hautgauche
    r[44] = (SDL_Rect){153, 136, 16, 16}; // pilar partout sauf hautdroit
    r[45] = (SDL_Rect){153, 153, 16, 16}; // pilar partout sauf basdroit
    r[46] = (SDL_Rect){170, 119, 16, 16}; // pilar partout sauf basgauche

    r[47] = (SDL_Rect){0, 0, 60, 60};  // herbe
    r[48] = (SDL_Rect){85, 52, 32, 32}; // eau
    return r;
}

// Définitions des directions (à placer en haut du fichier ou dans un header)

int choose(int **matrix, int nbcol, int nbligne, int i, int j)
{
    int val = (matrix[i][j] & 15) & 31;
    // Vérification des limites pour éviter les accès hors tableau
    int has_pilar_hg = 0, has_pilar_hd = 0, has_pilar_bg = 0, has_pilar_bd = 0;

    // Pilar haut-gauche : vérifier case diagonale haut-gauche
    if (i > 0 && j > 0)
    {
        has_pilar_hg = (matrix[i - 1][j - 1] & BAS) || (matrix[i - 1][j - 1] & DROIT);
    }

    // Pilar haut-droite : vérifier case diagonale haut-droite
    if (i > 0 && j < nbcol - 1)
    {
        has_pilar_hd = (matrix[i - 1][j + 1] & BAS) || (matrix[i - 1][j + 1] & GAUCHE);
    }

    // Pilar bas-gauche : vérifier case diagonale bas-gauche
    if (i < nbligne - 1 && j > 0)
    {
        has_pilar_bg = (matrix[i + 1][j - 1] & HAUT) || (matrix[i + 1][j - 1] & DROIT);
    }

    // Pilar bas-droite : vérifier case diagonale bas-droite
    if (i < nbligne - 1 && j < nbcol - 1)
    {
        has_pilar_bd = (matrix[i + 1][j + 1] & HAUT) || (matrix[i + 1][j + 1] & GAUCHE);
    }

    // Traitement selon la valeur de la case actuelle
    switch (val) // regarder que les 4 premier bits
    {
    case 5: // virage haut-gauche
        if (!has_pilar_hd)
        {
            return 16; // virage en L sans pilar
        }
        return 5; // virage en L avec pilar

    case 3: // virage haut-droite
        if (!has_pilar_bd)
        {
            return 17; // virage en Γ sans pilar
        }
        return 3; // virage en Γ avec pilar

    case 10: // virage bas-gauche
        if (!has_pilar_bg)
        {
            return 18; // virage en ┐ sans pilar
        }
        return 10; // virage en ┐ avec pilar

    case 12: // virage bas-droite
        if (!has_pilar_hg)
        {
            return 19; // virage en ┘ sans pilar
        }
        return 12; // virage en ┘ avec pilar

    case 2: // mur haut
        if (!has_pilar_bg && !has_pilar_bd)
        {
            return 20; // mur haut sans pilar
        }
        else if (!has_pilar_bg && has_pilar_bd)
        {
            return 21; // mur haut avec pilar en bas à droite
        }
        else if (has_pilar_bg && !has_pilar_bd)
        {
            return 22; // mur haut avec pilar en bas à gauche
        }
        return 2; // mur haut avec pilar

    case 4: // mur bas
        if (!has_pilar_hg && !has_pilar_hd)
        {
            return 23; // mur bas sans pilar
        }
        else if (!has_pilar_hg && has_pilar_hd)
        {
            return 24; // mur bas avec pilar en haut à droite
        }
        else if (has_pilar_hg && !has_pilar_hd)
        {
            return 25; // mur bas avec pilar en haut à gauche
        }
        return 4; // mur bas avec pilar

    case 8: // mur droit
        if (!has_pilar_hg && !has_pilar_bg)
        {
            return 26; // mur droit sans pilar
        }
        else if (!has_pilar_hg && has_pilar_bg)
        {
            return 27; // mur droit avec pilar en haut à gauche
        }
        else if (has_pilar_hg && !has_pilar_bg)
        {
            return 28; // mur droit avec pilar en bas à gauche
        }
        return 8; // mur droit avec pilar

    case 1: // mur gauche
        if (!has_pilar_hd && !has_pilar_bd)
        {
            return 29; // mur gauche sans pilar
        }
        else if (!has_pilar_hd && has_pilar_bd)
        {
            return 30; // mur gauche avec pilar en bas à droite
        }
        else if (has_pilar_hd && !has_pilar_bd)
        {
            return 31; // mur gauche avec pilar en haut à droite
        }
        return 1; // mur gauche avec pilar

    case 0: // case ouverte
        // Compter les pilars
        int nb_pilars = has_pilar_hg + has_pilar_hd + has_pilar_bg + has_pilar_bd;

        if (nb_pilars == 0)
        {
            return 32; // ouvert sans pilar
        }
        else if (nb_pilars == 1)
        {
            if (has_pilar_hg)
                return 33; // pilar en haut à gauche
            if (has_pilar_hd)
                return 34; // pilar en haut à droite
            if (has_pilar_bg)
                return 35; // pilar en bas à gauche
            if (has_pilar_bd)
                return 36; // pilar en bas à droite
        }
        else if (nb_pilars == 2)
        {
            if (has_pilar_hg && has_pilar_hd)
                return 37; // pilar haut gauche et haut droite
            if (has_pilar_hg && has_pilar_bg)
                return 38; // pilar haut gauche et bas gauche
            if (has_pilar_hg && has_pilar_bd)
                return 39; // pilar haut gauche et bas droite
            if (has_pilar_hd && has_pilar_bd)
                return 40; // pilar haut droite et bas droite
            if (has_pilar_hd && has_pilar_bg)
                return 41; // pilar haut droite et bas gauche
            if (has_pilar_bg && has_pilar_bd)
                return 42; // pilar bas gauche et bas droite
        }
        else if (nb_pilars == 3)
        {
            if (!has_pilar_hg)
                return 43; // pilar partout sauf haut gauche
            if (!has_pilar_hd)
                return 44; // pilar partout sauf haut droite
            if (!has_pilar_bg)
                return 46; // pilar partout sauf bas gauche
            if (!has_pilar_bd)
                return 45; // pilar partout sauf bas droite
        }
        break;

    case 6: // mur haut + mur bas
        if (!has_pilar_hd && !has_pilar_bd && !has_pilar_hg && !has_pilar_bg)
        {
            return 6; // ligne verticale sans pilar
        }
        break;
    case 9:
        if (!has_pilar_hd && !has_pilar_bd && !has_pilar_hg && !has_pilar_bg)
        {
            return 9;
        }
        break;
    default:
        // Pour les autres combinaisons de murs, utiliser la valeur par défaut
        return val;
    }

    // Cas par défaut
    return val;
}

void affichemat(int **matrice, int nbligne, int nbcol)
{
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            printf("%3d ", matrice[i][j]); // formaté pour aligner
        }
        printf("\n");
    }
}
SDL_Renderer *affichecar(int nbcol, int nbligne, SDL_Renderer *renderer, int w, int h, int car_x, int car_y, int offset[2], SDL_Texture *current_car)
{
    // Taille et position de la voiture
    float scale = 0.001 * w / nbcol + h / nbligne * 0.001;
    int tex_w, tex_h;
    int tile_width = w / nbcol;
    int tile_height = h / nbligne;
    SDL_QueryTexture(current_car, NULL, NULL, &tex_w, &tex_h);
    int car_w = (int)(tex_w * scale);
    int car_h = (int)(tex_h * scale);

    // Appliquer les offsets ici :
    int car_x_pos = car_x * tile_width + (tile_width - car_w) / 2 + offset[1];
    int car_y_pos = car_y * tile_height + (tile_height - car_h) / 2 + offset[0];

    SDL_Rect car_rect = {
        .x = car_x_pos,
        .y = car_y_pos,
        .w = car_w,
        .h = car_h};

    SDL_RenderCopy(renderer, current_car, NULL, &car_rect);
    return renderer;
}

SDL_Renderer *afficheSDL(int **tab, int nbcol, int nbligne, SDL_Renderer *renderer, int w, int h)
{
    SDL_Texture *map = IMG_LoadTexture(renderer, "../graphes/tilemap.png");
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
            if (tab[i][j] & HERBE)
            {
                SDL_RenderCopy(renderer, map, &tabrect[47], &dest);
            }
            else if (tab[i][j] & EAU)
            {
                SDL_RenderCopy(renderer, map, &tabrect[48], &dest);
            }
        }
    }
    // Libérations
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

            if (r < 85) // 85% des cases : ROUTE (terrain normal)
            {
                // ROUTE (pas besoin d'ajouter car ROUTE = 0)
            }
            else if (r < 95) // 10% des cases : HERBE (entre 85 et 94)
            {
                // Ajouter le terrain HERBE (bit 16)
                mur[i][j] += HERBE;
            }
            else // 5% des cases : EAU (entre 95 et 99)
            {
                // Ajouter le terrain EAU (bit 32)
                mur[i][j] += EAU;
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
                SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
            }
            else if (path != NULL && path[i][j] != -1)
            {
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            }
            else
            {
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            }

            SDL_RenderFillRect(renderer, &rect);
        }
    }

    // Dessin des murs en blanc
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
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

void affiche_matrice(int **matrice, int nbligne, int nbcol)
{
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            printf("%3d ", matrice[i][j]);
        }
        printf("\n");
    }
}

SDL_Renderer *torche(car *mycar, int dist, SDL_Renderer *renderer, int nbligne, int nbcol, int widthrenderer, int heightrenderer)
{
    // Créer une texture temporaire pour l'effet de masque
    SDL_Texture *maskTexture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
                                                 SDL_TEXTUREACCESS_TARGET, widthrenderer, heightrenderer);

    if (!maskTexture)
    {
        return renderer; // Échec de création de texture
    }

    // Sauvegarder le target actuel
    SDL_Texture *previousTarget = SDL_GetRenderTarget(renderer);

    // Dessiner sur la texture de masque
    SDL_SetRenderTarget(renderer, maskTexture);

    // Remplir avec du noir (opaque)
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Dessiner un cercle blanc (transparent) autour de la position de la voiture
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 0);
    int htiles = heightrenderer / nbligne;
    int wtiles = widthrenderer / nbcol;
    int cx = mycar->display_x*htiles+htiles/2;
    int cy = mycar->display_y*htiles+wtiles/2;
    for (int y = -dist; y <= dist; y++)
    {
        for (int x = -dist; x <= dist; x++)
        {
            if (x * x + y * y <= dist * dist)
            {
                int pixelX=cx+x;
                int pixelY=cy+y;
                // Vérifier les limites
                if (pixelX >= 0 && pixelX < heightrenderer && pixelY >= 0 && pixelY < widthrenderer)
                {
                    SDL_RenderDrawPoint(renderer, pixelY, pixelX);
                }
            }
        }
    }

    // Restaurer le target original
    SDL_SetRenderTarget(renderer, previousTarget);

    // Appliquer le masque avec blend mode
    SDL_SetTextureBlendMode(maskTexture, SDL_BLENDMODE_MOD);
    SDL_RenderCopy(renderer, maskTexture, NULL, NULL);

    // Nettoyer
    SDL_DestroyTexture(maskTexture);

    return renderer;
}