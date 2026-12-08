#version 330 core

layout (location = 0) in vec3 position;
layout (location = 2) in vec3 normal;
layout (location = 3) in mat4 instanceMatrix;

uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform vec3 fragmentColor;
uniform int isTree;

out vec3 surfaceColor;
out vec3 worldPosition;
out vec3 worldNormal;
out vec2 uv;

void main()
{
    surfaceColor = fragmentColor;
    if (isTree == 1)
        surfaceColor = gl_VertexID > 36443 ? fragmentColor : vec3(0.35, 0.18, 0.07);
    surfaceColor *= 0.3 + 0.7 * abs(normal.y);

    vec4 worldPoint = instanceMatrix * vec4(position, 1.0);
    worldPosition = worldPoint.xyz;
    worldNormal = mat3(instanceMatrix) * normal;
    uv = vec2(0.0);
    gl_Position = projectionMatrix * viewMatrix * worldPoint;
}
