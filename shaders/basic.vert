#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 color;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);
uniform vec3 fragmentColor = vec3(1.0);
uniform int useVertexColor;

out vec3 surfaceColor;

void main()
{
    surfaceColor = useVertexColor == 1 ? color : fragmentColor;
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(position, 1.0);
}
