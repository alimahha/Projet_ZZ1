#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

void parallax(SDL_Texture *bg_static,
              SDL_Texture *bg_foreground,
              SDL_Window *window,
              SDL_Renderer *renderer)
{
    SDL_Rect window_dimensions = {0};
    SDL_GetWindowSize(window, &window_dimensions.w, &window_dimensions.h);

    int texW_bg, texH_bg, texW_fg, texH_fg;
    SDL_QueryTexture(bg_static, NULL, NULL, &texW_bg, &texH_bg);
    SDL_QueryTexture(bg_foreground, NULL, NULL, &texW_fg, &texH_fg);
}