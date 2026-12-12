#include "app.hpp"
#include "SDL.h"
#include "SDL_error.h"
#include "SDL_events.h"
#include "SDL_render.h"
#include "SDL_shape.h"
#include "SDL_timer.h"
#include "SDL_video.h"
#include "SDL_image.h"
#include "api.hpp"
#include "listeners.hpp"
#include <iostream>
#include <string>
#include <format>

SDL_Window* window;
SDL_Renderer* renderer;
int w=1280;
int h=720;
std::string title="Image Viewer";

ivImage img;

bool init(int argc,char** argv){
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
    int j=0;
    for (int i=1;i<argc;i++){
        std::string msg = argv[i];
        if (msg.size() > 3){
            j++;
            img.set(msg.c_str());
            title=std::format("[1/{}] {}", j, msg);
        }
    }
    if (img.get().get()){
        w=img.r.w;
        h=img.r.h;
        SDL_SetWindowSize(window, w, h);
        SDL_SetWindowMaximumSize(window, w+200, h+200);
        SDL_SetWindowTitle(window, title.c_str());
    }
    SDL_SetWindowMinimumSize(window, 200, 200);
    SDL_SetWindowResizable(window, SDL_TRUE);
    return true;
}

void ivRun(int argc,char** argv){
    if (!init(argc,argv)){
        std::cerr << SDL_GetError() << "\n";
        return;
    }

    SDL_Event e;
    bool running=true;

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
        img.draw();
        SDL_RenderPresent(ivGetRenderer());

        ivKUpdate();
        ivMUpdate();
        SDL_Delay(16);
    }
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