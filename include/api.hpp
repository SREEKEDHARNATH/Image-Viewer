#pragma once

#include "SDL_pixels.h"
#include "SDL_render.h"
#include "SDL_ttf.h"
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

class ivFont{
    std::shared_ptr<TTF_Font> ptr;
    public:
        ivFont();
        ivFont(const char* name, int ptsize=32);
        ivFont(TTF_Font* f);
        void set(const char* name, int ptsize=32);
        void set(TTF_Font* f);
        std::shared_ptr<TTF_Font> get();
};

class ivText{
    std::string text;
    public:
        ivImage i;
        ivText(ivFont&f, const char* txt,SDL_Color fg={255,255,255,255});
        void set(ivFont&f, const char* txt,SDL_Color fg={255,255,255,255});
        void draw();
        std::string getText();
};