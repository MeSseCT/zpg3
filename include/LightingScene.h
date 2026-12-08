#pragma once

#include "Scene.h"
#include "Camera.h"

class LightingScene
{
    Camera camera;
    
    ShaderProgram phongShader;
    ShaderProgram lightMarkerShader;

public:
    LightingScene(Scene& scene, Model& sphereModel);
    void resize(int width, int height);
    const char* getWindowTitle() const;
    Camera& getCamera() { return camera; }
    void resetCamera();
};
