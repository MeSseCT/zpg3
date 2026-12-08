#include "SolarSystemScene.h"

#include <glm/gtc/matrix_transform.hpp>

SolarSystemScene::SolarSystemScene(Scene& scene, Model& sunModel, Model& earthModel,
                                   Model& moonModel, Model& starshipModel, Model& kerbalModel)
    : sunShader("shaders/basic.vert", "shaders/basic.frag"),
      phongShader("shaders/lighting.vert", "shaders/phong.frag"),
      blinnShader("shaders/lighting.vert", "shaders/blinn.frag"),
      
      earthOrbitRotation(0.0f, glm::vec3(0.0f, 0.0f, 1.0f), 0.4f),
      earthDistance(glm::vec3(0.55f, 0.0f, 0.0f)),
      earthSpin(0.0f, glm::vec3(0.0f, 1.0f, 0.0f), 1.0f),
      earthScale(glm::vec3(0.09f)),
      
      moonOrbitRotation(0.0f, glm::vec3(0.0f, 0.0f, 1.0f), 1.2f),
      moonDistance(glm::vec3(0.18f, 0.0f, 0.0f)),
      moonScale(glm::vec3(0.035f)),
     
      sunRotation(0.0f, glm::vec3(0.0f, 1.0f, 0.0f), 0.5f),
      sunScale(glm::vec3(0.18f)),
     
      starshipOrbitRotation(0.0f, glm::vec3(0.0f, 0.0f, 1.0f), 0.25f),
      starshipDistance(glm::vec3(1.30f, 0.0f, 0.0f)),
      starshipDirection(glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f)),
      starshipScale(glm::vec3(0.09f)),
     
      verticalKerbalOrbit(0.0f, glm::vec3(0.0f, 0.0f, 1.0f), 2.0f),
      verticalKerbalDistance(glm::vec3(0.30f, 0.0f, 0.0f)),
      kerbalScale(glm::vec3(0.04f)),
      horizontalKerbalOrbit(glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f), -1.5f),
      horizontalKerbalDistance(glm::vec3(0.30f, 0.0f, 0.0f))
{
    camera.setView(glm::vec3(0.0f, 0.0f, 2.5f), glm::vec3(0.0f));

    sunShader.setCamera(&camera);
    phongShader.setCamera(&camera);
    blinnShader.setCamera(&camera);
    Light sunlight;
    sunlight.position = glm::vec3(0.0f);
    sunlight.attenuation = glm::vec3(1.0f, 0.0f, 0.0f);
    phongShader.use();
    phongShader.setUniform("ambientColor", glm::vec3(0.1f));
    phongShader.setPointLight(sunlight);
    blinnShader.use();
    blinnShader.setUniform("ambientColor", glm::vec3(0.1f));
    blinnShader.setPointLight(sunlight);

    // Earth orbits the Sun and also rotates around its own axis.
    earthOrbit.add(&earthOrbitRotation);
    earthOrbit.add(&earthDistance);
    earthTransform.add(&earthOrbit);
    earthTransform.add(&earthSpin);
    earthTransform.add(&earthScale);

    // The Moon follows Earth's orbit and adds its own orbit around Earth.
    moonTransform.add(&earthOrbit);
    moonTransform.add(&moonOrbitRotation);
    moonTransform.add(&moonDistance);
    moonTransform.add(&moonScale);

    sunTransform.add(&sunRotation);
    sunTransform.add(&sunScale);

    starshipTransform.add(&starshipOrbitRotation);
    starshipTransform.add(&starshipDistance);
    starshipTransform.add(&starshipDirection);
    starshipTransform.add(&starshipScale);

    verticalKerbalTransform.add(&earthOrbit);
    verticalKerbalTransform.add(&verticalKerbalOrbit);
    verticalKerbalTransform.add(&verticalKerbalDistance);
    verticalKerbalTransform.add(&kerbalScale);

    horizontalKerbalTransform.add(&earthOrbit);
    horizontalKerbalTransform.add(&horizontalKerbalOrbit);
    horizontalKerbalTransform.add(&horizontalKerbalDistance);
    horizontalKerbalTransform.add(&kerbalScale);

    scene.add(DrawableObject(&sunModel, &sunShader, glm::vec3(0.0f),
                             1.0f, glm::vec3(1.0f), true));
    scene.objects[0].transformation = &sunTransform;
    scene.add(DrawableObject(&earthModel, &phongShader, glm::vec3(0.0f),
                             1.0f, glm::vec3(1.0f), true));
    scene.objects[1].transformation = &earthTransform;
    scene.objects[1].material.specular = glm::vec3(0.5f);
    scene.objects[1].material.shininess = 5.0f;
    scene.add(DrawableObject(&moonModel, &blinnShader, glm::vec3(0.0f),
                             1.0f, glm::vec3(1.0f), true));
    scene.objects[2].transformation = &moonTransform;
    scene.objects[2].material.specular = glm::vec3(0.5f);
    scene.objects[2].material.shininess = 128.0f;
    scene.add(DrawableObject(&starshipModel, &phongShader, glm::vec3(0.0f),
                             1.0f, glm::vec3(0.75f)));
    scene.objects[3].transformation = &starshipTransform;
    scene.objects[3].material.specular = glm::vec3(0.5f);
    scene.objects[3].material.shininess = 5.0f;
    scene.add(DrawableObject(&kerbalModel, &blinnShader, glm::vec3(0.0f),
                             1.0f, glm::vec3(0.05f, 0.12f, 0.35f)));
    scene.objects[4].transformation = &verticalKerbalTransform;
    scene.objects[4].material.specular = glm::vec3(0.5f);
    scene.objects[4].material.shininess = 128.0f;
    scene.add(DrawableObject(&kerbalModel, &blinnShader, glm::vec3(0.0f),
                             1.0f, glm::vec3(0.45f)));
    scene.objects[5].transformation = &horizontalKerbalTransform;
    scene.objects[5].material.specular = glm::vec3(0.5f);
    scene.objects[5].material.shininess = 128.0f;
}

void SolarSystemScene::resize(int width, int height)
{
    camera.updateProjection(width, height);
}
