#include "Scale.h"
#include <glm/gtc/matrix_transform.hpp>

Scale::Scale(glm::vec3 size) : size(size)
{
}

glm::mat4 Scale::getMatrix(float)
{
    return glm::scale(glm::mat4(1.0f), size);
}
