#pragma once

#include <include/gl.h>
#include <glm/mat4x4.hpp>
#include <vector>

struct ModelPart
{
    int firstVertex;
    int vertexCount;
    glm::mat4 localMatrix = glm::mat4(1.0f);
};

class Model
{
    GLuint VAO = 0;
    GLuint VBO = 0;
    GLuint instanceVBO = 0;
    int vertexCount;
    int instanceCount = 0;

public:
    std::vector<ModelPart> parts;

    Model(const float* vertices, int count, int components = 6,
          int colorOffset = 3, int normalOffset = 3,
          int thirdAttributeSize = 3);
    ~Model();
    void draw(int firstVertex, int count);
    void setInstances(const std::vector<glm::mat4>& matrices);
    void drawInstanced();
};
