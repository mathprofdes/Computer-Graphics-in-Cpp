#version 330 core

/**
\file AspectRatioAndTransformVert.glsl

\brief Vertex shader using uniform projection and model matrices.

\param [in] icolor --- vec4 color from vertex array.
\param [in] position --- vec4 position from vertex array.
\param [out] color --- vec4 output color to the fragment shader.

*/

layout(location = 0) in vec4 position;
layout(location = 1) in vec4 icolor;

out vec4 color;

uniform mat4 ProjectionMatrix;
uniform mat4 ModelMatrix;

void main()
{
    color = icolor;
    gl_Position = ProjectionMatrix*ModelMatrix*position;
}
