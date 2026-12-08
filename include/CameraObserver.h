#pragma once

#include <glm/mat4x4.hpp>

class CameraObserver
{
public:
    virtual void updateCamera(const glm::mat4& view, const glm::mat4& projection) = 0;
    virtual ~CameraObserver() = default;
};
