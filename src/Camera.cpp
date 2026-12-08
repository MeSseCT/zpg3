#include "Camera.h"
#include "CameraObserver.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>
#include <cmath>
#include <algorithm>

Camera::Camera() : alpha(glm::half_pi<float>()), fi(-glm::half_pi<float>())
{
    viewMatrix = glm::lookAt(eye, eye + target, up);
}

void Camera::setView(const glm::vec3& position, const glm::vec3& center)
{
    eye = position;
    target = glm::normalize(center - eye);
    alpha = std::acos(glm::clamp(target.y, -1.0f, 1.0f));
    fi = std::atan2(target.z, target.x);
    viewMatrix = glm::lookAt(eye, eye + target, up);
    notify();
}

void Camera::addObserver(CameraObserver* observer)
{
    observers.push_back(observer);
    observer->updateCamera(viewMatrix, projectionMatrix);
}

void Camera::removeObserver(CameraObserver* observer)
{
    observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
}

void Camera::notify()
{
    for (CameraObserver* observer : observers)
        observer->updateCamera(viewMatrix, projectionMatrix);
}

void Camera::move(float forward, float right, float vertical)
{
    if (forward == 0.0f && right == 0.0f && vertical == 0.0f)
        return;
    glm::vec3 direction = glm::normalize(target);
    eye += direction * forward + glm::normalize(glm::cross(direction, up)) * right;
    eye.y += vertical;
    viewMatrix = glm::lookAt(eye, eye + target, up);
    notify();
}

void Camera::look(float x, float y)
{
    fi += x * 0.003f;
    fi = std::fmod(fi, glm::two_pi<float>());
    alpha = glm::clamp(alpha + y * 0.003f, 0.05f, glm::pi<float>() - 0.05f);
    target.x = std::sin(alpha) * std::cos(fi);
    target.z = std::sin(alpha) * std::sin(fi);
    target.y = std::cos(alpha);
    viewMatrix = glm::lookAt(eye, eye + target, up);
    notify();
}

void Camera::updateProjection(int width, int height, bool fitNarrowWindow, float farPlane)
{
    if (width > 0 && height > 0)
    {
        const float aspect = static_cast<float>(width) / static_cast<float>(height);
        float verticalFov = glm::radians(60.0f);
        if (fitNarrowWindow)
            verticalFov = 2.0f * std::atan(std::tan(verticalFov * 0.5f) / std::min(aspect, 1.0f));
        projectionMatrix = glm::perspective(verticalFov, aspect, 0.1f, farPlane);
        notify();
    }
}
