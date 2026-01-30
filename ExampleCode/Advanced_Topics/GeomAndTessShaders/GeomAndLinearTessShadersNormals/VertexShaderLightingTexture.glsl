#version 330 core

/**
\file VertexShaderLightingTexture.glsl

\brief Pass through Vertex shader.

\param [in] vposition --- vec4 vertex position from memory.
\param [in] vcolor --- vec4 vertex color from memory.
\param [in] vnormal --- vec3 normal vector from memory.
\param [in] in_tex_coord --- vec2 texture coordinates from memory.

\param [out] position --- vec4 vertex position from memory.
\param [out] color --- vec4 vertex color from memory.
\param [out] normal --- vec3 normal vector from memory.
\param [out] tex_coord --- vec2 texture coordinates from memory.

*/

layout(location = 0) in vec4 vposition;
layout(location = 1) in vec4 vcolor;
layout(location = 2) in vec3 vnormal;
layout(location = 3) in vec2 in_tex_coord;

out vec4 color;
out vec4 position;
out vec3 normal;
out vec2 tex_coord;

void main()
{
    tex_coord = in_tex_coord;
    color = vcolor;
    normal = vnormal;
    position = vposition;
}
