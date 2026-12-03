#version 460 core

layout (location = 0) in vec3 localPos;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 texCoords;
layout (location = 3) in mat4 aModel;

layout (location = 1) uniform mat4 uProjection;
layout (location = 2) uniform mat4 uView;

out vec3 fragWorldPos;
out vec3 fragNormal;
out vec2 fragTexCoords;

invariant gl_Position;
void main()
{
    vec4 worldPos = aModel * vec4(localPos, 1.0f);

    gl_Position = uProjection * uView * worldPos;

    fragWorldPos = worldPos.xyz;
    fragNormal = transpose(inverse(mat3(aModel))) * normal;
    fragTexCoords = texCoords;
}
