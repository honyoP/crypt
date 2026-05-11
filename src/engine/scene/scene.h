#pragma once
#include "../assets.h"
#include <string>
#include <vector>

enum class TokenType {
    Identifier,
    String,
    Number,
    LBrace,
    RBrace,
    Equals,
    EndOfFile
};

struct Token {
    TokenType type;
    std::string value;  // optional (only for identifiers/strings/numbers)
};

struct Scene {
    std::vector<Entity> objects;
};

struct EntityDescription {};

void scene_destroy(Scene *scene);

void parse_scene(const std::string &text, Scene &scene);

void save_scene(const Scene &scene, const char *out);
std::vector<std::string> split(const std::string &line);
