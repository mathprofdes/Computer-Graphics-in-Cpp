#version 330 core

/**
    \file VertexShaderLighting.glsl

    \brief Pass through Vertex shader.

    \param [in] vposition --- vec4 vertex position from memory.
    \param [in] vcolor --- vec4 vertex color from memory.
    \param [in] vnormal --- vec3 normal vector from memory.

    \param [out] color --- vec4 output color to the fragment shader.
    \param [out] position --- vec4 output transformed position (before view and projection)
    to the fragment shader.
    \param [out] normal --- vec3 output transformed normal to the fragment shader.
*/

layout(location = 0) in vec4 vposition;
layout(location = 1) in vec4 vcolor;
layout(location = 2) in vec3 vnormal;

out vec4 position;
out vec4 color;
out vec3 normal;

void main()
{
    color = vcolor;
    normal = vnormal;
    position = vposition;
}
