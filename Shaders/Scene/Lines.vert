#version 460 core

layout (location = 0) in vec3 localPos;
layout (location = 1) in vec3 colour;

layout (location = 1) uniform mat4 uProjection;
layout (location = 2) uniform mat4 uView;

out vec3 LineColour;

void main()
{
    LineColour = colour;
    gl_Position = uProjection * uView * vec4(localPos, 1.0);
}
