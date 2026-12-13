#pragma once

#include "SDL_render.h"
#include <memory>
class ivImage{
    std::shared_ptr<SDL_Texture> ptr;
    public:
        std::string path="";
        SDL_Rect r={0,0,0,0};
        ivImage();
        ivImage(const char* name,bool autoset=true);
        ivImage(Uint8 re ,Uint8 g,Uint8 b,int w=32, int h=32,bool autoset=true);
        ivImage(SDL_Texture* t,bool autoset=true);
        
        void set(const char* name,bool autoset=true);
        void set(Uint8 re,Uint8 g,Uint8 b,int w=32, int h=32,bool autoset=true);
        void set(SDL_Texture* t,bool autoset=true);
        
        void setD();
        void draw();
        std::shared_ptr<SDL_Texture> get();
};