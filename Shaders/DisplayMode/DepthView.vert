#version 460 core

const vec2 corners[3] = vec2[3](vec2(-1, -1), vec2(3, -1), vec2(-1, 3));

void main()
{
    gl_Position = vec4(corners[gl_VertexID], 0.0, 1.0);
}
