#version 330 core

/**
\file AspectRatioAndMoreVert.glsl

\brief Shader that takes projection, rotation, translation, and scaling
matrices as uniform variables and uses their product as the transformation
matrix for each vertex.

\param [in] icolor --- vec4 color from vertex array.

\param [in] position --- vec4 position from vertex array.

\param [out] color --- vec4 output color to the fragment shader.

*/

layout(location = 0) in vec4 position;
layout(location = 1) in vec4 icolor;

out vec4 color;

struct Matrices
{
    mat4 Projection;
    mat4 Rotation;
    mat4 Scale;
    mat4 Translate;
};

uniform Matrices Mats;

/**
\brief Uses the projection, rotation, translation, and scaling
matrices to transform the point.

\param p --- point to be transformed.

\return The transformed point.

*/

vec4 alter(vec4 p)
{
    mat4 proj = Mats.Projection * Mats.Translate * Mats.Rotation * Mats.Scale;
    return proj*p;
}

void main()
{
    color = icolor;
    gl_Position = alter(position);
}
