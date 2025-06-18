#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    double a;
    double b;
} cartesien;

typedef struct
{
    double r;
    double theta;
} polaire;

typedef union
{
    cartesien cart;
    polaire pol;
} complexeunion;

typedef struct
{
    complexeunion x;
    int etat; // 0 pour cartesien et 1 pour polaire
} complexe;

typedef struct{
    int r,g,b;
}color;
cartesien pol_to_cart(polaire p)
{
    cartesien res;
    res.a = p.r * cos(p.theta);
    res.b = p.r * sin(p.theta);
    return res;
}

polaire cart_to_pol(cartesien c)
{
    polaire res;
    res.r = sqrt(c.a * c.a + c.b * c.b);
    res.theta = atan2(c.b, c.a);
    return res;
}
complexe * rotationorigine(complexe* nb,double theta){
    if (nb->etat==0){
        nb->x.pol=cart_to_pol(nb->x.cart);
    }
    nb->x.pol.theta+=theta;
    nb->x.cart=pol_to_cart(nb->x.pol);
    return nb;
}

int main(){
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);
    SDL_Window *window = SDL_CreateWindow("Rotation", 100, 100,1200, 630, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    SDL_Surface* surface = IMG_Load("image.png");
    SDL_Surface* rotated = SDL_CreateRGBSurface(0, surface->w, surface->h, 32,
                                             surface->format->Rmask,
                                             surface->format->Gmask,
                                             surface->format->Bmask,
                                             surface->format->Amask);
    double angle;
    puts("entrez angle");
    scanf("%lf",&angle);
    
    color* src_pixels = (color*)surface->pixels;
    color* dst_pixels = (color*)rotated->pixels;
    complexe *nb=malloc(sizeof(complexe));
    for(int x=0;x<surface->w;x++){
        for (int y=0;y<surface->h;y++){
            nb=rotationorigine(nb,45);
            dst_pixels[y * surface->w + x] = src_pixels[(int)(nb->x).cart.a * surface->w + (int)nb->x.cart.b];
        }
    }
    SDL_Texture* rotated_texture = SDL_CreateTextureFromSurface(renderer, rotated);
    SDL_Rect dest = {0, 0, rotated->w, rotated->h};
    SDL_RenderCopy(renderer, rotated_texture, NULL, &dest);

    SDL_DestroyTexture(rotated_texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();


    return 0;
}