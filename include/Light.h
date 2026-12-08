#pragma once

#include <glm/vec3.hpp>

enum LightType
{
    PointLight,
    DirectionalLight,
    SpotLight
};

struct Light
{
    LightType type = PointLight;
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 direction = glm::vec3(0.0f, -1.0f, 0.0f);
    glm::vec3 color = glm::vec3(1.0f);
    float intensity = 1.0f;
    glm::vec3 attenuation = glm::vec3(1.0f, 0.09f, 0.032f);
    float innerCutoff = 0.0f;
    float outerCutoff = 0.0f;
    bool enabled = true;
};
