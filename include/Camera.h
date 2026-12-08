#pragma once

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>
#include <vector>

class CameraObserver;

class Camera
{
    glm::vec3 eye = glm::vec3(0.0f, 1.7f, 14.0f);
    glm::vec3 target = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 viewMatrix;
    glm::mat4 projectionMatrix = glm::mat4(1.0f);
    float alpha;
    float fi;
    std::vector<CameraObserver*> observers;
    void notify();

public:
    Camera();
    void setView(const glm::vec3& position, const glm::vec3& center);
    void addObserver(CameraObserver* observer);
    void removeObserver(CameraObserver* observer);
    void move(float forward, float right, float vertical);
    void look(float x, float y);
    void updateProjection(int width, int height, bool fitNarrowWindow = false,
                          float farPlane = 100.0f);
    const glm::vec3& getPosition() const { return eye; }
    const glm::vec3& getDirection() const { return target; }
    const glm::mat4& getViewMatrix() const { return viewMatrix; }
    const glm::mat4& getProjectionMatrix() const { return projectionMatrix; }
};
