#include "engine/shader.h"
#include "glm/gtc/type_ptr.hpp"
#include <SDL3/SDL.h>

GLuint compile_shader(GLenum type, const char *src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);

    // Error checking
    GLint ok;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetShaderInfoLog(s, 512, nullptr, log);
        SDL_Log("Shader compile error: %s", log);
    }

    return s;
}

Shader shader_create(const char* vert_src, const char* frag_src) {
    Shader shader;

	    // Compiling the string shaders
    GLuint vs = compile_shader(GL_VERTEX_SHADER, vert_src);
    GLuint fs = compile_shader(GL_FRAGMENT_SHADER, frag_src);
    shader.id = glCreateProgram();

    // Attaching shaders to the program
    glAttachShader(shader.id, vs);
    glAttachShader(shader.id, fs);
    glLinkProgram(shader.id);

    // Error checking
    GLint linking_ok;
    glGetShaderiv(shader.id, GL_COMPILE_STATUS, &linking_ok);
    if (!linking_ok) {
        char log[512];
        glGetProgramInfoLog(shader.id, 512, nullptr, log);
        SDL_Log("Shader compile error: %s", log);
    }

    // Cleanup of unused shaders, shaders are already uploaded to the GPU, no
    // need to have them on CPU ram
    glDeleteShader(fs);
    glDeleteShader(vs);

	return shader;
}

void shader_use(const Shader *shader) {
	glUseProgram(shader->id);
}

void shader_set_bool(const Shader *shader, const char *name, bool value) {
    GLint loc = glGetUniformLocation(shader->id, name);
	glUniform1i(loc, value);
}

void shader_set_float(const Shader *shader, const char *name, float value) {
    GLint loc = glGetUniformLocation(shader->id, name);
	glUniform1f(loc, value);
}

void shader_set_int(const Shader *shader, const char *name, int value) {
    GLint loc = glGetUniformLocation(shader->id, name);
	glUniform1i(loc, value);
}

void shader_set_vec4(const Shader *shader, const char *name, float x, float y, float z, float w) {
    GLint loc = glGetUniformLocation(shader->id, name);
	glUniform4f(loc, x, y, z, w);
}

void shader_set_mat4(const Shader *shader, const char *name, glm::mat4 value) {
    GLint loc = glGetUniformLocation(shader->id, name);
    glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(value));
}

void shader_destroy(Shader *shader) {
    glDeleteProgram(shader->id);
}
