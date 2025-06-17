#include <SDL2/SDL_image.h>
#include <SDL2/SDL.h>
#include <stdio.h>

typedef struct bird
{
    int x, y;
    int spritenumber;
} bird;

void ajoutefond(
    int *scroll_x,               // Pointeur vers la position de défilement horizontale (modifiée à chaque frame)
    int speed,                   // Vitesse de défilement du fond (plus la valeur est grande, plus le mouvement est rapide)
    int posxsrc, int posysrc,    // Position (x, y) dans le spritesheet d'où commence la lecture du sprite
    int widthsrc, int heightsrc, // Largeur et hauteur du sprite à lire dans le spritesheet
    int heightdest,              // Position Y sur l'écran (destination) où dessiner cette couche
    SDL_Texture *sprite,         // Texture (spritesheet) contenant le fond à afficher
    SDL_Renderer *renderer,      // Renderer SDL utilisé pour dessiner
    Uint8 r, Uint8 g, Uint8 b    // Modulation de couleur (rouge, vert, bleu) pour donner une teinte au fond
)
{
    // Incrémente la position de défilement (scroll)
    *scroll_x += speed;

    // Si on dépasse la largeur du sprite, on revient à 0 pour boucler
    if (*scroll_x >= widthsrc)
    {
        *scroll_x = 0;
    }

    // Applique la modulation de couleur (par exemple, pour créer un effet de profondeur)
    SDL_SetTextureColorMod(sprite, r, g, b);

    // Première partie de l'affichage du fond : depuis scroll_x jusqu'à la fin de l'image
    SDL_Rect src1 = {
        *scroll_x,            // point de départ horizontal dans la texture
        posysrc,              // point de départ vertical dans la texture
        widthsrc - *scroll_x, // largeur restante à afficher
        heightsrc             // hauteur du sprite
    };
    SDL_Rect dest1 = {
        0,                    // destination X à l'écran (on commence à gauche)
        heightdest,           // destination Y à l'écran
        widthsrc - *scroll_x, // même largeur que src1
        heightsrc             // même hauteur que src1
    };
    SDL_RenderCopy(renderer, sprite, &src1, &dest1);

    // Deuxième partie : affichage du début de l'image pour créer la boucle
    if (*scroll_x > 0)
    {
        SDL_Rect src2 = {
            posxsrc,   // on commence tout au début de la texture
            posysrc,   // même Y d'origine
            *scroll_x, // largeur déjà "défilée"
            heightsrc};
        SDL_Rect dest2 = {
            widthsrc - *scroll_x, // on place cette partie à la suite de la première
            heightdest,
            *scroll_x,
            heightsrc};
        SDL_RenderCopy(renderer, sprite, &src2, &dest2);
    }
}

void afficheElementScroll(
    int *scroll_x, int speed,
    int x_dans_fond, int y_ecran,
    SDL_Rect *src, SDL_Texture *texture,
    SDL_Renderer *renderer,
    int largeur_fond)
{
    *scroll_x += speed;
    if (*scroll_x >= largeur_fond)
        *scroll_x = 0;

    // Calcule la position à l'écran
    int x_ecran = x_dans_fond - *scroll_x;
    if (x_ecran < -src->w)
        x_ecran += largeur_fond;

    SDL_Rect dest = {x_ecran, y_ecran, src->w, src->h};
    SDL_RenderCopy(renderer, texture, src, &dest);

    // Si l'élément déborde à gauche, il faut aussi l'afficher à droite
    if (x_ecran + src->w < largeur_fond)
    {
        SDL_Rect dest2 = {x_ecran + largeur_fond, y_ecran, src->w, src->h};
        SDL_RenderCopy(renderer, texture, src, &dest2);
    }
}

void font(SDL_Renderer *renderer, SDL_Texture *background, int *bg_1, int *bg_2, int *bg_3, int *maison, SDL_Rect *src_maison)
{
    SDL_SetRenderDrawColor(renderer, 135, 206, 235, 255);
    SDL_RenderClear(renderer);
    ajoutefond(bg_3, 1, 0, 208, 1000, 377 - 208, 340, background, renderer, 200, 200, 200);
    ajoutefond(bg_2, 2, 0, 380, 1000, 120, 440, background, renderer, 0, 200, 0);
    SDL_SetTextureColorMod(background, 255, 255, 255);

    afficheElementScroll(
        maison, 2,
        500,
        400,
        src_maison,
        background,
        renderer,
        1000);
    ajoutefond(bg_1, 4, 1, 380, 1000, 120, 480, background, renderer, 0, 255, 0);
}

int main()
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        SDL_Log("Error : SDL initialisation - %s\n", SDL_GetError());
        return 1;
    }

    if (IMG_Init(IMG_INIT_PNG) == 0)
    {
        SDL_Log("Erreur IMG_Init: %s\n", IMG_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_Window *window_1 = SDL_CreateWindow(
        "parallaxe", 100, 100, 800, 600, SDL_WINDOW_SHOWN);

    if (!window_1)
    {
        SDL_Log("Error : SDL window creation - %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window_1, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        printf("Erreur de création du renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window_1);
        SDL_Quit();
        return 1;
    }

    SDL_Texture *background = IMG_LoadTexture(renderer, "bgElements_spritesheet.png");
    SDL_Texture *imgbirds = IMG_LoadTexture(renderer, "birds.png");
    if (!background)
    {
        printf("Erreur chargement sprite : %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window_1);
        SDL_Quit();
        return 1;
    }

    int descend = 0;
    int *bg_1 = NULL;   // couche avant
    int *bg_2 = NULL;   // couche arrière
    int *bg_3 = NULL;   // nuages
    int *maison = NULL; // maison
    bg_1 = malloc(sizeof(int));
    bg_2 = malloc(sizeof(int));
    bg_3 = malloc(sizeof(int));
    maison = malloc(sizeof(int));
    (*bg_1) = 0;
    (*bg_2) = 0;
    (*bg_3) = 0;
    (*maison) = 0;
    SDL_Rect *src_maison = malloc(sizeof(SDL_Rect));
    src_maison->x = 535;
    src_maison->y = 885;
    src_maison->w = 188;
    src_maison->h = 122;
    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;
    bird *mybird = malloc(sizeof(bird));
    mybird->x = 100;
    mybird->y = 100;
    mybird->spritenumber = 0;
    int depbirdx = -200;
    int count=0;
    while (program_on)
    {
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_QUIT:
                program_on = SDL_FALSE;
                break;
            case SDL_KEYDOWN:
                switch (event.key.keysym.sym)
                {
                case SDLK_UP:
                    descend = 1;
                    break;
                case SDLK_DOWN:
                    descend = -1;
                    break;
                case SDLK_SPACE:
                    descend = 0;
                    break;
                }
            }
        }
        font(renderer, background, bg_1, bg_2, bg_3, maison, src_maison);
        if (descend == -1)
        {
            depbirdx++;
            if (mybird->y < 300)
            {
                mybird->y += 5;
            }
            else
            {
                descend = 0;
            }
        }
        else if (descend == 1)
        {
            depbirdx++;
            if (mybird->y > 0)
            {
                mybird->y -= 5;
            }
            else
            {
                descend = 0;
            }
        }
        else
        {
            depbirdx += 5;
        }
        count++;
        if (count>=7){
            mybird->spritenumber=(1+mybird->spritenumber)%6;
            count=0;
        }
        if (depbirdx > 900)
        {
            depbirdx = -200;
        }
        SDL_Rect src1 = {
            (mybird->spritenumber % 3) * 1000, // point de départ horizontal dans la texture
            (mybird->spritenumber / 3) * 1000, // point de départ vertical dans la texture
            1000,                              // largeur restante à afficher
            1000                               // hauteur du sprite
        };
        SDL_Rect dest1 = {
            depbirdx,  // destination X à l'écran (on commence à gauche)
            mybird->y, // destination Y à l'écran
            200,       // même largeur que src1
            210        // même hauteur que src1
        };
        SDL_RenderCopy(renderer, imgbirds, &src1, &dest1);
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    // free(mybird);
    free(bg_1);
    free(bg_2);
    free(bg_3);
    free(maison);
    free(src_maison);
    SDL_DestroyTexture(background);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window_1);
    SDL_Quit();
    return 0;
}