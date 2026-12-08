#pragma once

#include "Transformation.h"
#include <glm/vec3.hpp>
#include <vector>

class BezierTransformation : public Transformation
{
public:
    std::vector<glm::vec3> controlPoints;
    float secondsPerSegment = 4.0f;

    BezierTransformation(const glm::vec3& p0, const glm::vec3& p1,
                         const glm::vec3& p2, const glm::vec3& p3);
    explicit BezierTransformation(const std::vector<glm::vec3>& points);

    int segmentCount() const;
    float parameterAtTime(float time) const;
    glm::vec3 position(int segment, float t) const;
    glm::vec3 tangent(int segment, float t) const;
    glm::mat4 getMatrix(float time) override;
};
