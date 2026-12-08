#include "BezierTransformation.h"
#include <glm/geometric.hpp>
#include <glm/mat4x3.hpp>
#include <glm/matrix.hpp>
#include <cmath>

static const glm::mat4 A(
    glm::vec4(-1.0f,  3.0f, -3.0f, 1.0f),
    glm::vec4( 3.0f, -6.0f,  3.0f, 0.0f),
    glm::vec4(-3.0f,  3.0f,  0.0f, 0.0f),
    glm::vec4( 1.0f,  0.0f,  0.0f, 0.0f));

BezierTransformation::BezierTransformation(const glm::vec3& p0, const glm::vec3& p1,
                                           const glm::vec3& p2, const glm::vec3& p3)
    : controlPoints{p0, p1, p2, p3}
{
}

BezierTransformation::BezierTransformation(const std::vector<glm::vec3>& points)
    : controlPoints(points)
{
}

int BezierTransformation::segmentCount() const
{
    return ((int)controlPoints.size() - 1) / 3;
}

float BezierTransformation::parameterAtTime(float time) const
{
    return std::fmod(time / secondsPerSegment, (float)segmentCount());
}

glm::vec3 BezierTransformation::position(int segment, float t) const
{
    int i = segment * 3;
    glm::mat4x3 B(controlPoints[i], controlPoints[i + 1],
                  controlPoints[i + 2], controlPoints[i + 3]);
    glm::vec4 parameters(t*t*t, t*t, t, 1.0f);
    return parameters * A * glm::transpose(B);
}

glm::vec3 BezierTransformation::tangent(int segment, float t) const
{
    int i = segment * 3;
    glm::mat4x3 B(controlPoints[i], controlPoints[i + 1],
                  controlPoints[i + 2], controlPoints[i + 3]);
    glm::vec4 parameters(3.0f*t*t, 2.0f*t, 1.0f, 0.0f);
    return parameters * A * glm::transpose(B);
}

glm::mat4 BezierTransformation::getMatrix(float time)
{
    float parameter = parameterAtTime(time);
    int segment = (int)parameter;
    float t = parameter - segment;
    glm::vec3 direction = tangent(segment, t);

    glm::mat4 matrix(1.0f);
    matrix[3] = glm::vec4(position(segment, t), 1.0f);
    if (glm::dot(direction, direction) < 0.000001f)
        return matrix;

    glm::vec3 forward = glm::normalize(direction);
    glm::vec3 up(0.0f, 1.0f, 0.0f);
    if (std::abs(glm::dot(forward, up)) > 0.99f)
        up = glm::vec3(0.0f, 0.0f, 1.0f);
    glm::vec3 side = glm::normalize(glm::cross(forward, up));
    up = glm::cross(side, forward);

    matrix[0] = glm::vec4(forward, 0.0f);
    matrix[1] = glm::vec4(up, 0.0f);
    matrix[2] = glm::vec4(side, 0.0f);
    return matrix;
}
