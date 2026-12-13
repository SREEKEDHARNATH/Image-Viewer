#include "app.hpp"
#include "SDL.h"
#include "SDL_error.h"
#include "SDL_events.h"
#include "SDL_keycode.h"
#include "SDL_mouse.h"
#include "SDL_render.h"
#include "SDL_stdinc.h"
#include "SDL_timer.h"
#include "SDL_video.h"
#include "SDL_image.h"
#include "SDL_ttf.h"
#include "api.hpp"
#include "listeners.hpp"
#include <iostream>
#include <string>
#include <format>
#include <vector>

SDL_Window* window;
SDL_Renderer* renderer;
std::string title="Image Viewer";
int w=-1;
int h=-1;

std::vector<ivImage> img;
size_t j=0;

void setwindowasimage(std::string& msg){
    if (img[j-1].get().get()){
        title=std::format("[{}/{}] {}",j, img.size(), msg);
        w=img[j-1].r.w;
        h=img[j-1].r.h;
        SDL_SetWindowSize(window, w, h);
        SDL_SetWindowTitle(window, title.c_str());
    }
}
bool init(int argc,char** argv){
    int img_flags = IMG_INIT_JPG | IMG_INIT_PNG;
    if (SDL_Init(SDL_INIT_EVERYTHING)){
        return false;
    }
    if ((IMG_Init(img_flags) & img_flags) != img_flags){
        return false;
    }
    if (TTF_Init()){
        return false;
    }
    SDL_DisplayMode dm;
    if (SDL_GetDesktopDisplayMode(0, &dm)){
        return false;
    }
    w=dm.w;
    h=dm.h;
    if (!(window = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED, ivGetW(), ivGetH(), SDL_WINDOW_HIDDEN))){
        return false;
    }
    if (!(renderer=SDL_CreateRenderer(window, -1,0))){
        return false;
    }
    bool hidewarnings=false;
    for (int i=1;i<argc;i++){
        std::string msg = argv[i];
        if (msg.size() > 3){
            if (msg == "-nowarn"){
                hidewarnings=true;
            }
            else {
                j++;
                img.emplace_back(msg.c_str());
                if ((img[j-1].r.w > w || img[j-1].r.h > h) && !hidewarnings){
                    std::cerr << std::format("\n\n\033[1;33mWarning\033[0m\n--------\nImage {}:- {}, Size:- (Width - {}px, Height - {}px).\n\033[1mHas size greater than your screen resolution\033[0m so shrinking it to fit\n\n\n",j,msg,img[j-1].r.w,img[j-1].r.h);
                }
                while (img[j-1].r.w > w || img[j-1].r.h > h){
                    img[j-1].r.w/=1.1;
                    img[j-1].r.h/=1.1;
                }
                if ((i+1) == argc){
                    setwindowasimage(msg);
                }
            }
        }
    }
    SDL_SetWindowResizable(window, SDL_TRUE);
    return true;
}

void centreimage(){
    if (j!=0){
        auto& r = img[j-1].r;
        int diffw=(w-r.w)/2;
        int diffh=(h-r.h)/2;
        
        r.x=0;
        r.y=0;
        r.x += diffw;
        r.y += diffh;
    }
}

void ivRun(int argc,char** argv){
    if (!init(argc,argv)){
        std::cerr << std::format("\033[31m{}\033[0m",SDL_GetError()) << "\n";
        return;
    }

    SDL_Event e;
    bool running=true;
    float zoomfactor=1;
    ivImage bg("assets/bg-img.png");
    bg.r.w*=3;
    bg.r.h*=3;
    ivFont font("assets/font.ttf",16);
    ivText t(font,"ZoomFactor:- 0",{121,255,0,255});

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
        SDL_GetWindowSize(window, &w, &h);
        if (ivKIsPressed(SDLK_ESCAPE)){
            running=false;
        }
        SDL_RenderClear(ivGetRenderer());
        
        auto initalr = bg.r;
        int curx=0,cury=0;
        while (cury < h){
            bg.r.x=curx;
            bg.r.y=cury;
            bg.draw();
            curx+=bg.r.w;
            if (curx > w){
                curx=0;
                cury+=bg.r.h;
            }
        }
        bg.r=initalr;

        if (j != 0){
            bool shift = ivKIsDown(SDLK_LSHIFT) || ivKIsDown(SDLK_RSHIFT);
            if (ivKIsPressed(SDLK_RIGHT) || (ivMIsPressed(SDL_BUTTON_LEFT) && shift)){
                j++;
                if (j > img.size()){
                    j--;
                }
                else {
                    setwindowasimage(img[j-1].path);
                }
            }
            if (ivKIsPressed(SDLK_LEFT) || (ivMIsPressed(SDL_BUTTON_RIGHT) && shift)){
                j--;
                if (j < 1){
                    j++;
                }
                else {
                    setwindowasimage(img[j-1].path);
                }
            }
            if (ivKIsDown(SDLK_UP)){
                if (zoomfactor < 10){
                    zoomfactor += (shift ? 0.1 : 0.01);
                }
            }
            if (ivKIsDown(SDLK_DOWN)){
                if (zoomfactor > (shift ? 0.5 : 0.1)){
                    zoomfactor -= (shift ? 0.1 : 0.01);
                }
            }
            if (ivKIsPressed(SDLK_r) || ivMIsPressed(SDL_BUTTON_MIDDLE)){
                zoomfactor=1;
            }
            if (ivKIsPressed(SDLK_c)){
                centreimage();
            }
            if (ivKIsPressed(SDLK_b)){
                static bool b=false;
                SDL_SetWindowBordered(window, (SDL_bool)b);
                b=!b;
            }
            if (ivKIsPressed(SDLK_f)){
                static bool f=false;
                SDL_SetWindowFullscreen(window, (SDL_bool)f);
                f=!f;
            }
            auto r = img[j-1].r;
            img[j-1].r.w*=zoomfactor;
            img[j-1].r.h*=zoomfactor;
            img[j-1].draw();
            img[j-1].r=r;
            if (std::stof(t.getText().substr(13)) != zoomfactor){
                t.set(font,std::format("ZoomFactor:- {:.1f}",zoomfactor).c_str(),{121,255,0,255});
            }
            t.draw();
        }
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
    TTF_Quit();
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