#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>
#include <vector>

// Models shit

struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normals;
    glm::vec2 TexCoords;
};

struct Transform {
    glm::vec3 position;
    glm::vec3 rotation;
    glm::vec3 scale;
};

struct Entity {
    std::string modelName;
    Transform transform;
    GLuint texture;
};

struct Texture {
    unsigned int id;
    std::string type;
};

struct GpuBuffers {
    unsigned int vao, vbo, ebo;

	GpuBuffers() = default;
    ~GpuBuffers() {
        glDeleteVertexArrays(1, &vao);
        glDeleteBuffers(1, &vbo);
        glDeleteBuffers(1, &ebo);
    }

    GpuBuffers(const GpuBuffers &) = delete;
    GpuBuffers &operator=(const GpuBuffers &) = delete;

    GpuBuffers(GpuBuffers &&other) noexcept
        : vao(other.vao), vbo(other.vbo), ebo(other.ebo) {
        other.vao = 0;
        other.vbo = 0;
        other.ebo = 0;
    }

    GpuBuffers &operator=(GpuBuffers &&other) noexcept {
        if (this != &other) {
            glDeleteVertexArrays(1, &vao);
            glDeleteBuffers(1, &vbo);
            glDeleteBuffers(1, &ebo);

            vao = other.vao;
            vbo = other.vbo;
            ebo = other.ebo;

            other.vao = 0;
            other.vbo = 0;
			other.ebo = 0;
        }
		
		return *this;
    }
};

struct Mesh {
	GpuBuffers gpu;
    unsigned int indexCount;

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<Texture> textures;
};

struct Model {
    std::vector<Mesh> meshes;
};

// Models End

struct Assets {
    std::vector<Model> models;
};

struct AssetRegistry {
    std::unordered_map<std::string, Model> models;
    std::unordered_map<std::string, GLuint> textures;
};

Mesh mesh_create(const std::vector<Vertex> &vertices,
                 const std::vector<unsigned int> &indices);
void mesh_destroy(Mesh *mesh);

GLuint create_missing_texture(const int size);

GLuint load_texture(const char *path);

Model load_gltf(const std::string &path);

Model *assets_get_model(const std::string &name);
GLuint *assets_get_texture(const std::string &name);

void asset_transform(Entity &r, float x, float y, float z);

void asset_rotate(Entity &r, float x, float y, float z);

void asset_scale(Entity &r, float x, float y, float z);
