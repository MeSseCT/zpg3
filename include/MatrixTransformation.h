#pragma once

#include "Transformation.h"

class MatrixTransformation : public Transformation
{
    glm::mat4 matrix;

public:
    MatrixTransformation(const glm::mat4& matrix);
    glm::mat4 getMatrix(float time) override;
};
