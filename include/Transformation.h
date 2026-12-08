#pragma once

#include <glm/mat4x4.hpp>

class Transformation
{
public:
    virtual glm::mat4 getMatrix(float time) = 0;
    virtual ~Transformation() = default;
};
