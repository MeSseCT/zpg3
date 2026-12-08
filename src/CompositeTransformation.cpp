#include "CompositeTransformation.h"

void CompositeTransformation::add(Transformation* transformation)
{
    transformations.push_back(transformation);
}

glm::mat4 CompositeTransformation::getMatrix(float time)
{
    glm::mat4 matrix(1.0f);
    for (Transformation* transformation : transformations)
        matrix = matrix * transformation->getMatrix(time);
    return matrix;
}
