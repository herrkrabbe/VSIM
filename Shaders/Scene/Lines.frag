#version 460 core

in vec3 LineColour;
out vec4 FragColour;

void main()
{
    FragColour = vec4(LineColour, 1.0);
}
