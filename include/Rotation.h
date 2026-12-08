#pragma once

#include "Transformation.h"
#include <glm/vec3.hpp>

class Rotation : public Transformation
{
public:
    float angle;
    glm::vec3 axis;
    float speed;

    Rotation(float angle, glm::vec3 axis, float speed = 0.0f);
    glm::mat4 getMatrix(float time) override;
};
