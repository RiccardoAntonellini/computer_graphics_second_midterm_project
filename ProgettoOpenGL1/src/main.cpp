#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <algorithm>
#include <exception>
#include <iostream>

#include "Scene.h"
#include "Shader.h"
#include "Camera.h"
#include "Renderer.h"
#include "ShapeGenerator.h"
#include "TextureLibrary.h"
#include "Collision.h"
#include "InputController.h"
#include "GuiLayer.h"
#include "Galeone.h"

namespace {

    void glfwErrorCallback(int code, const char* description) {
        std::cerr << "GLFW errore " << code << ": " << description << '\n';
    }

    /// Q/E ruotano la ruota del timone (disattivati se la GUI usa la tastiera).
    void updateHelm(GLFWwindow* window, Scene& scene, Helm& helm, float dt) {
        float turn = 0.0f;
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) turn += 1.0f;
        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) turn -= 1.0f;
        if (turn != 0.0f)
            setHelmAngle(scene, helm,
                helm.angleDeg + turn * GaleoneConfig::Helm::kTurnSpeed * dt);
    }

    /**
     * Costruisce la scena ed esegue il ciclo principale.
     * Tutte le risorse OpenGL vivono in questa funzione: sono distrutte all'uscita,
     * anche per eccezione, prima della distruzione del contesto.
     */
    void runVisit(GLFWwindow* window) {
        Shader shader("shaders/objects.vert", "shaders/objects.frag");
        Renderer renderer(shader);
        Scene scene;
        TextureLibrary textures;
        Camera camera;
        CollisionWorld collisions;
        InputController input;
        GuiLayer gui(window);

        // Geometrie condivise: create una volta, istanziate con scale diverse.
        const SharedGeometry geo{
            scene.addGeometry(ShapeGenerator::cube()),
            scene.addGeometry(ShapeGenerator::cylinder()),
            scene.addGeometry(ShapeGenerator::torus()),
            scene.addGeometry(ShapeGenerator::sphere()),
            scene.addGeometry(ShapeGenerator::pyramid())
        };
        BuildContext context{ scene, textures, collisions, geo };
        GaleoneState galeone = buildGaleone(context);

        camera.fovDegrees = 60.0f;
        camera.setPose(GaleoneConfig::Camera::kStartPosition,
            GaleoneConfig::Camera::kStartYaw, GaleoneConfig::Camera::kStartPitch);
        input.init(window);

        std::cout << "Ostacoli di collisione: " << collisions.size() << '\n';

        double lastTime = glfwGetTime();
        while (!glfwWindowShouldClose(window)) {
            const double now = glfwGetTime();
            const float dt = std::min(static_cast<float>(now - lastTime), 0.05f);
            lastTime = now;
            glfwPollEvents();

            int width = 0, height = 0;
            glfwGetFramebufferSize(window, &width, &height);
            if (width < 2 || height < 2) continue; // finestra minimizzata

            gui.beginFrame();
            input.setKeyboardBlocked(gui.wantsKeyboard());
            gui.handleShortcuts(window, renderer);

            input.update(window, camera, collisions, dt);
            if (!gui.wantsKeyboard()) updateHelm(window, scene, galeone.helm, dt);

            if (input.consumeReset()) {
                input.leaveSpectator(camera);
                camera.setPose(GaleoneConfig::Camera::kStartPosition,
                    GaleoneConfig::Camera::kStartYaw, GaleoneConfig::Camera::kStartPitch);
                renderer.resetSettings();
                setHelmAngle(scene, galeone.helm, 0.0f);
            }

            // Viewport e aspect ratio seguono il ridimensionamento della finestra.
            glViewport(0, 0, width, height);
            glClearColor(0.05f, 0.08f, 0.12f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            renderer.draw(scene, camera,
                static_cast<float>(width) / static_cast<float>(height),
                false, false, -1);

            gui.draw(renderer, input.mouseLookActive(), camera.position,
                input.spectatorActive());
            gui.render();
            glfwSwapBuffers(window);
        }
    }

} // namespace

int main() {
    glfwSetErrorCallback(glfwErrorCallback);
    if (!glfwInit()) {
        std::cerr << "Errore: impossibile inizializzare GLFW\n";
        return -1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1100, 750, "Galeone - Ponte", nullptr, nullptr);
    if (!window) {
        std::cerr << "Errore: impossibile creare la finestra\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Errore: impossibile caricare OpenGL\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }
    glfwSwapInterval(1);
    glEnable(GL_DEPTH_TEST);

    int status = 0;
    try {
        runVisit(window);
    }
    catch (const std::exception& e) {
        std::cerr << "Errore: " << e.what() << '\n';
        status = -1;
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return status;
}
