#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Constantes
#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 800
#define SCALE 0.5f
#define LAYER_COUNT 8
#define MAX_BUTTONS 3  // PLAY, QUIT, MUTE

// États du menu
typedef enum {
    MENU_MAIN,
    MENU_OPTIONS,
    MENU_CREDITS,
    MENU_EXIT
} MenuState;

// Bouton
typedef struct {
    SDL_Rect rect;      // Hitbox pour la détection
    SDL_Rect displayRect;  // Rectangle d'affichage (peut être différent)
    char text[64];
    SDL_Color color, hoverColor;
    bool isHovered;
    int action;
    SDL_Texture *texture;
    bool useTexture;
    bool hasCustomDisplay;
} Button;

// Calque de parallaxe
typedef struct {
    SDL_Texture *texture;
    int width, height;
    float speed, offset, scale;
    int yPosition;
} ParallaxLayer;

// Audio
Mix_Music *backgroundMusic = NULL;
Mix_Chunk *clickSound = NULL, *hoverSound = NULL;
bool isMuted = false;

bool loadAudio() {
    backgroundMusic = Mix_LoadMUS("assets/musique/musique.mp3");
    if (!backgroundMusic) printf("Erreur musique: %s\n", Mix_GetError());
    clickSound = Mix_LoadWAV("assets/audio/click.wav");
    if (!clickSound)    printf("Erreur click: %s\n", Mix_GetError());
    hoverSound = Mix_LoadWAV("assets/audio/hover.wav");
    if (!hoverSound)    printf("Erreur hover: %s\n", Mix_GetError());
    return true;
}

Button createButton(int x, int y, int w, int h, const char *text, int action) {
    Button b;
    b.rect = (SDL_Rect){x,y,w,h};
    b.displayRect = (SDL_Rect){x,y,w,h};
    strcpy(b.text, text);
    b.color = (SDL_Color){70,130,180,200};
    b.hoverColor = (SDL_Color){100,149,237,220};
    b.isHovered = false;
    b.action = action;
    b.texture = NULL;
    b.useTexture = false;
    b.hasCustomDisplay = false;
    return b;
}

Button createImageButton(int x, int y, int w, int h, SDL_Texture *texture, int action) {
    Button b;
    b.rect = (SDL_Rect){x,y,w,h};
    b.displayRect = (SDL_Rect){x,y,w,h};
    strcpy(b.text, "");
    b.color = (SDL_Color){255,255,255,255};
    b.hoverColor = (SDL_Color){255,255,255,255};
    b.isHovered = false;
    b.action = action;
    b.texture = texture;
    b.useTexture = true;
    b.hasCustomDisplay = false;
    return b;
}

Button createImageButtonWithCustomHitbox(int hx, int hy, int hw, int hh,
                                        int dx, int dy, int dw, int dh,
                                        SDL_Texture *texture, int action) {
    Button b;
    b.rect = (SDL_Rect){hx, hy, hw, hh};
    b.displayRect = (SDL_Rect){dx, dy, dw, dh};
    strcpy(b.text, "");
    b.color = (SDL_Color){255,255,255,255};
    b.hoverColor = (SDL_Color){255,255,255,255};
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
        SDL_Rect dst = { r->x + (r->w-w)/2, r->y + (r->h-h)/2, w, h };
        SDL_SetTextureAlphaMod(b->texture, b->isHovered ? 220 : 255);
        SDL_RenderCopy(ren, b->texture, NULL, &dst);
    } else {
        SDL_Color col = b->isHovered ? b->hoverColor : b->color;
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(ren,0,0,0,80);
        SDL_Rect sh = {b->rect.x+2, b->rect.y+2, b->rect.w, b->rect.h};
        SDL_RenderFillRect(ren, &sh);
        SDL_SetRenderDrawColor(ren, col.r, col.g, col.b, col.a);
        SDL_RenderFillRect(ren, &b->rect);
        SDL_SetRenderDrawColor(ren,255,255,255, b->isHovered?200:150);
        SDL_RenderDrawRect(ren, &b->rect);
        if (b->isHovered) {
            SDL_SetRenderDrawColor(ren,255,255,255,30);
            SDL_Rect in = {b->rect.x+2, b->rect.y+2, b->rect.w-4, b->rect.h-4};
            SDL_RenderFillRect(ren, &in);
        }
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
        SDL_Color tc = {255,255,255,255};
        SDL_Surface *s = TTF_RenderText_Blended(font, b->text, tc);
        if (s) {
            SDL_Texture *t = SDL_CreateTextureFromSurface(ren, s);
            int tw, th; SDL_QueryTexture(t, NULL, NULL, &tw, &th);
            SDL_Rect tr = { b->rect.x + (b->rect.w-tw)/2, b->rect.y + (b->rect.h-th)/2, tw, th };
            SDL_RenderCopy(ren, t, NULL, &tr);
            SDL_DestroyTexture(t);
            SDL_FreeSurface(s);
        }
    }
}

void renderTitle(SDL_Renderer *ren, SDL_Texture *titleTexture, float t) {
    if (!titleTexture) return;
    int w,h; SDL_QueryTexture(titleTexture, NULL,NULL,&w,&h);
    float ls = 0.7f; int lw = (int)(w*ls), lh=(int)(h*ls);
    SDL_Rect dst = {(WINDOW_WIDTH-lw)/2, 35, lw, lh};
    SDL_RenderCopy(ren, titleTexture, NULL, &dst);
}

bool isMouseOverButton(Button *b, int mx, int my) {
    return mx>=b->rect.x && mx<b->rect.x+b->rect.w
        && my>=b->rect.y && my<b->rect.y+b->rect.h;
}

int runMenu() {
    SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO);
    IMG_Init(IMG_INIT_PNG|IMG_INIT_JPG);
    TTF_Init();
    Mix_OpenAudio(44100,MIX_DEFAULT_FORMAT,2,2048);

    SDL_Window *window = SDL_CreateWindow("Police Chase - Menu",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1,
        SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);

    TTF_Font *buttonFont = TTF_OpenFont("assets/fonts/button.ttf",28);
    if (!buttonFont) buttonFont = TTF_OpenFont("C:/Windows/Fonts/arial.ttf",28);

    // Chargement images et audio
    SDL_Texture *titleTexture= NULL;
    SDL_Surface *surfTitle= IMG_Load("assets/images/Logo.png");
    if (surfTitle) { titleTexture=SDL_CreateTextureFromSurface(renderer,surfTitle); SDL_FreeSurface(surfTitle); }

    SDL_Texture *playTex=NULL, *quitTex=NULL;
    SDL_Surface *surf;
    surf=IMG_Load("assets/images/play1.png"); if(surf){ playTex=SDL_CreateTextureFromSurface(renderer,surf); SDL_FreeSurface(surf);}  
    surf=IMG_Load("assets/images/Quit.png");  if(surf){ quitTex=SDL_CreateTextureFromSurface(renderer,surf);  SDL_FreeSurface(surf);}  
    SDL_Texture *soundOnTex=NULL, *soundOffTex=NULL;
    surf=IMG_Load("assets/images/ON.png");   if(surf){ soundOnTex=SDL_CreateTextureFromSurface(renderer,surf);   SDL_FreeSurface(surf);}  
    surf=IMG_Load("assets/images/OFF.png");  if(surf){ soundOffTex=SDL_CreateTextureFromSurface(renderer,surf);  SDL_FreeSurface(surf);}  
    loadAudio(); if(backgroundMusic){ Mix_PlayMusic(backgroundMusic,-1); Mix_VolumeMusic(64);}  

    // Parallax layers
    typedef struct { const char* fn; float speed, scale; int yOff; } LC;
    LC lcfg[LAYER_COUNT] = {
        {"assets/images/sky.png",0.0f,1.50f,0},
        {"assets/images/cloud_2.png",0.10f,1.00f,150},
        {"assets/images/cloud.png",0.15f,1.00f,100},
        {"assets/images/back_land_3.png",0.25f,0.80f,80},
        {"assets/images/back_land_2.png",0.30f,0.80f,60},
        {"assets/images/land.png",1.00f,1.00f,0},
        {"assets/images/building.png",0.50f,0.90f,30},
        {"assets/images/decor.png",1.00f,1.00f,10}
    };
    ParallaxLayer layers[LAYER_COUNT]; int loaded=0;
    for(int i=0;i<LAYER_COUNT;i++){
        SDL_Surface *s=IMG_Load(lcfg[i].fn);
        if(!s){ layers[i].texture=NULL; continue; }
        layers[i].texture=SDL_CreateTextureFromSurface(renderer,s);
        SDL_QueryTexture(layers[i].texture,NULL,NULL,&layers[i].width,&layers[i].height);
        layers[i].speed=lcfg[i].speed;
        layers[i].scale=lcfg[i].scale*SCALE;
        layers[i].offset=0;
        layers[i].yPosition=WINDOW_HEIGHT - (int)(layers[i].height*layers[i].scale) - lcfg[i].yOff;
        SDL_FreeSurface(s); loaded++;
    }
    printf("Parallaxe : %d/%d textures chargées\n", loaded, LAYER_COUNT);

    // Création des boutons
    Button buttons[MAX_BUTTONS];
    int sy = 520;
    // BOUTON PLAY : on le baisse un peu (20 px)
    int playY = sy - 20;
    // BOUTON QUIT
    int quitY = sy + 120;

    // PLAY
    if(playTex){
        int w,h; SDL_QueryTexture(playTex,NULL,NULL,&w,&h);
        float sc=0.18f; w=(int)(w*sc); h=(int)(h*sc);
        float hbsc=0.6f; int hbW=(int)(w*hbsc), hbH=(int)(h*hbsc);
        int dx=(WINDOW_WIDTH-w)/2, dy=playY;
        int hx=dx+(w-hbW)/2, hy=dy+(h-hbH)/2;
        buttons[0]=createImageButtonWithCustomHitbox(hx,hy,hbW,hbH, dx,dy,w,h, playTex,0);
    } else buttons[0]=createButton((WINDOW_WIDTH-280)/2, playY,280,55, "PLAY",0);

    // QUIT avec hitbox 80%
    if(quitTex){
        int w,h; SDL_QueryTexture(quitTex,NULL,NULL,&w,&h);
        float sc=0.18f; w=(int)(w*sc); h=(int)(h*sc);
        int dx=(WINDOW_WIDTH-w)/2, dy=quitY;
        float hbsc=0.8f; int hbW=(int)(w*hbsc), hbH=(int)(h*hbsc);
        int hx=dx+(w-hbW)/2, hy=dy+(h-hbH)/2;
        buttons[1]=createImageButtonWithCustomHitbox(hx,hy,hbW,hbH, dx,dy,w,h, quitTex,1);
    } else buttons[1]=createButton((WINDOW_WIDTH-280)/2, quitY,280,55,"QUIT",1);
    SDL_Texture *curSound = soundOnTex;
    if(curSound){
        int dw = 48;
        int dh;
        int tw, th; SDL_QueryTexture(curSound,NULL,NULL,&tw,&th);
        dh = (int)((float)th/tw * dw);
        int dx = WINDOW_WIDTH - dw - 20, dy = 20;
        buttons[2] = createImageButton(dx,dy,dw,dh, curSound,2);
    } else {
        buttons[2] = createButton(WINDOW_WIDTH-80,20,60,30,"SOUND",2);
    }

    bool running=true;
    float camX=0, animT=0;
    bool lastHover[MAX_BUTTONS] = {false};

    while(running){
        SDL_Event e;
        while(SDL_PollEvent(&e)){
            if(e.type==SDL_QUIT) running=false;
            if(e.type==SDL_MOUSEBUTTONDOWN && e.button.button==SDL_BUTTON_LEFT){
                int mx,my; SDL_GetMouseState(&mx,&my);
                for(int i=0;i<MAX_BUTTONS;i++){
                    if(isMouseOverButton(&buttons[i],mx,my)){
                        if(clickSound) Mix_PlayChannel(-1,clickSound,0);
                        if(buttons[i].action==0||buttons[i].action==1) running=false;
                        else if(buttons[i].action==2){
                            isMuted=!isMuted;
                            if(isMuted){ Mix_VolumeMusic(0); if(soundOffTex) buttons[2].texture=soundOffTex;
                            } else { Mix_VolumeMusic(64); if(soundOnTex) buttons[2].texture=soundOnTex; }
                        }
                    }
                }
            }
        }
        int mx,my; SDL_GetMouseState(&mx,&my);
        for(int i=0;i<MAX_BUTTONS;i++){
            bool hov=isMouseOverButton(&buttons[i],mx,my);
            if(hov && !lastHover[i] && hoverSound) Mix_PlayChannel(-1,hoverSound,0);
            buttons[i].isHovered=hov;
            lastHover[i]=hov;
        }
        camX += 0.8f; animT += 0.016f;
        SDL_SetRenderDrawColor(renderer,135,206,235,255);
        SDL_RenderClear(renderer);
        for(int i=0;i<LAYER_COUNT;i++){
            if(!layers[i].texture) continue;
            int sw=(int)(layers[i].width*layers[i].scale);
            int sh=(int)(layers[i].height*layers[i].scale);
            if(layers[i].speed>0) layers[i].offset = fmodf(camX*layers[i].speed, (float)sw);
            int reps = layers[i].speed==0 ? 1 : (WINDOW_WIDTH/sw)+3;
            for(int j=-1;j<reps;j++){
                SDL_Rect dst = {(int)(-layers[i].offset)+j*sw, layers[i].yPosition, sw, sh};
                if(dst.x+dst.w>0 && dst.x<WINDOW_WIDTH)
                    SDL_RenderCopy(renderer, layers[i].texture, NULL, &dst);
            }
        }
        renderTitle(renderer, titleTexture, animT);
        for(int i=0;i<MAX_BUTTONS;i++) renderButton(renderer, buttonFont, &buttons[i]);
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    // Cleanup
    if(backgroundMusic) Mix_FreeMusic(backgroundMusic);
    if(clickSound) Mix_FreeChunk(clickSound);
    if(hoverSound) Mix_FreeChunk(hoverSound);
    if(titleTexture) SDL_DestroyTexture(titleTexture);
    if(playTex) SDL_DestroyTexture(playTex);
    if(quitTex) SDL_DestroyTexture(quitTex);
    if(soundOnTex) SDL_DestroyTexture(soundOnTex);
    if(soundOffTex) SDL_DestroyTexture(soundOffTex);
    for(int i=0;i<LAYER_COUNT;i++) if(layers[i].texture) SDL_DestroyTexture(layers[i].texture);
    if(buttonFont) TTF_CloseFont(buttonFont);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    Mix_CloseAudio();
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    return 0;
}

int main(int argc, char *argv[]) {
    (void)argc; (void)argv;
    return runMenu();
}
