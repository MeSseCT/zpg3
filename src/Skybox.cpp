#include "Skybox.h"
#include "Camera.h"

Skybox::Skybox(Camera* camera)
    : shader("shaders/skybox.vert", "shaders/skybox.frag"),
      cubemap("Models/skybox/cubemap/posx.jpg",
              "Models/skybox/cubemap/negx.jpg",
              "Models/skybox/cubemap/posy.jpg",
              "Models/skybox/cubemap/negy.jpg",
              "Models/skybox/cubemap/posz.jpg",
              "Models/skybox/cubemap/negz.jpg")
{
    const float cube[] = {
        -1,  1, -1,  -1, -1, -1,   1, -1, -1,
         1, -1, -1,   1,  1, -1,  -1,  1, -1,
        -1, -1,  1,  -1, -1, -1,  -1,  1, -1,
        -1,  1, -1,  -1,  1,  1,  -1, -1,  1,
         1, -1, -1,   1, -1,  1,   1,  1,  1,
         1,  1,  1,   1,  1, -1,   1, -1, -1,
        -1, -1,  1,  -1,  1,  1,   1,  1,  1,
         1,  1,  1,   1, -1,  1,  -1, -1,  1,
        -1,  1, -1,   1,  1, -1,   1,  1,  1,
         1,  1,  1,  -1,  1,  1,  -1,  1, -1,
        -1, -1, -1,  -1, -1,  1,   1, -1, -1,
         1, -1, -1,  -1, -1,  1,   1, -1,  1
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cube), cube, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);

    shader.setCamera(camera);
    shader.use();
    shader.setUniform("skybox", 0);
    shader.setUniform("tint", glm::vec3(0.06f, 0.08f, 0.14f));
}

Skybox::~Skybox()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void Skybox::draw()
{
    glStencilMask(0x00);
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_LEQUAL);

    shader.use();
    cubemap.bind(0);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    glDepthFunc(GL_LESS);
    glDepthMask(GL_TRUE);
    glStencilMask(0xFF);
}
