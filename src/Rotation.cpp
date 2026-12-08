#include "Rotation.h"
#include <glm/gtc/matrix_transform.hpp>

Rotation::Rotation(float angle, glm::vec3 axis, float speed)
    : angle(angle), axis(axis), speed(speed)
{
}

glm::mat4 Rotation::getMatrix(float time)
{

    return glm::rotate(glm::mat4(1.0f), angle + speed * time, axis);
}
