#version 330 core

layout (location = 0) in vec3 position;

uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

out vec3 textureDirection;

void main()
{
    textureDirection = position;

    mat4 rotationOnlyViewMatrix = mat4(mat3(viewMatrix));
    vec4 projectedPosition = projectionMatrix * rotationOnlyViewMatrix * vec4(position, 1.0);

    gl_Position = projectedPosition;
}
