#version 460 core

in vec3 fragWorldPos;
in vec3 fragNormal;
in vec2 fragTexCoords;

layout (location = 1) uniform mat4 uProjection;
layout (location = 2) uniform mat4 uView;
layout (location = 3) uniform vec3 uColour;
layout (location = 4) uniform vec3 uCameraPos;
layout (location = 7) uniform sampler2D uTexture;
layout (location = 8) uniform sampler2D uSpecularMap;
layout (location = 9) uniform sampler2D uEmissiveMap;



struct Light
{
    vec4 PositionAndRadius;
    vec4 ColourAndAmbient;
    vec4 Specular;
};

layout (std430, binding = 0) readonly buffer LightBuffer{ Light uLights[]; };
layout (std430, binding = 4) readonly buffer ClusterLightCountBuffer { uint uClusterLightCount[]; };
layout (std430, binding = 5) readonly buffer ClusterLightBuffer { uint uClusterLight[]; };


const uint MaxLightsPerCluster = 1100u;
const float shininess = 32.0f;

// We don't use farplane, so we can actually see stuff
const float closeDistance = 0.05;
const float startSlice = 1.0;
const float farDistance = 1000.0;

out vec4 FragColour;


void main()
{
    vec3 N = normalize(fragNormal);
    vec3 V = normalize(uCameraPos - fragWorldPos);
    vec3 albedo = texture(uTexture, fragTexCoords).rgb * uColour;
    float specularMask = texture(uSpecularMap, fragTexCoords).r;
    vec3 emissive = texture(uEmissiveMap, fragTexCoords).rgb;


    vec4 pixelScreenSpacePos = uView * vec4(fragWorldPos, 1.0);
    float distance = -pixelScreenSpacePos.z;
    int slice = clamp(int(floor(log(distance / startSlice) / log(farDistance / startSlice) * 24)), 0, 23);
    vec4 clip = uProjection * pixelScreenSpacePos;
    vec2 NDC = clip.xy / clip.w;

    int column = int((NDC.x * 0.5 + 0.5) * 16);
    int row = int((NDC.y * 0.5 + 0.5) * 9);

    uint slot = (slice * 16*9) + (row * 16) + column;
    uint count = uClusterLightCount[slot];



    vec3 total = vec3(0.0f);
    for (int i = 0; i < count; i++)
    {
        uint lightInClusterIndex = uClusterLight[slot * MaxLightsPerCluster + i];

        vec3 lightPosition = uLights[lightInClusterIndex].PositionAndRadius.xyz;
        float lightRadius = uLights[lightInClusterIndex].PositionAndRadius.w;

        float pixelToLightLength = length(lightPosition - fragWorldPos);

        if (pixelToLightLength >= lightRadius)
            continue;

        float lightFalloff = pow(clamp(1 - pow((pixelToLightLength / lightRadius), 2.0f), 0.0f, 1.0f), 2.0f);

        vec3 L = normalize(lightPosition - fragWorldPos);
        vec3 R = reflect(-L, N);

        vec3 ambient = uLights[lightInClusterIndex].ColourAndAmbient.w * uLights[lightInClusterIndex].ColourAndAmbient.xyz;
        vec3 diffuse = max(dot(N, L), 0.0) * uLights[lightInClusterIndex].ColourAndAmbient.xyz;
        vec3 specular = pow(max(dot(V, R), 0.0f), shininess) * uLights[lightInClusterIndex].Specular.x * specularMask * uLights[lightInClusterIndex].ColourAndAmbient.xyz;

        total += ((ambient + diffuse) * albedo + specular) * lightFalloff;
    }


    total += emissive;
    FragColour = vec4(total, 1.0f);
}