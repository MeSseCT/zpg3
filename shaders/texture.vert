#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 textureCoordinates;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);
uniform mat3 normalMatrix;
uniform vec3 fragmentColor = vec3(1.0);
uniform float textureScale = 1.0;

out vec2 uv;
out vec3 surfaceColor;
out vec3 worldPosition;
out vec3 worldNormal;

void main()
{
    vec4 worldPoint = modelMatrix * vec4(position, 1.0);
    worldPosition = worldPoint.xyz;
    worldNormal = normalMatrix * normal;
    surfaceColor = fragmentColor;
    uv = textureCoordinates * textureScale;
    gl_Position = projectionMatrix * viewMatrix * worldPoint;
}
