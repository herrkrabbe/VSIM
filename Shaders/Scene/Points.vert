#version 460 core

layout (location = 0) in vec3 localPos;

layout (location = 1) uniform mat4 uProjection;
layout (location = 2) uniform mat4 uView;

void main()
{
    gl_Position = uProjection * uView * vec4(localPos, 1.0);

}
