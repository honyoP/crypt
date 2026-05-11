#pragma once

struct InputState {
    bool quit;
    bool wireframe;
    bool img_change;
    bool rainbow;

    float mouseXRel;
    float mouseYRel;
};

InputState process_input();
