#include "InstancingScene.h"
#include <glm/gtc/matrix_transform.hpp>
#include <random>

InstancingScene::InstancingScene(Scene& scene, Model& groundModel, Model& treeModel,
                                 Model& bushesModel)
    : groundShader("shaders/texture.vert", "shaders/phong.frag"),
      instanceShader("shaders/instancing.vert", "shaders/phong.frag"),
      grassTexture("Models/Texture/grass.png"),
      treeModel(treeModel), bushesModel(bushesModel)
{
    camera.setView(glm::vec3(0.0f, 320.0f, 460.0f), glm::vec3(0.0f));
    groundShader.setCamera(&camera);
    instanceShader.setCamera(&camera);

    Light light;
    light.position = glm::vec3(0.0f, 400.0f, 200.0f);
    light.attenuation = glm::vec3(1.0f, 0.0f, 0.0f);
    for (ShaderProgram* shader : {&groundShader, &instanceShader})
    {
        shader->setPointLight(light);
        shader->setUniform("ambientColor", glm::vec3(0.3f));
    }

    DrawableObject ground(&groundModel, &groundShader, glm::vec3(0.0f),
                          275.0f, glm::vec3(1.0f), false, &grassTexture);
    ground.textureScale = 100.0f;
    ground.material.specular = glm::vec3(0.0f);
    scene.add(ground);

    std::vector<glm::mat4> trees;
    std::vector<glm::mat4> bushes;
    trees.reserve(1000);
    bushes.reserve(5000);
    std::mt19937 generator(42);
    std::uniform_real_distribution<float> random(0.0f, 1.0f);

    for (int i = 0; i < 5000; i++)
    {
        glm::vec3 position(random(generator) * 495.0f - 247.5f, 0,
                           random(generator) * 495.0f - 247.5f);
        glm::mat4 matrix = glm::translate(glm::mat4(1.0f), position);
        matrix = glm::rotate(matrix, random(generator) * glm::radians(360.0f),
                             glm::vec3(0, 1, 0));
        matrix = glm::scale(matrix, glm::vec3(1.5f + random(generator)));
        bushes.push_back(matrix);
    }

    for (int i = 0; i < 1000; i++)
    {
        glm::vec3 position(random(generator) * 495.0f - 247.5f, 0,
                           random(generator) * 495.0f - 247.5f);
        glm::mat4 matrix = glm::translate(glm::mat4(1.0f), position);
        matrix = glm::rotate(matrix, random(generator) * glm::radians(360.0f),
                             glm::vec3(0, 1, 0));
        matrix = glm::scale(matrix, glm::vec3(0.65f + random(generator) * 0.3f));
        trees.push_back(matrix);
    }

    treeModel.setInstances(trees);
    bushesModel.setInstances(bushes);

    instanceShader.use();
    instanceShader.setUniform("useTexture", 0);
    Material vegetation;
    vegetation.specular = glm::vec3(0.0f);
    instanceShader.setMaterial(vegetation);
}

void InstancingScene::resize(int width, int height)
{
    camera.updateProjection(width, height, false, 1400.0f);
}

void InstancingScene::draw()
{
    glStencilMask(0x00);
    instanceShader.use();
    instanceShader.setUniform("isTree", 1);
    instanceShader.setUniform("fragmentColor", glm::vec3(0.12f, 0.42f, 0.08f));
    treeModel.drawInstanced();
    instanceShader.setUniform("isTree", 0);
    instanceShader.setUniform("fragmentColor", glm::vec3(0.18f, 0.38f, 0.06f));
    bushesModel.drawInstanced();
    glStencilMask(0xFF);
    glUseProgram(0);
}
