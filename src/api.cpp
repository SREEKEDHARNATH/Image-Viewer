#include "api.hpp"
#include "SDL_image.h"
#include "SDL_pixels.h"
#include "SDL_render.h"
#include "SDL_surface.h"
#include "SDL_ttf.h"
#include "app.hpp"
#include <iostream>
#include <memory>

ivImage::ivImage(){

}
ivImage::ivImage(const char* name,bool autoset){
    set(name,autoset);
}
ivImage::ivImage(Uint8 re,Uint8 g,Uint8 b,int w, int h,bool autoset){
    set(re,g,b,w,h,autoset);
}
ivImage::ivImage(SDL_Texture* t,bool autoset){
    set(t,autoset);
}
        
void ivImage::set(const char* name,bool autoset){
    auto t = IMG_LoadTexture(ivGetRenderer(), name);

    if (!t){
        std::cerr << IMG_GetError() << "\n";
        return;
    }

    ptr.reset(t,SDL_DestroyTexture);
    if (autoset){
        setD();
    }
    path=name;
}
void ivImage::set(Uint8 re,Uint8 g,Uint8 b,int w, int h,bool autoset){
    auto surf = SDL_CreateRGBSurface(0, w, h, 32, 0, 0, 0, 0);

    if (!surf){
        std::cerr << SDL_GetError() << "\n";
        return;
    }

    auto colour = SDL_MapRGB(surf->format, re, g, b);
    SDL_FillRect(surf, NULL, colour);

    auto t = SDL_CreateTextureFromSurface(ivGetRenderer(), surf);
    SDL_FreeSurface(surf);

    if (!t){
        std::cerr << SDL_GetError() << "\n";
        return;
    }

    ptr.reset(t,SDL_DestroyTexture);
    if (autoset){
        setD();
    }
}
void ivImage::set(SDL_Texture* t,bool autoset){
    if (t){
        ptr.reset(t, SDL_DestroyTexture);
        if (autoset){
            setD();
        }
    }
}
        
void ivImage::setD(){
    if (ptr.get()){
        SDL_QueryTexture(ptr.get(), NULL, NULL, &r.w, &r.h);
    }
}
void ivImage::draw(){
    if (ptr.get()){
        if (r.w==0 || r.h==0){
            SDL_RenderCopy(ivGetRenderer(), ptr.get(), NULL, NULL);
        }
        else {
            SDL_RenderCopy(ivGetRenderer(),ptr.get(),NULL,&r);
        }
    }
}
std::shared_ptr<SDL_Texture> ivImage::get(){
    return ptr;
}

ivFont::ivFont(){

}
ivFont::ivFont(const char* name, int ptsize){
    set(name,ptsize);
}
ivFont::ivFont(TTF_Font* f){
    set(f);
}
void ivFont::set(const char* name, int ptsize){
    auto f = TTF_OpenFont(name, ptsize);
    if (!f){
        std::cerr << TTF_GetError() << "\n";
        return;
    }
    ptr.reset(f,TTF_CloseFont);
}
void ivFont::set(TTF_Font* f){
    if (f){
        ptr.reset(f,TTF_CloseFont);
    }
}
std::shared_ptr<TTF_Font> ivFont::get(){
    return ptr;
}