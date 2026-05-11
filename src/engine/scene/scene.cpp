#include "scene.h"

#include <vector>

Scene scene_load() {
    Scene s;
    return s;
}

void scene_destroy(Scene *scene) { scene->objects.clear(); }
