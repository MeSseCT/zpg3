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

    struct Lamp
    {
        unsigned int objectID;
        unsigned int bulbID;
        int lightIndex;
    };

    Scene& scene;
    Model& treeModel;
    Model& clockModel;
    Camera camera;
    ShaderProgram forestShader;
    ShaderProgram textureShader;
    ShaderProgram markerShader;
    Material vegetation;
    Texture groundTexture;
    Texture shrekTexture;
    Texture fionaTexture;
    Texture toiletTexture;
    Texture lampTexture;
    Skybox skybox;
    std::vector<Light> lights;
    std::vector<Firefly> fireflies;
    std::vector<Lamp> lamps;
    int collectedFireflies = 0;

    void createLights();
    void createVegetation(Model& bushesModel, const std::vector<glm::vec3>& lampPositions);
    void createTexturedObjects(Model& groundModel, Model& shrekModel,
                               Model& fionaModel, Model& toiletModel);
    void createLamps(Model& lampModel, Model& lampBulbModel,
                     const std::vector<glm::vec3>& lampPositions);
    void createFireflies(Model& sphereModel);
    void createClocks();

public:
    ForestScene(Scene& scene, Model& sphereModel, Model& treeModel,
                Model& bushesModel, Model& groundModel, Model& clockModel,
                Model& loginModel, Model& shrekModel, Model& fionaModel,
                Model& toiletModel, Model& lampModel, Model& lampBulbModel);

    Camera& getCamera() { return camera; }
    void resize(int width, int height);
    void update(float deltaTime);
    void toggleFlashlight();
    void drawSkybox();
    void processClick(double cursorX, double cursorY,
                      int windowWidth, int windowHeight,
                      int framebufferWidth, int framebufferHeight);
};
