#pragma once

#include "Transformation.h"
#include <glm/vec3.hpp>

class Scale : public Transformation
{
public:
    glm::vec3 size;

    Scale(glm::vec3 size);
    glm::mat4 getMatrix(float time) override;
};
