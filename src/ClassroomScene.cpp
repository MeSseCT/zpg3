#include "ClassroomScene.h"
#include <glm/gtc/matrix_transform.hpp>

ClassroomScene::ClassroomScene(Scene& scene, Model& classroomModel,
                               Model& chairModel, Model& tableModel,
                               Model& groundModel, Model& shrekModel)
    : classroomShader("shaders/texture.vert", "shaders/phong.frag"),
      whiteboardShader("shaders/basic.vert", "shaders/basic.frag"),
      classroomTexture("Models/T_EB408.png"),
      tableTexture("T_Table_BaseColor.png"),
      chairTexture("T_OrangeChair_BaseColor.png"),
      shrekTexture("Models/shrek/shrek.png"),
      classroomOrientation(glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)),
      whiteboardRotation(glm::radians(-90.0f), glm::vec3(0.0f, 0.0f, 1.0f)),
      whiteboardShape(glm::vec3(0.6f, 1.0f, 1.0f))
{
    camera.setView(glm::vec3(-2.2f, 0.2f, 2.2f),
                   glm::vec3(0.5f, -0.3f, -1.0f));

    classroomShader.setCamera(&camera);
    classroomShader.use();
    classroomShader.setUniform("ambientColor", glm::vec3(0.3f));
    Light light;
    light.position = glm::vec3(0.0f, 3.0f, 3.0f);
    light.attenuation = glm::vec3(1.0f, 0.0f, 0.0f);
    classroomShader.setPointLight(light);
    whiteboardShader.setCamera(&camera);


    whiteboardTransformation.add(&whiteboardRotation);
    whiteboardTransformation.add(&whiteboardShape);

    DrawableObject classroomObject(&classroomModel, &classroomShader,
                                   glm::vec3(0.0f), 3.0f, glm::vec3(1.0f),
                                   false, &classroomTexture);
    classroomObject.transformation = &classroomOrientation;
    classroomObject.material.specular = glm::vec3(0.02f);
    classroomObject.material.shininess = 8.0f;
    scene.add(classroomObject);

    DrawableObject whiteboardObject(&groundModel, &whiteboardShader,
                                    glm::vec3(-2.84f, 0.0f, 1.4f), 1.0f,
                                    glm::vec3(0.88f, 0.90f, 0.92f));
    whiteboardObject.transformation = &whiteboardTransformation;
    scene.add(whiteboardObject);

    const glm::vec3 tablePositions[] = {
        {0.2f, -1.0f, -1.8f}, {1.5f, -1.0f, -1.8f},
        {0.2f, -1.0f,  0.4f}, {1.5f, -1.0f,  0.4f}
    };

    for (const glm::vec3& position : tablePositions)
    {
        DrawableObject tableObject(&tableModel, &classroomShader, position, 0.7f,
                                   glm::vec3(1.0f), false, &tableTexture);
        tableObject.transformation = &classroomOrientation;
        tableObject.rotation = glm::radians(90.0f);
        tableObject.material.specular = glm::vec3(0.15f);
        tableObject.material.shininess = 32.0f;
        scene.add(tableObject);
    }

    for (const glm::vec3& tablePosition : tablePositions)
    {
        const float chairOffsets[] = {-0.32f, 0.32f};
        for (float zOffset : chairOffsets)
        {
            glm::vec3 chairPosition(tablePosition.x + 0.70f,
                                    -0.81f,
                                    tablePosition.z + zOffset);
            DrawableObject chairObject(&chairModel, &classroomShader,
                                       chairPosition, 0.45f,
                                       glm::vec3(1.0f), false, &chairTexture);
            chairObject.transformation = &classroomOrientation;
            chairObject.rotation = glm::radians(-90.0f);
            chairObject.material.specular = glm::vec3(0.35f);
            chairObject.material.shininess = 64.0f;
            scene.add(chairObject);
        }
    }

    DrawableObject shrekObject(&shrekModel, &classroomShader,
                               glm::vec3(-2.1f, -1.26f, -0.7f), 0.75f,
                               glm::vec3(1.0f), false, &shrekTexture);
    shrekObject.rotation = glm::radians(90.0f);
    shrekObject.material.specular = glm::vec3(0.1f);
    shrekObject.material.shininess = 16.0f;
    scene.add(shrekObject);
}

void ClassroomScene::resize(int width, int height)
{
    camera.updateProjection(width, height);
}
