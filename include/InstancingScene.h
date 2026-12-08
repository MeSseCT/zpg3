#pragma once

#include "Scene.h"
#include "Camera.h"

class InstancingScene
{
    Camera camera;
    ShaderProgram groundShader;
    ShaderProgram instanceShader;
    Texture grassTexture;
    Model& treeModel;
    Model& bushesModel;

public:
    InstancingScene(Scene& scene, Model& groundModel, Model& treeModel, Model& bushesModel);
    Camera& getCamera() { return camera; }
    void resize(int width, int height);
    void draw();
};
