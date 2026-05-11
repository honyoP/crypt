#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <glad/glad.h>

#include <string>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "camera.h"
#include "engine/assets.h"
#include "engine/engine.h"
#include "engine/scene/scene.h"
#include "engine/shader.h"
#include "engine/util.h"
#include "input.h"

int W = 800, H = 600;

void render_mesh(Engine *r, const Mesh *mesh) {
    glBindVertexArray(mesh->gpu.vao);
    glDrawElements(GL_TRIANGLES, mesh->indexCount, GL_UNSIGNED_INT, 0);
}

void render(Engine *r, const Scene &scene, const AssetRegistry &assets) {
    shader_use(&r->shader);

    for (const Entity &obj : scene.objects) {
        glm::mat4 model = glm::mat4(1.0f);
        const Model &modelData = assets.models.at(obj.modelName);

        model = glm::translate(model, obj.transform.position);

        model = glm::rotate(model, glm::radians(obj.transform.rotation.x),
                            glm::vec3(1.0f, 0.0f, 0.0f));

        model = glm::rotate(model, glm::radians(obj.transform.rotation.y),
                            glm::vec3(0.0f, 1.0f, 0.0f));

        model = glm::rotate(model, glm::radians(obj.transform.rotation.z),
                            glm::vec3(0.0f, 0.0f, 1.0f));

        model = glm::scale(model, obj.transform.scale);

        shader_set_mat4(&r->shader, "model", model);

        // setting the active texture
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, obj.texture);
        shader_set_int(&r->shader, "tex", 0);

        for (const Mesh &mesh : modelData.meshes) {
            render_mesh(r, &mesh);
        }
    }
}

int main() {

    // Phase 1: initialization of the program
    // Initializing SDL windowing and OpenGL context
    Engine engine;
    AssetRegistry assets;
    Scene scene;
    engine = init_engine(W, H);

    // OpenGL

    // Loading file and returning its value as std::string
    const std::string vert_src = load_file("shaders/vertex.glsl");
    const std::string frag_src = load_file("shaders/fragment.glsl");

    Shader shader = shader_create(vert_src.c_str(), frag_src.c_str());


    engine.shader = shader;

    // Lock mouse
    SDL_SetWindowRelativeMouseMode(engine.window, true);

    float rotation = 0.0f;
    Uint64 last = SDL_GetTicks();

    Camera camera = camera_init();

    float yaw = -90.0f;
    float pitch = 0.0f;
    const float sensitivity = 0.1f;

    const float cameraSpeed = 2.5f;

    bool running = true;
    bool wireframe = false;
    bool rainbow = false;

    // Phase 2: The loop program
    while (running) {
        // Processing deltaTime
        Uint64 now = SDL_GetPerformanceCounter();
        float dt = (now - last) / (float)SDL_GetPerformanceFrequency();
        last = now;

        // 1. Input
        InputState i = process_input();
        yaw += i.mouseXRel * sensitivity;
        pitch -= i.mouseYRel * sensitivity;

        pitch = glm::clamp(pitch, -89.0f, 89.0f);

        glm::vec3 direction;
        direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        direction.y = sin(glm::radians(pitch));
        direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

        camera.front = glm::normalize(direction);

        if (i.quit)
            running = false;
        if (i.wireframe)
            wireframe = !wireframe;
        if (i.rainbow)
            rainbow = !rainbow;

        const bool *keys = SDL_GetKeyboardState(NULL);

        if (keys[SDL_SCANCODE_W])
            camera.pos += camera.front * cameraSpeed * dt;
        if (keys[SDL_SCANCODE_S])
            camera.pos -= camera.front * cameraSpeed * dt;
        if (keys[SDL_SCANCODE_A])
            camera.pos -= glm::normalize(glm::cross(camera.front, camera.up)) *
                          cameraSpeed * dt;
        if (keys[SDL_SCANCODE_D])
            camera.pos += glm::normalize(glm::cross(camera.front, camera.up)) *
                          cameraSpeed * dt;

        // 2. Update
        // update();

        float timeValue = SDL_GetTicks() / 1000.0f; // convert to seconds
        float r = (sin(timeValue * 2.0f + 0.0f) * 0.5f) + 0.5f;
        float g = (sin(timeValue * 2.0f + 2.094f) * 0.5f) + 0.5f; // 2π/3
        float b = (sin(timeValue * 2.0f + 4.188f) * 0.5f) + 0.5f; // 4π/3

        float size = (sin(timeValue * 2.0f + 0.0f) * 0.5f) + 0.5f;
        float chan_pos = (sin(timeValue * 2.0f + 0.0f) * 0.5f) + 0.5f;

        rotation += 45.0f * dt; // 45 degrees per second

        // 3. Render

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        if (wireframe)
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        else
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

        shader_use(&shader);

        // TEMP Testing Start
        if (rainbow)
            shader_set_vec4(&shader, "changingColors", r, g, b, 1.0f);
        else
            shader_set_vec4(&shader, "changingColors", 1.0f, 1.0f, 1.0f, 1.0f);


        // View — camera sitting back at Z=3 looking at origin

        // TEMP Testing End

        glm::mat4 view =
            glm::lookAt(camera.pos, camera.pos + camera.front, camera.up);

        // Projection
        glm::mat4 proj =
            glm::perspective(glm::radians(70.0f), (float)W / H, 0.1f, 100.0f);

        // shader_set_mat4(&shader, "model", model);
        shader_set_mat4(&shader, "view", view);
        shader_set_mat4(&shader, "projection", proj);

        render(&engine, scene, assets);

        SDL_GL_SwapWindow(engine.window);
    }

    // Phase 3: Shutdown of the application

    engine_quit(&engine);

    return 0;
}
