#include "Model.h"

Model::Model(const float* vertices, int count, int components,
             int colorOffset, int normalOffset,
             int thirdAttributeSize) : vertexCount(count)
{
    parts.push_back({0, count});
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, count * components * sizeof(float), vertices, GL_STATIC_DRAW);

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, components * sizeof(float), (GLvoid*)0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, components * sizeof(float), (GLvoid*)(colorOffset * sizeof(float)));
    glVertexAttribPointer(2, thirdAttributeSize, GL_FLOAT, GL_FALSE, components * sizeof(float),
                          (GLvoid*)(normalOffset * sizeof(float)));
}

Model::~Model()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &instanceVBO);
}

void Model::draw(int firstVertex, int count)
{
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, firstVertex, count);
}

void Model::setInstances(const std::vector<glm::mat4>& matrices)
{
    instanceCount = (int)matrices.size();
    if (instanceVBO == 0)
        glGenBuffers(1, &instanceVBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
    glBufferData(GL_ARRAY_BUFFER, matrices.size() * sizeof(glm::mat4),
                 matrices.data(), GL_STATIC_DRAW);

    for (unsigned int column = 0; column < 4; column++)
    {
        glEnableVertexAttribArray(3 + column);
        glVertexAttribPointer(3 + column, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4),
                              (void*)(column * sizeof(glm::vec4)));
        glVertexAttribDivisor(3 + column, 1);
    }
}

void Model::drawInstanced()
{
    glBindVertexArray(VAO);
    glDrawArraysInstanced(GL_TRIANGLES, 0, vertexCount, instanceCount);
}
