#version 330 core

/**
    \file VertexShaderAxes.glsl

    \brief Vertex pass through shader that incorporates the transformation of
    vertices by a projection*view*model matrix.

    \param [in] vposition --- vec4 vertex position from memory.
    \param [in] vcolor --- vec4 vertex color from memory.

    \param [out] color --- vec4 output color to the fragment shader.

    \param [uniform] PVM --- mat4 transformation matrix in the form projection*view*model.

*/

layout(location = 0) in vec4 vposition;
layout(location = 1) in vec4 vcolor;

uniform mat4 PVM;

out vec4 color;

void main()
{
    color = vcolor;
    gl_Position = PVM * vposition;
}
