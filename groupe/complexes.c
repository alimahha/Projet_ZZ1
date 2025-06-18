#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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
    int etat; // 0 pour cartésien, 1 pour polaire
} complexe;

typedef struct
{
    Uint8 r, g, b, a;
} color;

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

complexe *rotationorigine(complexe *nb, double theta)
{
    if (nb->etat == 0)
    {
        nb->x.pol = cart_to_pol(nb->x.cart);
        nb->etat = 1;
    }
    nb->x.pol.theta += theta;
    nb->x.cart = pol_to_cart(nb->x.pol);
    nb->etat = 0;
    return nb;
}

Uint32 get_pixel(SDL_Surface *surface, int x, int y)
{
    Uint8 *p = (Uint8 *)surface->pixels + y * surface->pitch + x * surface->format->BytesPerPixel;
    Uint32 pixel;
    memcpy(&pixel, p, surface->format->BytesPerPixel);
    return pixel;
}

void set_pixel(SDL_Surface *surface, int x, int y, Uint32 pixel)
{
    Uint8 *p = (Uint8 *)surface->pixels + y * surface->pitch + x * surface->format->BytesPerPixel;
    memcpy(p, &pixel, surface->format->BytesPerPixel);
}

SDL_Surface *zoom(SDL_Surface *image, double facteur, int cx, int cy)
{

    SDL_Surface *zoomed = SDL_CreateRGBSurface(0, image->w, image->h, 32,
                                               image->format->Rmask,
                                               image->format->Gmask,
                                               image->format->Bmask,
                                               image->format->Amask);

    for (int y = 0; y < zoomed->h; y++)
    {
        for (int x = 0; x < zoomed->w; x++)
        {
            complexe nb;
            nb.x.cart.a = x - cx;
            nb.x.cart.b = y - cy;
            nb.etat = 0;

            // Zoom inverse (division) pour retrouver le pixel source
            nb.x.cart.a /= facteur;
            nb.x.cart.b /= facteur;

            int src_x = (int)(nb.x.cart.a + cx);
            int src_y = (int)(nb.x.cart.b + cy);

            if (src_x >= 0 && src_x < image->w && src_y >= 0 && src_y < image->h)
            {
                Uint32 pixel = get_pixel(image, src_x, src_y);
                set_pixel(zoomed, x, y, pixel);
            }
        }
    }
    return zoomed;
}
SDL_Surface *translation(SDL_Surface *image, int dx, int dy)
{

    SDL_Surface *translated = SDL_CreateRGBSurface(0, image->w, image->h, 32,
                                                   image->format->Rmask,
                                                   image->format->Gmask,
                                                   image->format->Bmask,
                                                   image->format->Amask);

    for (int y = 0; y < translated->h; y++)
    {
        for (int x = 0; x < translated->w; x++)
        {
            int src_x = x - dx;
            int src_y = y - dy;

            if (src_x >= 0 && src_x < image->w && src_y >= 0 && src_y < image->h)
            {
                Uint32 pixel = get_pixel(image, src_x, src_y);
                set_pixel(translated, x, y, pixel);
            }
        }
    }
    return translated;
}

SDL_Surface *rotate(SDL_Surface *original, double angle_deg, int cx, int cy)
{
    SDL_Surface *rotated = SDL_CreateRGBSurface(0, original->w, original->h, 32,
                                                original->format->Rmask,
                                                original->format->Gmask,
                                                original->format->Bmask,
                                                original->format->Amask);

    double angle = angle_deg * M_PI / 180.0;

    for (int y = 0; y < rotated->h; y++)
    {
        for (int x = 0; x < rotated->w; x++)
        {
            complexe nb;
            nb.x.cart.a = x - cx;
            nb.x.cart.b = y - cy;
            nb.etat = 0;

            rotationorigine(&nb, -angle); // rotation inverse
            double src_fx = nb.x.cart.a + cx;
            double src_fy = nb.x.cart.b + cy;

            int src_x = (int)(src_fx + 0.5); // arrondi
            int src_y = (int)(src_fy + 0.5);

            if (src_x >= 0 && src_x < original->w && src_y >= 0 && src_y < original->h)
            {
                Uint32 pixel = get_pixel(original, src_x, src_y);
                set_pixel(rotated, x, y, pixel);
            }
            else
            {
                set_pixel(rotated, x, y, SDL_MapRGBA(rotated->format, 0, 0, 0, 0)); // fond transparent ou noir
            }
        }
    }

    return rotated;
}

SDL_Surface *rotationpartielle(SDL_Surface *original, double angle_deg, int cx, int cy, SDL_Rect *rect)
{
    SDL_Surface *rotated = SDL_CreateRGBSurface(0, original->w, original->h, 32,
                                                original->format->Rmask,
                                                original->format->Gmask,
                                                original->format->Bmask,
                                                original->format->Amask);

    double angle = angle_deg * M_PI / 180.0;

    for (int y = 0; y < rotated->h; y++)
    {
        for (int x = 0; x < rotated->w; x++)
        {
            if (x >= rect->x && x <= rect->x + rect->w && y >= rect->y && y <= rect->y + rect->h)
            {
                complexe nb;
                nb.x.cart.a = x - cx;
                nb.x.cart.b = y - cy;
                nb.etat = 0;

                rotationorigine(&nb, -angle); // rotation inverse
                double src_fx = nb.x.cart.a + cx;
                double src_fy = nb.x.cart.b + cy;

                int src_x = (int)(src_fx + 0.5); // arrondi
                int src_y = (int)(src_fy + 0.5);

                if (src_x >= 0 && src_x < original->w && src_y >= 0 && src_y < original->h)
                {
                    Uint32 pixel = get_pixel(original, src_x, src_y);
                    set_pixel(rotated, x, y, pixel);
                }
                else
                {
                    set_pixel(rotated, x, y, SDL_MapRGBA(rotated->format, 0, 0, 0, 0)); // fond transparent ou noir
                }
            }else{
                set_pixel(rotated,x,y,get_pixel(original,x,y));
            }
        }
    }

    return rotated;
}
int main()
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("Erreur SDL: %s\n", SDL_GetError());
        return 1;
    }

    if (!IMG_Init(IMG_INIT_PNG))
    {
        printf("Erreur SDL_image\n");
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Rotation", 100, 100, 800, 600, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    SDL_Event e;
    int quit = 0;
    double angle = 0;
    double zoom_level = 1.0;
    int cx = 600, cy = 315;
    SDL_Surface *image = IMG_Load("image.png");
    while (!quit)
    {
        while (SDL_PollEvent(&e))
            if (e.type == SDL_QUIT)
                quit = 1;
        SDL_Rect r={200,200,200,200};
        SDL_Surface *rotated = rotationpartielle(image, angle, cx,cy,&r);

        SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, rotated);
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);

        SDL_FreeSurface(rotated);
        SDL_DestroyTexture(texture);

        angle += 1.0;
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return 0;
}
