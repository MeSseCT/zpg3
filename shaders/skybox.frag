#version 330 core

in vec3 textureDirection;
out vec4 FragColor;

uniform samplerCube skybox;
uniform vec3 tint;

void main()
{
    FragColor = vec4(texture(skybox, textureDirection).rgb * tint, 1.0);
}
