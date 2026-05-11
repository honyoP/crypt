#include <SDL3/SDL.h>
#include <glad/glad.h>
#include "engine.h"

Engine init_engine(int W, int H) {
	Engine r;
    SDL_Init(SDL_INIT_VIDEO);

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,
                        SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS,
                        SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);

    SDL_Window *window = SDL_CreateWindow("penguin3D", W, H, SDL_WINDOW_OPENGL);
    SDL_GLContext ctx = SDL_GL_CreateContext(window);
    SDL_GL_MakeCurrent(window, ctx);
    gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress);

    glEnable(GL_DEPTH_TEST);

    SDL_GetWindowSizeInPixels(window, &W, &H);
    glViewport(0, 0, W, H);

    r.window = window;
    r.glContext = ctx;

	return r;
}

void engine_quit(Engine *e) {
	    renderer_destroy(e);

    SDL_GL_DestroyContext(e->glContext);
    SDL_DestroyWindow(e->window);
    SDL_Quit();
}

void renderer_destroy(Engine *e) { shader_destroy(&e->shader); }
