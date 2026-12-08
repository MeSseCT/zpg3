#include "BezierScene.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <cstdio>

static std::vector<glm::vec3> initialPoints()
{
    return {
        {-8, 0.3f, 4}, {-5, 0.3f, -6}, {5, 0.3f, 6}, {8, 0.3f, -4}
    };
}

BezierScene::BezierScene(Scene& scene, Model& groundModel, Model& sphereModel, Model& carModel)
    : scene(scene), pointModel(sphereModel),
      carShader("shaders/lighting.vert", "shaders/phong.frag"),
      groundShader("shaders/texture.vert", "shaders/phong.frag"),
      markerShader("shaders/basic.vert", "shaders/basic.frag"),
      grassTexture("Models/Texture/grass.png"), motion(initialPoints())
{
    camera.setView(glm::vec3(14, 12, 16), glm::vec3(0));
    carShader.setCamera(&camera);
    groundShader.setCamera(&camera);
    markerShader.setCamera(&camera);

    Light light;
    light.position = glm::vec3(0, 12, 8);
    light.attenuation = glm::vec3(1, 0, 0);
    for (ShaderProgram* shader : {&carShader, &groundShader})
    {
        shader->use();
        shader->setUniform("ambientColor", glm::vec3(0.25f));
        shader->setPointLight(light);
    }

    DrawableObject ground(&groundModel, &groundShader, glm::vec3(0, -0.02f, 0),
                          15.0f, glm::vec3(1), false, &grassTexture);
    ground.textureScale = 15.0f;
    ground.material.specular = glm::vec3(0.02f);
    ground.material.shininess = 4.0f;
    scene.add(ground);

    DrawableObject car(&carModel, &carShader, glm::vec3(0), 1.0f, glm::vec3(0.12f, 0.35f, 0.8f));
    car.transformation = &motion;
    car.material.specular = glm::vec3(0.6f);
    car.material.shininess = 64.0f;
    scene.add(car);

    for (size_t i = 0; i < motion.controlPoints.size(); i++)
    {
        scene.add(DrawableObject(&sphereModel, &markerShader, motion.controlPoints[i],
                                 0.18f, glm::vec3(1)));
        pointIDs.push_back(scene.objects.back().id);
    }
    updateMarkers();

    glGenVertexArrays(1, &lineVAO);
    glGenBuffers(1, &lineVBO);
    glBindVertexArray(lineVAO);
    glBindBuffer(GL_ARRAY_BUFFER, lineVBO);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), nullptr);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));

    printf("Bezier: Tab = vyber bodu, LMB = posun, Shift+LMB = pridat bod. Dalsi kubicky segment potrebuje 3 nove body.\n");
}

BezierScene::~BezierScene()
{
    glDeleteBuffers(1, &lineVBO);
    glDeleteVertexArrays(1, &lineVAO);
}

void BezierScene::updateMarkers()
{
    for (int i = 0; i < (int)pointIDs.size(); i++)
    {
        DrawableObject* marker = scene.findByID(pointIDs[i]);
        marker->position = motion.controlPoints[i];
        marker->color = i == selectedPoint ? glm::vec3(1, 0.9f, 0.1f)
                      : i % 3 == 0 ? glm::vec3(1, 0.25f, 0.1f)
                                   : glm::vec3(0.1f, 0.8f, 1);
    }
}

void BezierScene::selectNextPoint()
{
    selectedPoint = (selectedPoint + 1) % (int)pointIDs.size();
    updateMarkers();
}

void BezierScene::addPoint(const glm::vec3& position)
{
    if (scene.objects.size() >= 255)
        return;

    animationTime = motion.parameterAtTime(animationTime) * motion.secondsPerSegment;
    motion.controlPoints.push_back(position);
    scene.add(DrawableObject(&pointModel, &markerShader, position, 0.18f, glm::vec3(1)));
    pointIDs.push_back(scene.objects.back().id);
    selectedPoint = (int)pointIDs.size() - 1;
}

void BezierScene::processClick(double cursorX, double cursorY, int windowWidth, int windowHeight,
                               bool addNewPoint)
{
    glm::vec4 viewport(0, 0, windowWidth, windowHeight);
    glm::vec3 screenPoint((float)cursorX, (float)(windowHeight - cursorY), 0.0f);
    glm::vec3 nearPoint = glm::unProject(screenPoint, camera.getViewMatrix(),
                                        camera.getProjectionMatrix(), viewport);
    screenPoint.z = 1.0f;
    glm::vec3 farPoint = glm::unProject(screenPoint, camera.getViewMatrix(),
                                       camera.getProjectionMatrix(), viewport);
    glm::vec3 direction = farPoint - nearPoint;

    if (std::abs(direction.y) < 0.0001f)
        return;
    float t = (0.3f - nearPoint.y) / direction.y;
    if (t < 0.0f)
        return;
    glm::vec3 position = nearPoint + direction * t;
    if (addNewPoint)
        addPoint(position);
    else
        motion.controlPoints[selectedPoint] = position;
    updateMarkers();
}

void BezierScene::resize(int width, int height)
{
    camera.updateProjection(width, height);
}

void BezierScene::update(float deltaTime)
{
    animationTime += deltaTime;
}

std::string BezierScene::getWindowTitle() const
{
    glm::vec3 p = motion.controlPoints[selectedPoint];
    char title[200];
    snprintf(title, sizeof(title), "Bezier | P%d (%.1f, %.1f, %.1f) | Body: %zu, segmenty: %d | Tab: vyber, LMB: posun, Shift+LMB: pridat",
             selectedPoint, p.x, p.y, p.z, motion.controlPoints.size(), motion.segmentCount());
    return title;
}

void BezierScene::drawGuides()
{
    std::vector<float> vertices;
    auto add = [&](const glm::vec3& p, const glm::vec3& color)
    {
        vertices.insert(vertices.end(), {p.x, p.y, p.z, color.r, color.g, color.b});
    };
    for (const glm::vec3& point : motion.controlPoints)
        add(point, glm::vec3(0.55f));
    int polygonCount = (int)motion.controlPoints.size();

    const int samples = 80;
    for (int segment = 0; segment < motion.segmentCount(); segment++)
        for (int i = 0; i <= samples; i++)
            add(motion.position(segment, i / (float)samples), glm::vec3(1, 0.6f, 0.1f));

    float parameter = motion.parameterAtTime(animationTime);
    int segment = (int)parameter;
    glm::vec3 point = motion.position(segment, parameter - segment);
    
    glm::vec3 derivative = motion.tangent(segment, parameter - segment);
    add(point + glm::vec3(0, 0.1f, 0), glm::vec3(1, 1, 0));
    add(point + glm::vec3(0, 0.1f, 0) + derivative * 0.25f, glm::vec3(1, 1, 0));

    markerShader.use();
    markerShader.setUniform("modelMatrix", glm::mat4(1));
    markerShader.setUniform("fragmentColor", glm::vec3(1));
    markerShader.setUniform("useVertexColor", 1);
    glBindVertexArray(lineVAO);
    glBindBuffer(GL_ARRAY_BUFFER, lineVBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_DYNAMIC_DRAW);
    glStencilMask(0x00);
    glDepthMask(GL_FALSE);
    glDrawArrays(GL_LINE_STRIP, 0, polygonCount);
    for (int i = 0; i < motion.segmentCount(); i++)
        glDrawArrays(GL_LINE_STRIP, polygonCount + i * (samples + 1), samples + 1);
    glDrawArrays(GL_LINES, polygonCount + motion.segmentCount() * (samples + 1), 2);
    glDepthMask(GL_TRUE);
    glStencilMask(0xFF);
    glUseProgram(0);
}
