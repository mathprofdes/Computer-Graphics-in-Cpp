#version 330 core

/**
\file FragmentShaderViewNormals.glsl

\brief Fragment shader that outputs yellow.

\param [out] fColor --- vec4 output color to the frame buffer.

*/

out vec4 fColor;

void main()
{
    fColor = vec4(1.0, 1.0, 0.0, 1.0);
}
