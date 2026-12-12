#include "listeners.hpp"
#include "SDL_events.h"
#include "SDL_keycode.h"

bool keys[SDL_NUM_SCANCODES]={false};
bool prvkeys[SDL_NUM_SCANCODES]={false};

void ivKReg(SDL_KeyboardEvent k){
    if (k.keysym.scancode > 0 && k.keysym.scancode < SDL_NUM_SCANCODES){
        keys[k.keysym.scancode]=(k.state==SDL_PRESSED);
    }
}
bool ivKIsPressed(SDL_KeyCode k){
    return ivKIsPressed(SDL_GetScancodeFromKey(k));
}
bool ivKIsPressed(SDL_Scancode sc){
    if (sc > 0 && sc < SDL_NUM_SCANCODES){
        return (keys[sc] && !prvkeys[sc]);
    }
    return false;
}
bool ivKIsDown(SDL_KeyCode k){
    return ivKIsDown(SDL_GetScancodeFromKey(k));
}
bool ivKIsDown(SDL_Scancode sc){
    if (sc > 0 && sc < SDL_NUM_SCANCODES){
        return keys[sc];
    }
    return false;
}
void ivKUpdate(){
    for (int i=0;i<SDL_NUM_SCANCODES;i++){
        prvkeys[i]=keys[i];
    }
}