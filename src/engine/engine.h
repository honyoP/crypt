#pragma once

#include <SDL3/SDL.h>
#include "shader.h"

struct Engine {
    Shader shader;
    SDL_Window *window;
	SDL_GLContext glContext;
};

Engine init_engine(int W, int H);

void engine_quit(Engine *e);

void renderer_destroy(Engine *e);
