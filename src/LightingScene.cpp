#include "LightingScene.h"

LightingScene::LightingScene(Scene& scene, Model& sphereModel)
    : phongShader("shaders/lighting.vert", "shaders/phong.frag"),
      lightMarkerShader("shaders/basic.vert", "shaders/basic.frag")
{
    const glm::vec3 lightPosition(0.0f);
    const glm::vec3 sphereColor(0.8f, 0.3f, 0.15f);
    const glm::vec3 positions[] = {
        {-1.8f, 0.0f, -1.8f},
        { 1.8f, 0.0f, -1.8f},
        {-1.8f, 0.0f,  1.8f},
        { 1.8f, 0.0f,  1.8f}
    };

    phongShader.use();
    phongShader.setUniform("ambientColor", glm::vec3(0.2f));
    Light light;
    light.position = lightPosition;
    light.attenuation = glm::vec3(1.0f, 0.0f, 0.0f);
    phongShader.setPointLight(light);

    for (int i = 0; i < 4; ++i)
    {
        scene.add(DrawableObject(&sphereModel, &phongShader, positions[i], 0.8f, sphereColor));
        scene.objects.back().material.specular = glm::vec3(0.5f);
        scene.objects.back().material.shininess = 5.0f;
    }

    scene.add(DrawableObject(&sphereModel, &lightMarkerShader, lightPosition,
                             0.12f, glm::vec3(1.0f, 0.95f, 0.7f)));

    resetCamera();
    phongShader.setCamera(&camera);
    lightMarkerShader.setCamera(&camera);
}

void LightingScene::resize(int width, int height)
{
    camera.updateProjection(width, height, true);
}

const char* LightingScene::getWindowTitle() const
{
    return "ZPG";
}

void LightingScene::resetCamera()
{
    camera.setView(glm::vec3(0.0f, 8.0f, 0.5f), glm::vec3(0.0f));
}
