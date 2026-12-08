#include "MatrixTransformation.h"

MatrixTransformation::MatrixTransformation(const glm::mat4& matrix)
    : matrix(matrix)
{
}

glm::mat4 MatrixTransformation::getMatrix(float)
{
    return matrix;
}
