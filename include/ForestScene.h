#pragma once

#include "Scene.h"
#include "Camera.h"
#include "Skybox.h"
#include "Light.h"

class ForestScene
{
    struct Firefly
    {
        unsigned int objectID;
        int lightIndex;
        glm::vec3 center;
        glm::vec3 target;
        bool collected = false;
    };

    Scene& scene;
    Model& treeModel;
    Model& clockModel;
    Camera camera;
    ShaderProgram forestShader;
    ShaderProgram textureShader;
    ShaderProgram markerShader;
    Texture groundTexture;
    Texture shrekTexture;
    Texture fionaTexture;
    Texture toiletTexture;
    Skybox skybox;
    std::vector<Light> lights;
    std::vector<Firefly> fireflies;
    int collectedFireflies = 0;

public:
    ForestScene(Scene& scene, Model& sphereModel, Model& treeModel,
                Model& bushesModel, Model& groundModel, Model& clockModel,
                Model& loginModel, Model& shrekModel, Model& fionaModel,
                Model& toiletModel);

    Camera& getCamera() { return camera; }
    void resize(int width, int height);
    void update(float deltaTime);
    void toggleFlashlight();
    void drawSkybox();
    void processClick(double cursorX, double cursorY,
                      int windowWidth, int windowHeight,
                      int framebufferWidth, int framebufferHeight);
};
