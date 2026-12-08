#pragma once

#include <glm/vec3.hpp>

struct Material
{
    glm::vec3 ambient = glm::vec3(1.0f);
    glm::vec3 diffuse = glm::vec3(1.0f);
    glm::vec3 specular = glm::vec3(0.2f);
    float shininess = 32.0f;
};
