#version 330 core

in vec3 surfaceColor;
out vec4 FragColor;

void main()
{
    FragColor = vec4(surfaceColor, 1.0);
}
