#pragma once
#include "SDL_render.h"
#include "SDL_video.h"

void ivRun(int argc,char** argv);
void ivQuit();
SDL_Window* ivGetWindow();
SDL_Renderer* ivGetRenderer();
int ivGetW();
int ivGetH();