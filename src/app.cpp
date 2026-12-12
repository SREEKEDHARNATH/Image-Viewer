#include "app.hpp"
#include "SDL.h"
#include "SDL_error.h"
#include "SDL_events.h"
#include "SDL_render.h"
#include "SDL_timer.h"
#include "SDL_video.h"
#include "SDL_image.h"
#include "api.hpp"
#include "listeners.hpp"
#include <iostream>
#include <string>

bool init();
void ivRun(){
    if (!init()){
        std::cerr << SDL_GetError() << "\n";
        return;
    }

    SDL_Event e;
    bool running=true;

    ivImage i(255,0,0);
    SDL_ShowWindow(ivGetWindow());
    while (running){
        while (SDL_PollEvent(&e)){
            switch (e.type){
                case SDL_QUIT:
                    running=false;
                    break;
                case SDL_KEYUP:
                case SDL_KEYDOWN:
                    ivKReg(e.key);
                    break;
                case SDL_MOUSEMOTION:
                    ivMReg(e.motion);
                    break;
                case SDL_MOUSEWHEEL:
                    ivMReg(e.wheel);
                    break;
                case SDL_MOUSEBUTTONUP:
                case SDL_MOUSEBUTTONDOWN:
                    ivMReg(e.button);
                    break;
            }
        }

        if (ivKIsPressed(SDLK_ESCAPE)){
            running=false;
        }
        SDL_RenderClear(ivGetRenderer());
        i.draw();
        SDL_RenderPresent(ivGetRenderer());

        ivKUpdate();
        ivMUpdate();
        SDL_Delay(16);
    }
}

SDL_Window* window;
SDL_Renderer* renderer;
int w=1280;
int h=720;
std::string title="Image Viewer";

bool init(){
    int img_flags = IMG_INIT_JPG | IMG_INIT_PNG;
    if (SDL_Init(SDL_INIT_EVERYTHING)){
        return false;
    }
    if ((IMG_Init(img_flags) & img_flags) != img_flags){
        return false;
    }
    if (!(window = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED, ivGetW(), ivGetH(), SDL_WINDOW_HIDDEN))){
        return false;
    }
    if (!(renderer=SDL_CreateRenderer(window, -1,0))){
        return false;
    }
    return true;
}
void ivQuit(){
    if (renderer){
        SDL_DestroyRenderer(renderer);
    }
    if (window){
        SDL_DestroyWindow(window);
    }
    IMG_Quit();
    SDL_Quit();
}
SDL_Window* ivGetWindow(){
    return window;
}
SDL_Renderer* ivGetRenderer(){
    return renderer;
}
int ivGetW(){
    return w;
}
int ivGetH(){
    return h;
}