#include "ForestScene.h"
#include <glm/gtc/matrix_transform.hpp>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <cmath>

static float randomFloat(float minimum, float maximum)
{
    return minimum + (maximum - minimum) * rand() / RAND_MAX;
}

static glm::vec3 fireflyTarget(const glm::vec3& center)
{
    return center + glm::vec3(randomFloat(-2.0f, 2.0f),
                              randomFloat(-0.5f, 0.6f),
                              randomFloat(-2.0f, 2.0f));
}

ForestScene::ForestScene(Scene& scene, Model& sphereModel, Model& treeModel,
                         Model& bushesModel, Model& groundModel, Model& clockModel,
                         Model& loginModel, Model& shrekModel, Model& fionaModel,
                         Model& toiletModel, Model& lampModel, Model& lampBulbModel)
    : scene(scene), treeModel(treeModel), clockModel(clockModel),
      forestShader("shaders/lighting.vert", "shaders/multilight.frag"),
      textureShader("shaders/texture.vert", "shaders/multilight.frag"),
      markerShader("shaders/basic.vert", "shaders/basic.frag"),
      groundTexture("Models/Texture/grass.png"),
      shrekTexture("Models/shrek/shrek.png"),
      fionaTexture("Models/shrek/fiona.png"),
      toiletTexture("Models/shrek/toiled.jpg"),
      lampTexture("Models/Texture/lamp.png"),
      skybox(&camera)
{
    forestShader.setCamera(&camera);
    forestShader.use();
    forestShader.setUniform("ambientColor", glm::vec3(0.025f, 0.035f, 0.055f));

    textureShader.setCamera(&camera);
    textureShader.use();
    textureShader.setUniform("ambientColor", glm::vec3(0.025f, 0.035f, 0.055f));

    markerShader.setCamera(&camera);

    createLights();

    srand((unsigned int)time(nullptr));
    vegetation.ambient = glm::vec3(0.8f);
    vegetation.diffuse = glm::vec3(0.9f);
    vegetation.specular = glm::vec3(0.25f);

    const std::vector<glm::vec3> lampPositions = {{0, 0, 18}};
    createVegetation(bushesModel, lampPositions);
    createTexturedObjects(groundModel, shrekModel, fionaModel, toiletModel);
    createLamps(lampModel, lampBulbModel, lampPositions);

    scene.add(DrawableObject(&sphereModel, &markerShader,
                             glm::vec3(15.0f, 40.0f, -30.0f),
                             2.0f, glm::vec3(0.65f, 0.75f, 1.0f)));

    createFireflies(sphereModel);
    createClocks();

    scene.add(DrawableObject(&loginModel, &forestShader,
                             glm::vec3(-4.0f, 0.5f, 3.0f),
                             2.5f, glm::vec3(1.0f, 0.8f, 0.2f)));
    scene.objects.back().material.diffuse = glm::vec3(0.7f);
    scene.objects.back().material.specular = glm::vec3(0.6f);
}

void ForestScene::createLights()
{
    Light moon;
    moon.type = DirectionalLight;
    moon.direction = glm::normalize(glm::vec3(-15.0f, -40.0f, 30.0f));
    moon.color = glm::vec3(0.45f, 0.6f, 1.0f);
    moon.intensity = 0.2f;
    lights.push_back(moon);

    Light flashlight;
    flashlight.type = SpotLight;
    flashlight.color = glm::vec3(1.0f, 0.95f, 0.85f);
    flashlight.intensity = 1.5f;
    flashlight.innerCutoff = std::cos(glm::radians(12.5f));
    flashlight.outerCutoff = std::cos(glm::radians(17.5f));
    lights.push_back(flashlight);
}

void ForestScene::createVegetation(Model& bushesModel,
                                  const std::vector<glm::vec3>& lampPositions)
{
    auto nearLamp = [&](float x, float z)
    {
        for (const glm::vec3& position : lampPositions)
            if (glm::distance(glm::vec2(x, z), glm::vec2(position.x, position.z)) < 3.0f)
                return true;
        return false;
    };

    float spread = 1.5;
    for (int i = 0; i < 150; i++)
    {
        float x, z;
        do
        {
            x = (-20.0f + 40.0f * rand() / RAND_MAX) * spread;
            z = (-26.0f + 36.0f * rand() / RAND_MAX) * spread;
        } while (nearLamp(x, z));
        float treeScale = 0.6f + (rand() % 100) / 250.0f;
        float bushScale = 1.5f + (rand() % 100) / 100.0f;
        float green = 0.35f + (rand() % 100) / 400.0f;

        DrawableObject treeObject(&treeModel, &forestShader, glm::vec3(x, 0.0f, z),
                                  treeScale, glm::vec3(0.1f, green, 0.12f));
        treeObject.rotation = glm::radians((float)(rand() % 360));
        treeObject.isTree = true;
        treeObject.material = vegetation;
        scene.add(treeObject);

        if (i < 80)
        {
            float bushX, bushZ;
            do
            {
                bushX = -20.0f + 40.0f * rand() / RAND_MAX;
                bushZ = -26.0f + 36.0f * rand() / RAND_MAX;
            } while (nearLamp(bushX, bushZ));
            scene.add(DrawableObject(&bushesModel, &forestShader,
                                     glm::vec3(bushX, 0.0f, bushZ), bushScale,
                                     glm::vec3(0.2f, green, 0.08f)));
            scene.objects.back().material = vegetation;
        }
    }
}

void ForestScene::createTexturedObjects(Model& groundModel, Model& shrekModel,
                                       Model& fionaModel, Model& toiletModel)
{
    DrawableObject ground(&groundModel, &textureShader,
                          glm::vec3(0.0f, -0.02f, 0.0f),
                          90.0f, glm::vec3(1.0f), false, &groundTexture);
    ground.isGround = true;
    ground.textureScale = 60.0f;
    ground.material.ambient = glm::vec3(0.8f);
    ground.material.diffuse = glm::vec3(0.9f);
    ground.material.specular = glm::vec3(0.02f);
    scene.add(ground);

    scene.add(DrawableObject(&shrekModel, &textureShader,
                             glm::vec3(-5.0f, 0.0f, -4.0f),
                             1.4f, glm::vec3(1.0f), false, &shrekTexture));
    scene.objects.back().material.diffuse = glm::vec3(0.7f);
    scene.objects.back().material.specular = glm::vec3(0.6f);

    scene.add(DrawableObject(&fionaModel, &textureShader,
                             glm::vec3(0.0f, 0.0f, -5.0f),
                             1.4f, glm::vec3(1.0f), false, &fionaTexture));
    scene.objects.back().material.diffuse = glm::vec3(0.7f);
    scene.objects.back().material.specular = glm::vec3(0.6f);

    scene.add(DrawableObject(&toiletModel, &textureShader,
                             glm::vec3(5.0f, 0.0f, -4.0f),
                             0.65f, glm::vec3(1.0f), false, &toiletTexture));
    scene.objects.back().material.specular = glm::vec3(0.8f);
    scene.objects.back().material.diffuse = glm::vec3(0.4f);
}

void ForestScene::createLamps(Model& lampModel, Model& lampBulbModel,
                            const std::vector<glm::vec3>& lampPositions)
{
    glm::mat4 lampOrientation = glm::translate(glm::mat4(1.0f), glm::vec3(0, 1, 0));
    lampOrientation = glm::rotate(lampOrientation, glm::radians(-90.0f), glm::vec3(1, 0, 0));
    lampModel.parts[0].localMatrix = lampOrientation;
    lampBulbModel.parts[0].localMatrix = lampOrientation;

    const float lampScale = 2.0f;
    const glm::vec3 lampColor(1.0f, 0.78f, 0.42f);
    for (const glm::vec3& position : lampPositions)
    {
        DrawableObject lampObject(&lampModel, &textureShader, position, lampScale,
                                   glm::vec3(1.0f), false, &lampTexture);
        lampObject.material.diffuse = glm::vec3(0.8f);
        lampObject.material.specular = glm::vec3(0.4f);
        scene.add(lampObject);

        Lamp lamp;
        lamp.objectID = scene.objects.back().id;
        lamp.lightIndex = (int)lights.size();
        Light lampLight;
        lampLight.type = PointLight;
        lampLight.position = position + glm::vec3(0, 1.64f * lampScale, 0);
        lampLight.color = lampColor;
        lampLight.intensity = 2.5f;
        lampLight.attenuation = glm::vec3(1.0f, 0.14f, 0.07f);
        lights.push_back(lampLight);

        scene.add(DrawableObject(&lampBulbModel, &markerShader, position, lampScale, lampColor));
        lamp.bulbID = scene.objects.back().id;
        lamps.push_back(lamp);
    }
}

void ForestScene::createFireflies(Model& sphereModel)
{
    for (int i = 0; i < 8; i++)
    {
        Light fireflyLight;
        fireflyLight.position = glm::vec3(randomFloat(-5.0f, 5.0f), 1.3f,
                                          randomFloat(-8.0f, 10.0f));
        fireflyLight.color = glm::vec3(1.0f, 0.85f, 0.1f);
        fireflyLight.intensity = 1.5f;
        fireflyLight.attenuation = glm::vec3(1.0f, 1.3f, 1.8f);
        lights.push_back(fireflyLight);

        scene.add(DrawableObject(&sphereModel, &markerShader, fireflyLight.position,
                                 0.08f, fireflyLight.color));
        Firefly firefly;
        firefly.objectID = scene.objects.back().id;
        firefly.lightIndex = (int)lights.size() - 1;
        firefly.center = fireflyLight.position;
        firefly.target = fireflyTarget(firefly.center);
        fireflies.push_back(firefly);
    }
}

void ForestScene::createClocks()
{
    const float clockHeight = 9.0f;
    DrawableObject firstClock(&clockModel, &forestShader,
                              glm::vec3(8.0f, clockHeight, 5.0f),
                              1.2f, glm::vec3(1.0f), true);
    firstClock.rotation = glm::radians(180.0f);
    firstClock.material.specular = glm::vec3(0.4f);
    firstClock.material.shininess = 64.0f; 
    scene.add(firstClock);

    DrawableObject secondClock = firstClock;
    secondClock.position = glm::vec3(2.0f, clockHeight, -5.0f);
    secondClock.rotation = glm::radians(160.0f);
    scene.add(secondClock);
}

void ForestScene::resize(int width, int height)
{
    camera.updateProjection(width, height);
}

void ForestScene::toggleFlashlight()
{
    lights[1].enabled = !lights[1].enabled;
}

void ForestScene::update(float deltaTime)
{
    groundTexture.bind(0);
    lights[1].position = camera.getPosition();
    lights[1].direction = camera.getDirection();

    for (Firefly& firefly : fireflies)
    {
        if (firefly.collected)
            continue;

        Light& light = lights[firefly.lightIndex];
        if (glm::distance(light.position, firefly.target) < 0.2f)
            firefly.target = fireflyTarget(firefly.center);

        light.position += glm::normalize(firefly.target - light.position) * 0.7f * deltaTime;
        scene.findByID(firefly.objectID)->position = light.position;

        if (glm::distance(camera.getPosition(), light.position) < 1.2f)
        {
            firefly.collected = true;
            light.enabled = false;
            scene.removeByID(firefly.objectID);
            collectedFireflies++;
            printf("Svetluska zozbierana! %d / %d\n",
                   collectedFireflies, (int)fireflies.size());
        }
    }

    forestShader.setLights(lights);
    textureShader.setLights(lights);

    time_t now = time(nullptr);
    tm* clockTime = localtime(&now);
    float minutes = clockTime->tm_min + clockTime->tm_sec / 60.0f;
    float hours = clockTime->tm_hour % 12 + minutes / 60.0f;

    const glm::vec3 axis(0.0f, 0.0f, 1.0f);
    clockModel.parts[1].localMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(hours * 30.0f), axis);
    clockModel.parts[2].localMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(minutes * 6.0f), axis);
    clockModel.parts[3].localMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(clockTime->tm_sec * 6.0f), axis);
}

void ForestScene::drawSkybox()
{
    skybox.draw();
}

void ForestScene::processClick(double cursorX, double cursorY,
                               int windowWidth, int windowHeight,
                               int framebufferWidth, int framebufferHeight)
{
    int x = (int)(cursorX * framebufferWidth / windowWidth);
    int y = framebufferHeight - 1 - (int)(cursorY * framebufferHeight / windowHeight);

    GLfloat depth;
    GLuint index;
    glReadPixels(x, y, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth); // depth
    glReadPixels(x, y, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index); // id 
    printf("Clicked pixel [%d, %d], depth %f, object ID %u\n", x, y, depth, index);

    DrawableObject* clickedObject = scene.findByID(index);
    if (clickedObject == nullptr)
        return;

    for (const Lamp& lamp : lamps)
    {
        if (lights[lamp.lightIndex].enabled && (index == lamp.objectID || index == lamp.bulbID))
        {
            lights[lamp.lightIndex].enabled = false;
            scene.removeByID(lamp.objectID);
            scene.removeByID(lamp.bulbID);
            return;
        }
    }

    for (const Firefly& firefly : fireflies)
        if (!firefly.collected && index == firefly.objectID)
            return;

    if (clickedObject->isGround)
    {
        glm::vec3 screenPosition((float)x, (float)y, depth);
        glm::vec4 viewport(0.0f, 0.0f, (float)framebufferWidth, (float)framebufferHeight);
        glm::vec3 worldPosition = glm::unProject(screenPosition,
                                                 camera.getViewMatrix(),
                                                 camera.getProjectionMatrix(),
                                                 viewport);

        DrawableObject treeObject(&treeModel, &forestShader,
                                  glm::vec3(worldPosition.x, 0.0f, worldPosition.z),
                                  0.8f, glm::vec3(0.1f, 0.5f, 0.12f));
        treeObject.isTree = true;
        treeObject.material = vegetation;
        scene.add(treeObject);
        printf("Tree added at [%f, %f, %f]\n",
               worldPosition.x, worldPosition.y, worldPosition.z);
    }
    else
    {
        scene.removeByID(index);
        printf("Object %u removed\n", index);
    }
}
// 
