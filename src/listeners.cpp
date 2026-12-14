#include "listeners.hpp"
#include "SDL_events.h"
#include "SDL_keycode.h"
#include "SDL_mouse.h"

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

bool buttons[3]={false};
bool prvbuttons[3]={false};
int x=0,y=0;
float scrlx=0,scrly=0;

void ivMReg(SDL_MouseMotionEvent m){
    x=m.x;
    y=m.y;
}
void ivMReg(SDL_MouseWheelEvent w){
    scrlx=w.preciseX;
    scrly=w.preciseY;

    if (w.direction == SDL_MOUSEWHEEL_FLIPPED){
        scrlx*=-1;
        scrly*=-1;
    }
}
void ivMReg(SDL_MouseButtonEvent b){
    if (b.button > 0 && b.button < 4){
        buttons[b.button-1]=(b.state==SDL_PRESSED);
    }
}
bool ivMIsPressed(int b){
    if (b > 0 && b < 4){
        return (buttons[b-1] && !prvbuttons[b-1]);
    }
    return false;
}
bool ivMIsDown(int b){
    if (b > 0 && b < 4){
        return buttons[b-1];
    }
    return false;
}
int ivMGetX(){
    return x;
}
int ivMGetY(){
    return y;
}
float ivMGetScrlX(){
    return scrlx;
}
float ivMGetScrlY(){
    return scrly;
}
void ivMUpdate(){
    for (int i=0;i<3;i++){
        prvbuttons[i]=buttons[i];
    }
    scrlx=0;
    scrly=0;
}