#version 330 core

/**
\file PassThroughOrConstantFrag.glsl

\brief Dual purpose fragment shader, can act like a pass through fragment shader
or a constant color fragment shader.

\param [in] color --- vec4 color from vertex shader.

*/

struct Information
{
    int pass;
    vec4 constantColor;
};

in vec4 color;
out vec4 col;
uniform Information info;

void main()
{
    if (info.pass != 0)
        col = color;
    else
        col = info.constantColor;
}
