#version 330 core

/**
    \file FragmentShaderExplosion.glsl

    \brief Pass through on color and sets alpha by an incoming value.

    \param [in] color --- vec4 vertex color from memory.
    \param [in] alpha --- Fading alpha value.

    \param [out] fColor --- vec4 output color to the frame buffer.
*/

in vec4 color;
in float alpha;

out vec4 fColor;

void main()
{
    fColor = color;

    float alp = 1;
    if(alpha > 1.570796326794896)  //  Pi/2
        alp = 0;
    else
        alp = cos(alpha);

    fColor.a = alp;

}
