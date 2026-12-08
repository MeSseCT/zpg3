#pragma once

#include "Scene.h"
#include "Camera.h"
#include "Texture.h"
#include "Rotation.h"
#include "Scale.h"
#include "CompositeTransformation.h"

class ClassroomScene
{
    Camera camera;
    ShaderProgram classroomShader;
    ShaderProgram whiteboardShader;
    Texture classroomTexture;
    Texture tableTexture;
    Texture chairTexture;
    Texture shrekTexture;
    Rotation classroomOrientation;
    Rotation whiteboardRotation;
    Scale whiteboardShape;
    CompositeTransformation whiteboardTransformation;

public:
    ClassroomScene(Scene& scene, Model& classroomModel, Model& chairModel,
                   Model& tableModel, Model& groundModel, Model& shrekModel);

    Camera& getCamera() { return camera; }
    void resize(int width, int height);
};
