#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 color;
layout (location = 2) in vec3 normal;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform mat3 normalMatrix;
uniform vec3 fragmentColor;
uniform int useVertexColor;
uniform int isTree;

out vec3 surfaceColor;
out vec3 worldPosition;
out vec3 worldNormal;
out vec2 uv;

void main()
{
    surfaceColor = useVertexColor == 1 ? color : fragmentColor;
    if (isTree == 1)
        surfaceColor = gl_VertexID > 36443 ? fragmentColor : vec3(0.35, 0.18, 0.07);
    vec4 worldPoint = modelMatrix * vec4(position, 1.0); // local to world 
    worldPosition = worldPoint.xyz;
    worldNormal = normalMatrix * normal;
    uv = vec2(0.0);
    gl_Position = projectionMatrix * viewMatrix * worldPoint;
}
