#include "api.hpp"
#include "SDL_error.h"
#include "SDL_image.h"
#include "SDL_pixels.h"
#include "SDL_render.h"
#include "SDL_surface.h"
#include "SDL_ttf.h"
#include "app.hpp"
#include <format>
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
        std::cerr << std::format("\033[31m{}\033[0m",SDL_GetError()) << "\n";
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
        std::cerr << std::format("\033[31m{}\033[0m",SDL_GetError()) << "\n";
        return;
    }

    auto colour = SDL_MapRGB(surf->format, re, g, b);
    SDL_FillRect(surf, NULL, colour);

    auto t = SDL_CreateTextureFromSurface(ivGetRenderer(), surf);
    SDL_FreeSurface(surf);

    if (!t){
        std::cerr << std::format("\033[31m{}\033[0m",SDL_GetError()) << "\n";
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
        std::cerr << std::format("\033[31m{}\033[0m",SDL_GetError()) << "\n";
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

ivText::ivText(ivFont&f, const char* txt,SDL_Color fg){
    set(f,txt,fg);
}
void ivText::set(ivFont&f, const char* txt,SDL_Color fg){
    if (std::string(txt).empty()){
        std::cerr << std::format("\033[31m{}\033[0m","in ivText txt arg cant be empty\n") << "\n";
        return;
    }
    auto surf = TTF_RenderUTF8_Blended(f.get().get(), txt, fg);
    if (!surf){
        std::cerr << std::format("\033[31m{}\033[0m",SDL_GetError()) << "\n";
        return;
    }
    auto t =SDL_CreateTextureFromSurface(ivGetRenderer(),surf);
    SDL_FreeSurface(surf);
    if (!t){
        std::cerr << std::format("\033[31m{}\033[0m",SDL_GetError()) << "\n";
        return;
    }
    i.set(t);
    text=txt;
}
void ivText::draw(){
    i.draw();
}
std::string ivText::getText(){
    return text;
}