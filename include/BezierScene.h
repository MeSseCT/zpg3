#pragma once

#include "Scene.h"
#include "Camera.h"
#include "BezierTransformation.h"
#include <string>

class BezierScene
{
    Scene& scene;
    Model& pointModel;
    Camera camera;
    ShaderProgram carShader;
    ShaderProgram groundShader;
    ShaderProgram markerShader;
    Texture grassTexture;
    BezierTransformation motion;
    std::vector<unsigned int> pointIDs;
    GLuint lineVAO = 0;
    GLuint lineVBO = 0;
    int selectedPoint = 0;
    float animationTime = 0.0f;

    void updateMarkers();
    void addPoint(const glm::vec3& position);

public:
    BezierScene(Scene& scene, Model& groundModel, Model& sphereModel, Model& carModel);
    ~BezierScene();
    Camera& getCamera() { return camera; }
    float getTime() const { return animationTime; }
    std::string getWindowTitle() const;
    void resize(int width, int height);
    void update(float deltaTime);
    void selectNextPoint();
    void processClick(double cursorX, double cursorY, int windowWidth, int windowHeight,
                      bool addNewPoint = false);
    void drawGuides();
};
