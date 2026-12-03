#version 460 core

in vec2 fragTexCoords;

layout (location = 3) uniform vec3 uColour;
layout (location = 7) uniform sampler2D uTexture;


out vec4 FragColour;

void main()
{
    FragColour = texture(uTexture, fragTexCoords) * vec4(uColour, 1.0);
}