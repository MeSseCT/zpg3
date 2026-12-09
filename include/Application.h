#pragma once

#include "Scene.h"
#include "Camera.h"
#include <GLFW/glfw3.h>

class LightingScene;
class SolarSystemScene;
class ForestScene;
class ClassroomScene;
class BezierScene;
class InstancingScene;

class Application
{
    enum SceneIndex
    {
        Triangle,
        Lighting,
        Forest,
        Bezier,
        SolarSystem,
        Instancing,
        Classroom,
        SceneCount
    };

    GLFWwindow* window = nullptr;
    std::vector<Scene> scenes;
    SceneIndex activeScene = Triangle;
    LightingScene* lightingScene = nullptr;
    SolarSystemScene* solarSystemScene = nullptr;
    ForestScene* forestScene = nullptr;
    ClassroomScene* classroomScene = nullptr;
    BezierScene* bezierScene = nullptr;
    InstancingScene* instancingScene = nullptr;
    double mouseX = 0.0;
    double mouseY = 0.0;
    int framebufferWidth = 640;
    int framebufferHeight = 480;
    bool pendingForestClick = false;
    double clickX = 0.0;
    double clickY = 0.0;

    Camera* getActiveCamera();

public:
    void run();
    void handleKey(int key, int action);
    void handleMouse(double x, double y);
    void handleMouseButton(int button, int action, int mods);
    void resize(int width, int height);
};
