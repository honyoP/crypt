#include "assets.h"
#include "tiny_gltf.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <cstddef>
#include <glad/glad.h>

Mesh mesh_create(const std::vector<Vertex> &vertices,
                 const std::vector<unsigned int> &indices) {
    Mesh mesh{};

	mesh.indexCount = indices.size();

    // VAO
    glGenVertexArrays(1, &mesh.gpu.vao);
    glBindVertexArray(mesh.gpu.vao);

    // VBO
    glGenBuffers(1, &mesh.gpu.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.gpu.vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex),
                 vertices.data(), GL_STATIC_DRAW);

    // EBO
    glGenBuffers(1, &mesh.gpu.ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.gpu.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int),
                 indices.data(), GL_STATIC_DRAW);

    // describing the layout of Vertex position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (void *)offsetof(Vertex, Position));
    glEnableVertexAttribArray(0);

    // Normals

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (void *)offsetof(Vertex, Normals));
    glEnableVertexAttribArray(1);

    // UV coords

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (void *)offsetof(Vertex, TexCoords));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0); // unbind cleanup

    return mesh;
}

Model load_gltf(const std::string &path) {
    tinygltf::Model gltf;
    tinygltf::TinyGLTF loader;
    std::string err, warn;

    bool ok = loader.LoadBinaryFromFile(&gltf, &err, &warn, path);
    if (!ok) {
        SDL_Log("glTF load failed: %s\n", err.c_str());
        return {};
    }

    Model model;

    for (const auto &gltfMesh : gltf.meshes) {
        for (const auto &primitive : gltfMesh.primitives) {
            std::vector<Vertex> vertices;
            std::vector<unsigned int> indices;

            const auto &posAccessor =
                gltf.accessors.at(primitive.attributes.at("POSITION"));
            const auto &posView = gltf.bufferViews.at(posAccessor.bufferView);
            const auto &buffer = gltf.buffers.at(posView.buffer);

            const float *data = reinterpret_cast<const float *>(
                buffer.data.data() + posView.byteOffset +
                posAccessor.byteOffset);

            int count = posAccessor.count;

            vertices.resize(count);
            for (int i = 0; i < count; i++) {
                vertices[i].Position = glm::vec3(
                    data[i * 3 + 0], data[i * 3 + 1], data[i * 3 + 2]);
            }

            if (primitive.attributes.count("TEXCOORD_0")) {
                const auto &uvAccessor =
                    gltf.accessors.at(primitive.attributes.at("TEXCOORD_0"));
                const auto &uvView = gltf.bufferViews.at(uvAccessor.bufferView);
                const auto &uvBuffer = gltf.buffers.at(uvView.buffer);

                const float *uvData = reinterpret_cast<const float *>(
                    uvBuffer.data.data() + uvView.byteOffset +
                    uvAccessor.byteOffset);

                for (int i = 0; i < count; i++) {
                    vertices[i].TexCoords =
                        glm::vec2(uvData[i * 2 + 0], uvData[i * 2 + 1]);
                }
            }

            const auto &idxAccessor = gltf.accessors.at(primitive.indices);
            const auto &idxView = gltf.bufferViews.at(idxAccessor.bufferView);
            const auto &idxBuffer = gltf.buffers.at(idxView.buffer);

            const void *idxData = idxBuffer.data.data() + idxView.byteOffset +
                                  idxAccessor.byteOffset;

            for (size_t i = 0; i < idxAccessor.count; i++) {
                if (idxAccessor.componentType ==
                    TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT) {
                    const uint16_t *buf = (uint16_t *)idxData;
                    indices.push_back(buf[i]);
                } else {
                    const uint32_t *buf = (uint32_t *)idxData;
                    indices.push_back(buf[i]);
                }
            }

            Mesh mesh = mesh_create(vertices, indices);
            model.meshes.push_back(std::move(mesh));
        }
    }

    return model;
}

GLuint create_missing_texture(const int size) {

    unsigned char pixels[size * size * 4];

    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            int i = (y * size + x) * 4;

            // simple checker pattern
            bool checker = (x + y) % 2 == 0;

            if (checker) {
                // bright magenta
                pixels[i + 0] = 255;
                pixels[i + 1] = 0;
                pixels[i + 2] = 255;
                pixels[i + 3] = 255;
            } else {
                // black
                pixels[i + 0] = 0;
                pixels[i + 1] = 0;
                pixels[i + 2] = 0;
                pixels[i + 3] = 255;
            }
        }
    }

    GLuint tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size, size, 0, GL_RGBA,
                 GL_UNSIGNED_BYTE, pixels);

    // no mipmaps needed for debug texture (but safe if you want them)
    glGenerateMipmap(GL_TEXTURE_2D);

    // make it crisp instead of blurry
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    // optional: repeat so it tiles nicely
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    return tex;
}

GLuint load_texture(const char *path) {
    GLuint t;
    SDL_Surface *surf = IMG_Load(path);
    if (!surf) {
        SDL_Log("IMG_load failed: %s\n", SDL_GetError());
        t = create_missing_texture(8);
    } else {
        // SDL uses BGR internally, OpenGL wants RGB — flip it
        SDL_Surface *converted =
            SDL_ConvertSurface(surf, SDL_PIXELFORMAT_RGBA32);
        SDL_DestroySurface(surf);

        SDL_FlipSurface(converted, SDL_FLIP_VERTICAL);

        // Upload to GPU
        glGenTextures(1, &t);
        glBindTexture(GL_TEXTURE_2D, t);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                        GL_NEAREST_MIPMAP_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, converted->w, converted->h, 0,
                     GL_RGBA, GL_UNSIGNED_BYTE, converted->pixels);
        glGenerateMipmap(GL_TEXTURE_2D);
        SDL_DestroySurface(converted);
    }

    return t;
}

Model *assets_get_mesh(AssetRegistry a, const std::string &name) {
    return a.models.contains(name) ? &a.models.at(name) : nullptr;
}
GLuint *assets_get_texture(AssetRegistry a, const std::string &name) {
    return a.textures.contains(name) ? &a.textures.at(name) : nullptr;
}

void asset_transform(Entity &r, float x, float y, float z) {
    r.transform.position[0] = x;
    r.transform.position[1] = y;
    r.transform.position[2] = z;
}

void asset_rotate(Entity &r, float x, float y, float z) {
    r.transform.rotation[0] = x;
    r.transform.rotation[1] = y;
    r.transform.rotation[2] = z;
}

void asset_scale(Entity &r, float x, float y, float z) {
    r.transform.scale[0] = x;
    r.transform.scale[1] = y;
    r.transform.scale[2] = z;
}
