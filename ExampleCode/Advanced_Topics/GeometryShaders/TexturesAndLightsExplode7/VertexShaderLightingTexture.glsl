#version 330 core

/**
\file VertexShaderLightingTexture.glsl

\brief Pass through Vertex shader.  Calculations moved to the geometry shader.

\param [in] vposition --- vec4 vertex position from memory.
\param [in] vcolor --- vec4 vertex color from memory.
\param [in] vnormal --- vec3 normal vector from memory.
\param [in] in_tex_coord --- vec2 texture coordinates from memory.
\param [in] vrand --- vec4 random numbers in [0, 1).

\param [out] vs_position --- vec4 vertex position from memory.
\param [out] vs_color --- vec4 vertex color from memory.
\param [out] vs_normal --- vec3 normal vector from memory.
\param [out] vs_tex_coord --- vec2 texture coordinates from memory.
\param [out] vs_rand --- vec4 random numbers in [0, 1).

*/

layout(location = 0) in vec4 vposition;
layout(location = 1) in vec4 vcolor;
layout(location = 2) in vec3 vnormal;
layout(location = 3) in vec2 in_tex_coord;
layout(location = 4) in vec4 vrand;

out vec4 vs_color;
out vec4 vs_position;
out vec3 vs_normal;
out vec2 vs_tex_coord;
out vec4 vs_rand;

void main()
{
    vs_tex_coord = in_tex_coord;
    vs_color = vcolor;
    vs_normal = vnormal;
    vs_position = vposition;
    vs_rand = vrand;
}
