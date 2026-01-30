#version 330 core

/**
    \file PhongMultipleLightsAndTexture.glsl

    \brief Pass through Fragment shader.

    \param [in] fColor --- vec4 input color.

    \param [out] outfColor --- vec4 output color to the frame buffer.
*/

in vec4 fColor;
out vec4 outfColor;

void main()
{
    outfColor = fColor;
}
