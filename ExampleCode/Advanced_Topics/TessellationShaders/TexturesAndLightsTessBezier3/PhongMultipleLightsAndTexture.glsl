#version 330 core

/**
    \file PhongMultipleLightsAndTexture.glsl

    \brief Fragment shader that renders the texture using the input color.

    \param [in] fColor --- vec4 input color.

    \param [out] outfColor --- vec4 output color to the frame buffer.

    \param [uniform] useTexture --- boolean that determines if the texture is used.
    \param [uniform] textrans --- mat4 texture transformation.
    \param [uniform] tex1 --- sampler2D, the texture.
*/

uniform bool useTexture;
uniform mat4 textrans;
uniform sampler2D tex1;

in vec4 fColor;
in vec2 tex_coord;

out vec4 outfColor;

void main()
{
    outfColor = fColor;

    if(useTexture)
    {
        vec4 texhom = vec4(tex_coord, 0, 1);
        vec4 transtex = textrans * texhom;
        vec2 transtex2 = vec2(transtex);

        outfColor = 0.25 * outfColor + 0.75 * texture(tex1, transtex2);
    }

    outfColor = min(outfColor, vec4(1.0));
}
