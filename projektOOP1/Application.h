/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <memory>
#include <vector>

#include "Scene.h"


class Application
{
public:
    Application();
    ~Application();

    void initialization();
    void createScenes();
    void run();

private:
    void onKey(int key, int scancode, int action, int mods);
    void onButton(int button, int action);
    void onCursor(double x, double y);
    void setNormalMode(int mode);
    void toggleBackfaceClip();
    void toggleResizeMode();
    void processMovement(float deltaTime);
    void updateClocks();

    static void errorCallback(int error, const char* description);
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void windowFocusCallback(GLFWwindow* window, int focused);
    static void windowIconifyCallback(GLFWwindow* window, int iconified);
    static void windowSizeCallback(GLFWwindow* window, int width, int height);
    static void cursorCallback(GLFWwindow* window, double x, double y);
    static void buttonCallback(GLFWwindow* window, int button, int action, int mode);

    GLFWwindow* window;

    void addSignature(Scene* scene);
    void setCamerasAspect(int width, int height);
    void switchScene(int index);
    Scene* getCurrentScene();

    std::vector<std::unique_ptr<Scene>> scenes;
    int currentScene = 0;

    float rotateVal = 0;
    bool rotateRight = 0;

    bool looking = false;
    double lastX = 0.0;
    double lastY = 0.0;

    void handleClick();

    bool clicked = false;
    double clickX = 0.0;
    double clickY = 0.0;

    int clickMode = 0; // 0 = insert, 1 = line, 2 = select, 3 = move control point
    int spotMode = 2;
    bool havePointA = false;
    glm::vec3 pointA = glm::vec3(0.0f);

    int normalMode = 2;
    int backfaceClip = 1;
    bool correctResize = true;

    std::vector<ShaderProgram*> clockShaders;
};
