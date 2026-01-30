#version 330 core

/**
    \file FragmentShaderAxes.glsl

    \brief Pass through Fragment shader that passes the color on to the rendering.
    THe transformed position of the vertex was to be done in the vertex shader.

    \param [in] color --- vec4 vertex color from memory.

    \param [out] fColor --- vec4 output color to the frame buffer.
*/

in vec4 color;

out vec4 fColor;

void main()
{
    fColor = color;
}
