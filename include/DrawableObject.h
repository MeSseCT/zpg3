#pragma once

#include "Model.h"
#include "ShaderProgram.h"
#include "Texture.h"
#include "Transformation.h"

class DrawableObject
{
    Model* model;
    ShaderProgram* shader;
    Texture* texture;

public:
    glm::mat4 modelMatrix = glm::mat4(1.0f);
    Transformation* transformation = nullptr;
    glm::vec3 position;
    float scale;
    float rotation = 0.0f;
    glm::vec3 color;
    Material material;
    bool vertexColors;
    bool isTree = false;
    bool isGround = false;
    float textureScale = 1.0f;
    unsigned int id = 0;

    DrawableObject(Model* model, ShaderProgram* shader, glm::vec3 position,
                   float scale, glm::vec3 color, bool vertexColors = false,
                   Texture* texture = nullptr);
    void draw(float time);
};
