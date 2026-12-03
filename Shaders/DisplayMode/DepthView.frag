#version 460 core

layout (location = 1) uniform mat4 uProjection;
layout (location = 7) uniform sampler2D uDepthTexture;

out vec4 FragColour;

// We don't use farplane, so we can actually see stuff
const float viewRange = 100.0;

void main()
{
    float depthAtPixel = texelFetch(uDepthTexture, ivec2(gl_FragCoord.xy), 0).r;

    // Reversed formula: depthAtPixel = (NDC+1)/2
    float NDC = (depthAtPixel * 2) - 1;



    // Need D, so use algebra on this formula: NDC = (B-A*D) / D
    /*
    float A = uProjection[2][2];
    float B = uProjection[3][2];
    */
    float distance = uProjection[3][2] / (NDC + uProjection[2][2]);


    // We now need to make the distance into colour
    float greyScaleOfPixel = clamp(distance / viewRange, 0, 1);
    FragColour = vec4(greyScaleOfPixel, greyScaleOfPixel, greyScaleOfPixel, 1.0);
}
