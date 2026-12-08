#include "Translation.h"
#include <glm/gtc/matrix_transform.hpp>

Translation::Translation(glm::vec3 position) : position(position)
{
}

glm::mat4 Translation::getMatrix(float)
{
    return glm::translate(glm::mat4(1.0f), position);
}
