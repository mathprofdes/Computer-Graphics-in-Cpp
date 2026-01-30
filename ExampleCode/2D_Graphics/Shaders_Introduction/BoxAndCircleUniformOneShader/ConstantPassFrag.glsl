#version 330 core

/**
\file ConstantPassFrag.glsl

\brief Shader that combines the pass through shader and the constant color shader.

\param [in] color --- vec4 color from vertex shader.

\param ConstantColor --- uniform variable for a single color.

\param plottype --- uniform variable for which shader to use, vertex color or constant color.

*/

in vec4 color;

uniform int plottype;
uniform vec4 ConstantColor;

void main()
{
    if (plottype == 1)
        gl_FragColor = color;
    else
        gl_FragColor = ConstantColor;
}
