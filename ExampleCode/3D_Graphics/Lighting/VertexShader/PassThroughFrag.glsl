#version 330 core

/**
\file PassThroughFrag.glsl

\brief Simple pass through fragment shader.

This is a simple GLSL pass through fragment shader.

\param [in] fColor --- vec4 color from vertex shader.

*/

in vec4 fColor;
out vec4 col;

void main()
{
    col = fColor;
}
