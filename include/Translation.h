#pragma once

#include "Transformation.h"
#include <glm/vec3.hpp>

class Translation : public Transformation
{
public:
    glm::vec3 position;

    Translation(glm::vec3 position);
    glm::mat4 getMatrix(float time) override;
};
