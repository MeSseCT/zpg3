#pragma once

#include "Transformation.h"
#include <vector>

class CompositeTransformation : public Transformation
{
public:
    std::vector<Transformation*> transformations;

    void add(Transformation* transformation);
    glm::mat4 getMatrix(float time) override;
};
