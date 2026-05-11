#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>

struct Shader {
    GLuint id;
};

Shader shader_create(const char* vertexPath, const char* fragmentPath);
void shader_use(const Shader* shader);

void shader_set_int(const Shader* shader, const char* name, bool value);
void shader_set_int(const Shader* shader, const char* name, int value);
void shader_set_float(const Shader* shader, const char* name, float value);
void shader_set_vec4(const Shader *shader, const char *name, float x, float y,
                     float z, float w);
void shader_set_mat4(const Shader *shader, const char *name, glm::mat4 value);

void shader_destroy(Shader* shader);
