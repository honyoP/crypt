#include <SDL3/SDL.h>
#include "input.h"

InputState process_input() {
    InputState s = {};
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_EVENT_QUIT)
            s.quit = true;
        if (e.type == SDL_EVENT_MOUSE_MOTION) {
            s.mouseXRel += e.motion.xrel;
            s.mouseYRel += e.motion.yrel;
        }
        if (e.type == SDL_EVENT_KEY_DOWN) {
            if (e.key.key == SDLK_ESCAPE)
                s.quit = true;
            if (e.key.key == SDLK_TAB)
                s.wireframe = !s.wireframe;
            if (e.key.key == SDLK_E)
                s.img_change = !s.img_change;
            if (e.key.key == SDLK_R)
                s.rainbow = !s.rainbow;
        }
    }

    return s;
}
