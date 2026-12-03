#version 460 core

layout (location = 1) uniform mat4 uProjection;
layout (location = 7) uniform sampler2D uDepthTexture;

struct Box
{
    vec4 Min;
    vec4 Max;
};

layout (std430, binding = 3) readonly buffer BoxBuffer { Box uBoxes[]; };
layout (std430, binding = 4) readonly buffer TileLightCountBuffer { uint uClusterLightCount[]; };


out vec4 FragColour;

// We don't use farplane, so we can actually see stuff
const float closeDistance = 0.05;
const float startSlice = 1.0;
const float farDistance = 1000.0;


void main()
{
    float depthAtPixel = texelFetch(uDepthTexture, ivec2(gl_FragCoord.xy), 0).r;
    if (depthAtPixel == 1.0)
    {
        FragColour = vec4(0, 0, 0, 1);
        return;
    }

    // Reversed formula: depthAtPixel = (NDC+1)/2
    float NDC = (depthAtPixel * 2) - 1;




    // Need D, so use algebra on this formula: NDC = (B-A*D) / D
    /*
    float A = uProjection[2][2];
    float B = uProjection[3][2];
    */
    float distance = uProjection[3][2] / (NDC + uProjection[2][2]);


    // We now need to make the distance into colour
    int slice = clamp(int(floor(log(distance / startSlice) / log(farDistance / startSlice) * 24)), 0, 23);

    ivec2 screenSize = textureSize(uDepthTexture, 0);
    int column = int(gl_FragCoord.x / screenSize.x * 16);
    int row = int(gl_FragCoord.y / screenSize.y * 9);

    uint slot = (slice * 16*9) + (row * 16) + column;

    float NDCx = gl_FragCoord.x / screenSize.x * 2.0 - 1.0;
    float NDCy = gl_FragCoord.y / screenSize.y * 2.0 - 1.0;

    vec4 fuckedUpPoint = inverse(uProjection) * vec4(NDCx, NDCy, NDC, 1);
    vec3 pixelPoint = fuckedUpPoint.xyz / fuckedUpPoint.w;

    uint clusterLightCount = uClusterLightCount[slot];
    float amount = clamp(clusterLightCount / 512.0, 0.0, 1.0);
    vec3 colour;
    if (clusterLightCount >= 1100)
    {
        colour = vec3(0, 1, 0);
    }
    else
    {
        colour = mix(vec3(0, 0, 1), vec3(1, 0, 0), amount);
    }

    FragColour = vec4(colour, 1.0);
}
