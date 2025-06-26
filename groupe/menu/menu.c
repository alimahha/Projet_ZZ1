#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 800
#define SCALE 0.5f
#define LAYER_COUNT 8
#define MAX_BUTTONS 5

#define ACTION_PLAY 0
#define ACTION_QUIT 1
#define ACTION_MUTE 2
#define ACTION_EASY 3
#define ACTION_MEDIUM 4
#define ACTION_EXPERT 5
#define ACTION_BACK 6

typedef enum { MENU_MAIN, MENU_DIFFICULTY, MENU_GAME, MENU_EXIT } MenuState;

typedef enum {
  DIFFICULTY_EASY,
  DIFFICULTY_MEDIUM,
  DIFFICULTY_EXPERT
} GameDifficulty;

typedef struct {
  SDL_Rect rect;
  SDL_Rect displayRect;
  char text[64];
  SDL_Color color, hoverColor;
  bool isHovered;
  int action;
  SDL_Texture *texture;
  bool useTexture;
  bool hasCustomDisplay;
} Button;

typedef struct {
  SDL_Texture *texture;
  int width, height;
  float speed, offset, scale;
  int yPosition;
} ParallaxLayer;

Mix_Music *backgroundMusic = NULL;
Mix_Chunk *clickSound = NULL, *hoverSound = NULL;
bool isMuted = false;

MenuState currentMenuState = MENU_MAIN;
GameDifficulty selectedDifficulty = DIFFICULTY_EASY;

Button createButton(int x, int y, int w, int h, const char *text, int action) {
  Button b;
  b.rect = (SDL_Rect){x, y, w, h};
  b.displayRect = (SDL_Rect){x, y, w, h};
  strcpy(b.text, text);
  b.color = (SDL_Color){70, 130, 180, 200};
  b.hoverColor = (SDL_Color){100, 149, 237, 220};
  b.isHovered = false;
  b.action = action;
  b.texture = NULL;
  b.useTexture = false;
  b.hasCustomDisplay = false;
  return b;
}

Button createImageButtonWithCustomHitbox(int hx, int hy, int hw, int hh, int dx,
                                         int dy, int dw, int dh,
                                         SDL_Texture *texture, int action) {
  Button b;
  b.rect = (SDL_Rect){hx, hy, hw, hh};
  b.displayRect = (SDL_Rect){dx, dy, dw, dh};
  strcpy(b.text, "");
  b.color = (SDL_Color){255, 255, 255, 255};
  b.hoverColor = (SDL_Color){255, 255, 255, 255};
  b.isHovered = false;
  b.action = action;
  b.texture = texture;
  b.useTexture = true;
  b.hasCustomDisplay = true;
  return b;
}

void renderButton(SDL_Renderer *ren, TTF_Font *font, Button *b) {
  if (b->useTexture && b->texture) {
    SDL_Rect *r = b->hasCustomDisplay ? &b->displayRect : &b->rect;
    float s = b->isHovered ? 1.05f : 1.0f;
    int w = (int)(r->w * s);
    int h = (int)(r->h * s);
    SDL_Rect dst = {r->x + (r->w - w) / 2, r->y + (r->h - h) / 2, w, h};
    SDL_SetTextureAlphaMod(b->texture, b->isHovered ? 220 : 255);
    SDL_RenderCopy(ren, b->texture, NULL, &dst);
  } else {
    SDL_Color col = b->isHovered ? b->hoverColor : b->color;
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 80);
    SDL_Rect sh = {b->rect.x + 2, b->rect.y + 2, b->rect.w, b->rect.h};
    SDL_RenderFillRect(ren, &sh);
    SDL_SetRenderDrawColor(ren, col.r, col.g, col.b, col.a);
    SDL_RenderFillRect(ren, &b->rect);
    SDL_SetRenderDrawColor(ren, 255, 255, 255, b->isHovered ? 200 : 150);
    SDL_RenderDrawRect(ren, &b->rect);
    if (b->isHovered) {
      SDL_SetRenderDrawColor(ren, 255, 255, 255, 30);
      SDL_Rect in = {b->rect.x + 2, b->rect.y + 2, b->rect.w - 4,
                     b->rect.h - 4};
      SDL_RenderFillRect(ren, &in);
    }
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
    SDL_Color tc = {255, 255, 255, 255};
    SDL_Surface *s = TTF_RenderText_Blended(font, b->text, tc);
    if (s) {
      SDL_Texture *t = SDL_CreateTextureFromSurface(ren, s);
      int tw, th;
      SDL_QueryTexture(t, NULL, NULL, &tw, &th);
      SDL_Rect tr = {b->rect.x + (b->rect.w - tw) / 2,
                     b->rect.y + (b->rect.h - th) / 2, tw, th};
      SDL_RenderCopy(ren, t, NULL, &tr);
      SDL_DestroyTexture(t);
      SDL_FreeSurface(s);
    }
  }
}

void renderTitle(SDL_Renderer *ren, SDL_Texture *titleTexture) {
  if (!titleTexture)
    return;
  int w, h;
  SDL_QueryTexture(titleTexture, NULL, NULL, &w, &h);
  float ls = 0.7f;
  int lw = (int)(w * ls), lh = (int)(h * ls);
  SDL_Rect dst = {(WINDOW_WIDTH - lw) / 2, 35, lw, lh};
  SDL_RenderCopy(ren, titleTexture, NULL, &dst);
}

void renderText(SDL_Renderer *ren, TTF_Font *font, const char *text, int x,
                int y, SDL_Color color) {
  SDL_Surface *surface = TTF_RenderText_Blended(font, text, color);
  if (surface) {
    SDL_Texture *texture = SDL_CreateTextureFromSurface(ren, surface);
    int w, h;
    SDL_QueryTexture(texture, NULL, NULL, &w, &h);
    SDL_Rect dst = {x - w / 2, y, w, h};
    SDL_RenderCopy(ren, texture, NULL, &dst);
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
  }
}

void setupMainMenuButtons(Button buttons[], SDL_Texture *playTex,
                          SDL_Texture *quitTex, SDL_Texture *soundOnTex,
                          SDL_Texture *soundOffTex, bool isMuted) {
  int sy = 520;
  int playY = sy - 20;
  int quitY = sy + 120;

  if (playTex) {
    int w, h;
    SDL_QueryTexture(playTex, NULL, NULL, &w, &h);
    float sc = 0.18f;
    w = (int)(w * sc);
    h = (int)(h * sc);
    float hbsc = 0.6f;
    int hbW = (int)(w * hbsc), hbH = (int)(h * hbsc);
    int dx = (WINDOW_WIDTH - w) / 2, dy = playY;
    int hx = dx + (w - hbW) / 2, hy = dy + (h - hbH) / 2;
    buttons[0] = createImageButtonWithCustomHitbox(hx, hy, hbW, hbH, dx, dy, w,
                                                   h, playTex, ACTION_PLAY);
  } else
    buttons[0] = createButton((WINDOW_WIDTH - 280) / 2, playY, 280, 55, "PLAY",
                              ACTION_PLAY);

  if (quitTex) {
    int w, h;
    SDL_QueryTexture(quitTex, NULL, NULL, &w, &h);
    float sc = 0.18f;
    w = (int)(w * sc);
    h = (int)(h * sc);
    int dx = (WINDOW_WIDTH - w) / 2, dy = quitY;
    float hbsc = 0.8f;
    int hbW = (int)(w * hbsc), hbH = (int)(h * hbsc);
    int hx = dx + (w - hbW) / 2, hy = dy + (h - hbH) / 2;
    buttons[1] = createImageButtonWithCustomHitbox(hx, hy, hbW, hbH, dx, dy, w,
                                                   h, quitTex, ACTION_QUIT);
  } else
    buttons[1] = createButton((WINDOW_WIDTH - 280) / 2, quitY, 280, 55, "QUIT",
                              ACTION_QUIT);

  SDL_Texture *curSound = isMuted ? soundOffTex : soundOnTex;
  if (curSound) {
    int dw = 48;
    int dh;
    int tw, th;
    SDL_QueryTexture(curSound, NULL, NULL, &tw, &th);
    dh = (int)((float)th / tw * dw);
    int dx = WINDOW_WIDTH - dw - 20, dy = 20;
    Button b = {0};
    b.rect = (SDL_Rect){dx, dy, dw, dh};
    b.displayRect = b.rect;
    b.action = ACTION_MUTE;
    b.texture = curSound;
    b.useTexture = true;
    buttons[2] = b;
  } else {
    buttons[2] =
        createButton(WINDOW_WIDTH - 80, 20, 60, 30, "SOUND", ACTION_MUTE);
  }
}

void setupDifficultyButtons(Button buttons[], SDL_Texture *easyTex,
                            SDL_Texture *mediumTex, SDL_Texture *expertTex,
                            SDL_Texture *backTex) {
  if (easyTex) {
    int w, h;
    SDL_QueryTexture(easyTex, NULL, NULL, &w, &h);
    float sc = 0.35f;
    w = (int)(w * sc);
    h = (int)(h * sc);
    int dx = 425, dy = -50;
    float hbsc = 0.8f;
    int hbW = (int)(w * hbsc), hbH = (int)(h * hbsc);
    int hx = dx + (w - hbW) / 2, hy = dy + (h - hbH) / 2;
    buttons[0] = createImageButtonWithCustomHitbox(hx, hy, hbW, hbH, dx, dy, w,
                                                   h, easyTex, ACTION_EASY);
  } else {
    buttons[0] = createButton(450, 180, 400, 90, "FACILE", ACTION_EASY);
  }

  if (mediumTex) {
    int w, h;
    SDL_QueryTexture(mediumTex, NULL, NULL, &w, &h);
    float sc = 0.35f;
    w = (int)(w * sc);
    h = (int)(h * sc);
    int dx = 425, dy = 250;
    float hbsc = 0.8f;
    int hbW = (int)(w * hbsc), hbH = (int)(h * hbsc);
    int hx = dx + (w - hbW) / 2, hy = dy + (h - hbH) / 2;
    buttons[1] = createImageButtonWithCustomHitbox(hx, hy, hbW, hbH, dx, dy, w,
                                                   h, mediumTex, ACTION_MEDIUM);
  } else {
    buttons[1] = createButton(500, 320, 400, 90, "MOYEN", ACTION_MEDIUM);
  }

  if (expertTex) {
    int w, h;
    SDL_QueryTexture(expertTex, NULL, NULL, &w, &h);
    float sc = 0.35f;
    w = (int)(w * sc);
    h = (int)(h * sc);
    int dx = 425, dy = 550;
    float hbsc = 0.8f;
    int hbW = (int)(w * hbsc), hbH = (int)(h * hbsc);
    int hx = dx + (w - hbW) / 2, hy = dy + (h - hbH) / 2;
    buttons[2] = createImageButtonWithCustomHitbox(hx, hy, hbW, hbH, dx, dy, w,
                                                   h, expertTex, ACTION_EXPERT);
  } else {
    buttons[2] = createButton(300, 460, 400, 90, "EXPERT", ACTION_EXPERT);
  }

  if (backTex) {
    int w, h;
    SDL_QueryTexture(backTex, NULL, NULL, &w, &h);
    float sc = 0.15f;
    w = (int)(w * sc);
    h = (int)(h * sc);
    int dx = 25, dy = 650;
    float hbsc = 0.9f;
    int hbW = (int)(w * hbsc), hbH = (int)(h * hbsc);
    int hx = dx + (w - hbW) / 2, hy = dy + (h - hbH) / 2;
    buttons[3] = createImageButtonWithCustomHitbox(hx, hy, hbW, hbH, dx, dy, w,
                                                   h, backTex, ACTION_BACK);
  } else {
    buttons[3] = createButton(50, 700, 100, 40, "RETOUR", ACTION_BACK);
  }
}

void renderParallax(SDL_Renderer *renderer, ParallaxLayer layers[],
                    float camX) {
  for (int i = 0; i < LAYER_COUNT; i++) {
    if (!layers[i].texture)
      continue;
    int sw = (int)(layers[i].width * layers[i].scale);
    int sh = (int)(layers[i].height * layers[i].scale);
    if (layers[i].speed > 0)
      layers[i].offset = fmodf(camX * layers[i].speed, (float)sw);
    int reps = layers[i].speed == 0 ? 1 : (WINDOW_WIDTH / sw) + 3;
    for (int j = -1; j < reps; j++) {
      SDL_Rect dst = {(int)(-layers[i].offset) + j * sw, layers[i].yPosition,
                      sw, sh};
      if (dst.x + dst.w > 0 && dst.x < WINDOW_WIDTH)
        SDL_RenderCopy(renderer, layers[i].texture, NULL, &dst);
    }
  }
}

int runMenu() {
  SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
  IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG);
  TTF_Init();
  Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);

  SDL_Window *window = SDL_CreateWindow(
      "Police Chase - Menu", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
      WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
  SDL_Renderer *renderer = SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

  TTF_Font *buttonFont = TTF_OpenFont("assets/fonts/button.ttf", 28);
  if (!buttonFont)
    buttonFont = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 28);

  TTF_Font *titleFont = TTF_OpenFont("assets/fonts/button.ttf", 48);
  if (!titleFont)
    titleFont = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 48);

  SDL_Texture *titleTexture = NULL;
  SDL_Surface *surfTitle = IMG_Load("assets/images/Logo.png");
  if (surfTitle) {
    titleTexture = SDL_CreateTextureFromSurface(renderer, surfTitle);
    SDL_FreeSurface(surfTitle);
  }

  SDL_Texture *playTex = NULL, *quitTex = NULL;
  SDL_Surface *surf;
  surf = IMG_Load("assets/images/play1.png");
  if (surf) {
    playTex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_FreeSurface(surf);
  }
  surf = IMG_Load("assets/images/Quit.png");
  if (surf) {
    quitTex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_FreeSurface(surf);
  }

  SDL_Texture *soundOnTex = NULL, *soundOffTex = NULL;
  surf = IMG_Load("assets/images/ON.png");
  if (surf) {
    soundOnTex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_FreeSurface(surf);
  }
  surf = IMG_Load("assets/images/OFF.png");
  if (surf) {
    soundOffTex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_FreeSurface(surf);
  }

  SDL_Texture *easyTex = NULL, *mediumTex = NULL, *expertTex = NULL,
              *backTex = NULL;
  surf = IMG_Load("assets/images/Facile.png");
  if (surf) {
    easyTex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_FreeSurface(surf);
  }
  surf = IMG_Load("assets/images/Moyen.png");
  if (surf) {
    mediumTex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_FreeSurface(surf);
  }
  surf = IMG_Load("assets/images/Expert.png");
  if (surf) {
    expertTex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_FreeSurface(surf);
  }
  surf = IMG_Load("assets/images/Retour.png");
  if (surf) {
    backTex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_FreeSurface(surf);
  }

  backgroundMusic = Mix_LoadMUS("assets/musique/musique.mp3");
  clickSound = Mix_LoadWAV("assets/audio/click.wav");
  hoverSound = Mix_LoadWAV("assets/audio/hover.wav");
  if (backgroundMusic) {
    Mix_PlayMusic(backgroundMusic, -1);
    Mix_VolumeMusic(64);
  }

  typedef struct {
    const char *fn;
    float speed, scale;
    int yOff;
  } LC;
  LC lcfg[LAYER_COUNT] = {{"assets/images/sky.png", 0.0f, 1.50f, 0},
                          {"assets/images/cloud_2.png", 0.10f, 1.00f, 150},
                          {"assets/images/cloud.png", 0.15f, 1.00f, 100},
                          {"assets/images/back_land_3.png", 0.25f, 0.80f, 80},
                          {"assets/images/back_land_2.png", 0.30f, 0.80f, 60},
                          {"assets/images/land.png", 1.00f, 1.00f, 0},
                          {"assets/images/building.png", 0.50f, 0.90f, 30},
                          {"assets/images/decor.png", 1.00f, 1.00f, 10}};
  ParallaxLayer layers[LAYER_COUNT];
  int loaded = 0;
  for (int i = 0; i < LAYER_COUNT; i++) {
    SDL_Surface *s = IMG_Load(lcfg[i].fn);
    if (!s) {
      layers[i].texture = NULL;
      continue;
    }
    layers[i].texture = SDL_CreateTextureFromSurface(renderer, s);
    SDL_QueryTexture(layers[i].texture, NULL, NULL, &layers[i].width,
                     &layers[i].height);
    layers[i].speed = lcfg[i].speed;
    layers[i].scale = lcfg[i].scale * SCALE;
    layers[i].offset = 0;
    layers[i].yPosition = WINDOW_HEIGHT -
                          (int)(layers[i].height * layers[i].scale) -
                          lcfg[i].yOff;
    SDL_FreeSurface(s);
    loaded++;
  }

  Button buttons[MAX_BUTTONS];
  int activeButtons = 0;
  bool lastHover[MAX_BUTTONS] = {false};

  bool running = true;
  float camX = 0, animT = 0;

  while (running) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT) {
        running = false;
      }
      if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
        int mx, my;
        SDL_GetMouseState(&mx, &my);
        for (int i = 0; i < activeButtons; i++) {
          if (mx >= buttons[i].rect.x &&
              mx < buttons[i].rect.x + buttons[i].rect.w &&
              my >= buttons[i].rect.y &&
              my < buttons[i].rect.y + buttons[i].rect.h) {
            if (clickSound)
              Mix_PlayChannel(-1, clickSound, 0);

            switch (buttons[i].action) {
            case ACTION_PLAY:
              currentMenuState = MENU_DIFFICULTY;
              break;

            case ACTION_QUIT:
              running = false;
              break;

            case ACTION_MUTE:
              isMuted = !isMuted;
              if (isMuted) {
                Mix_VolumeMusic(0);
              } else {
                Mix_VolumeMusic(64);
              }
              break;

            case ACTION_EASY:
              selectedDifficulty = DIFFICULTY_EASY;
              currentMenuState = MENU_GAME;
              printf("Lancement du jeu en mode Facile...\n");
              // Nettoyer les ressources avant de lancer le jeu
              if (backgroundMusic) Mix_FreeMusic(backgroundMusic);
              if (clickSound) Mix_FreeChunk(clickSound);
              if (hoverSound) Mix_FreeChunk(hoverSound);
              if (titleTexture) SDL_DestroyTexture(titleTexture);
              if (playTex) SDL_DestroyTexture(playTex);
              if (quitTex) SDL_DestroyTexture(quitTex);
              if (soundOnTex) SDL_DestroyTexture(soundOnTex);
              if (soundOffTex) SDL_DestroyTexture(soundOffTex);
              if (easyTex) SDL_DestroyTexture(easyTex);
              if (mediumTex) SDL_DestroyTexture(mediumTex);
              if (expertTex) SDL_DestroyTexture(expertTex);
              if (backTex) SDL_DestroyTexture(backTex);
              for (int j = 0; j < LAYER_COUNT; j++)
                if (layers[j].texture) SDL_DestroyTexture(layers[j].texture);
              if (buttonFont) TTF_CloseFont(buttonFont);
              if (titleFont) TTF_CloseFont(titleFont);
              SDL_DestroyRenderer(renderer);
              SDL_DestroyWindow(window);
              Mix_CloseAudio();
              TTF_Quit();
              IMG_Quit();
              SDL_Quit();
              // Lancer le jeu
              system("cd ../items && make && ./main 0");
              return 0;

            case ACTION_MEDIUM:
              selectedDifficulty = DIFFICULTY_MEDIUM;
              currentMenuState = MENU_GAME;
              printf("Lancement du jeu en mode Moyen...\n");
              // Nettoyer les ressources avant de lancer le jeu
              if (backgroundMusic) Mix_FreeMusic(backgroundMusic);
              if (clickSound) Mix_FreeChunk(clickSound);
              if (hoverSound) Mix_FreeChunk(hoverSound);
              if (titleTexture) SDL_DestroyTexture(titleTexture);
              if (playTex) SDL_DestroyTexture(playTex);
              if (quitTex) SDL_DestroyTexture(quitTex);
              if (soundOnTex) SDL_DestroyTexture(soundOnTex);
              if (soundOffTex) SDL_DestroyTexture(soundOffTex);
              if (easyTex) SDL_DestroyTexture(easyTex);
              if (mediumTex) SDL_DestroyTexture(mediumTex);
              if (expertTex) SDL_DestroyTexture(expertTex);
              if (backTex) SDL_DestroyTexture(backTex);
              for (int j = 0; j < LAYER_COUNT; j++)
                if (layers[j].texture) SDL_DestroyTexture(layers[j].texture);
              if (buttonFont) TTF_CloseFont(buttonFont);
              if (titleFont) TTF_CloseFont(titleFont);
              SDL_DestroyRenderer(renderer);
              SDL_DestroyWindow(window);
              Mix_CloseAudio();
              TTF_Quit();
              IMG_Quit();
              SDL_Quit();
              // Lancer le jeu
              system("cd ../items && make && ./main 1");
              return 1;

            case ACTION_EXPERT:
              selectedDifficulty = DIFFICULTY_EXPERT;
              currentMenuState = MENU_GAME;
              printf("Lancement du jeu en mode Expert...\n");
              // Nettoyer les ressources avant de lancer le jeu
              if (backgroundMusic) Mix_FreeMusic(backgroundMusic);
              if (clickSound) Mix_FreeChunk(clickSound);
              if (hoverSound) Mix_FreeChunk(hoverSound);
              if (titleTexture) SDL_DestroyTexture(titleTexture);
              if (playTex) SDL_DestroyTexture(playTex);
              if (quitTex) SDL_DestroyTexture(quitTex);
              if (soundOnTex) SDL_DestroyTexture(soundOnTex);
              if (soundOffTex) SDL_DestroyTexture(soundOffTex);
              if (easyTex) SDL_DestroyTexture(easyTex);
              if (mediumTex) SDL_DestroyTexture(mediumTex);
              if (expertTex) SDL_DestroyTexture(expertTex);
              if (backTex) SDL_DestroyTexture(backTex);
              for (int j = 0; j < LAYER_COUNT; j++)
                if (layers[j].texture) SDL_DestroyTexture(layers[j].texture);
              if (buttonFont) TTF_CloseFont(buttonFont);
              if (titleFont) TTF_CloseFont(titleFont);
              SDL_DestroyRenderer(renderer);
              SDL_DestroyWindow(window);
              Mix_CloseAudio();
              TTF_Quit();
              IMG_Quit();
              SDL_Quit();
              // Lancer le jeu
              system("cd ../items && make && ./main 2");
              return 2;

            case ACTION_BACK:
              currentMenuState = MENU_MAIN;
              break;
            }
          }
        }
      }
    }

    if (currentMenuState == MENU_MAIN) {
      setupMainMenuButtons(buttons, playTex, quitTex, soundOnTex, soundOffTex,
                           isMuted);
      activeButtons = 3;
    } else if (currentMenuState == MENU_DIFFICULTY) {
      setupDifficultyButtons(buttons, easyTex, mediumTex, expertTex, backTex);
      activeButtons = 4;
    }

    int mx, my;
    SDL_GetMouseState(&mx, &my);
    for (int i = 0; i < activeButtons; i++) {
      bool hov = mx >= buttons[i].rect.x &&
                 mx < buttons[i].rect.x + buttons[i].rect.w &&
                 my >= buttons[i].rect.y &&
                 my < buttons[i].rect.y + buttons[i].rect.h;
      if (hov && !lastHover[i] && hoverSound)
        Mix_PlayChannel(-1, hoverSound, 0);
      buttons[i].isHovered = hov;
      lastHover[i] = hov;
    }

    camX += 0.8f;
    animT += 0.016f;
    SDL_SetRenderDrawColor(renderer, 135, 206, 235, 255);
    SDL_RenderClear(renderer);

    renderParallax(renderer, layers, camX);

    if (currentMenuState == MENU_MAIN) {
      renderTitle(renderer, titleTexture);
      for (int i = 0; i < activeButtons; i++) {
        renderButton(renderer, buttonFont, &buttons[i]);
      }
    } else if (currentMenuState == MENU_DIFFICULTY) {
      SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
      SDL_SetRenderDrawColor(renderer, 0, 0, 0, 120);
      SDL_Rect overlayRect = {0, 0, WINDOW_WIDTH, WINDOW_HEIGHT};
      SDL_RenderFillRect(renderer, &overlayRect);
      SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);

      SDL_Color titleColor = {255, 255, 255, 255};
      if (titleFont) {
        renderText(renderer, titleFont, "CHOISISSEZ VOTRE DIFFICULTE",
                   WINDOW_WIDTH / 2, 80, titleColor);
      }

      SDL_Color descColor = {200, 200, 200, 255};
      if (buttonFont) {
        renderText(renderer, buttonFont,
                   "Facile: Vitesse normale, peu de trafic", WINDOW_WIDTH / 2,
                   150, descColor);
        renderText(renderer, buttonFont, "Moyen: Vitesse rapide, trafic modéré",
                   WINDOW_WIDTH / 2, 350, descColor);
        renderText(renderer, buttonFont,
                   "Expert: Vitesse élevée, beaucoup de trafic",
                   WINDOW_WIDTH / 2, 550, descColor);
      }

      for (int i = 0; i < activeButtons; i++) {
        renderButton(renderer, buttonFont, &buttons[i]);
      }
    }

    SDL_RenderPresent(renderer);
    SDL_Delay(16);
  }

  if (backgroundMusic)
    Mix_FreeMusic(backgroundMusic);
  if (clickSound)
    Mix_FreeChunk(clickSound);
  if (hoverSound)
    Mix_FreeChunk(hoverSound);
  if (titleTexture)
    SDL_DestroyTexture(titleTexture);
  if (playTex)
    SDL_DestroyTexture(playTex);
  if (quitTex)
    SDL_DestroyTexture(quitTex);
  if (soundOnTex)
    SDL_DestroyTexture(soundOnTex);
  if (soundOffTex)
    SDL_DestroyTexture(soundOffTex);
  if (easyTex)
    SDL_DestroyTexture(easyTex);
  if (mediumTex)
    SDL_DestroyTexture(mediumTex);
  if (expertTex)
    SDL_DestroyTexture(expertTex);
  if (backTex)
    SDL_DestroyTexture(backTex);
  for (int i = 0; i < LAYER_COUNT; i++)
    if (layers[i].texture)
      SDL_DestroyTexture(layers[i].texture);
  if (buttonFont)
    TTF_CloseFont(buttonFont);
  if (titleFont)
    TTF_CloseFont(titleFont);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  Mix_CloseAudio();
  TTF_Quit();
  IMG_Quit();
  SDL_Quit();

  return (int)selectedDifficulty;
}

int main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;
  int difficulty = runMenu();
  return 0;
}