#version 330 core

/**
\file VertexShaderViewNormals.glsl

\brief Pass through vertex shader for the normals.

\param [in] vposition --- vec4 vertex position from memory.
\param [in] vnormal --- vec3 normal vector from memory.

\param [out] color --- Constant so that it links with the tessellation shader.
\param [out] position --- Input position.
\param [out] normal --- Input normal.
\param [out] tex_coord --- Constant so that it links with the tessellation shader.

*/

layout(location = 0) in vec4 vposition;
layout(location = 2) in vec3 vnormal;

out vec4 color;
out vec4 position;
out vec3 normal;
out vec2 tex_coord;

void main()
{
    color = vec4(1.0, 1.0, 0.0, 1.0);
    position = vposition;
    normal = vnormal;
    tex_coord = vec2(0.0, 0.0);
}
