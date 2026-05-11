#include <string>
#include <sstream>
#include <fstream>
#include <SDL3/SDL.h>
#include "util.h"

std::string load_file(const char *path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        SDL_Log("Failed to open file: %s", path);
        return "";
    }
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}
