#version 330 core

/**
\file VertexShaderLighting.glsl

\brief Pass through shader of world coordinates to the tessellation shaders.

\param [in] vposition --- vec4 vertex position from memory.
\param [in] vcolor --- vec4 vertex color from memory.
\param [in] vnormal --- vec3 normal vector from memory.

\param [out] color --- vec4 pass through output color.
\param [out] position --- vec4 pass through output position.
\param [out] normal --- vec3 output pass through normal.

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
    position = vposition;
    normal = vnormal;
}
