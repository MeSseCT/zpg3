#pragma once

#include "Cubemap.h"
#include "ShaderProgram.h"

class Camera;

class Skybox
{
    GLuint VAO = 0;
    GLuint VBO = 0;
    ShaderProgram shader;
    Cubemap cubemap;

public:
    explicit Skybox(Camera* camera);
    ~Skybox();

    void draw();
};
