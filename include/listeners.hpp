#pragma once
#include "SDL_events.h"
#include "SDL_keycode.h"

void ivKReg(SDL_KeyboardEvent k);
bool ivKIsPressed(SDL_KeyCode k);
bool ivKIsPressed(SDL_Scancode sc);
bool ivKIsDown(SDL_KeyCode k);
bool ivKIsDown(SDL_Scancode sc);
void ivKUpdate();