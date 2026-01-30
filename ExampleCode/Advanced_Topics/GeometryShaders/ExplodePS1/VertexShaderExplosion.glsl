#version 330 core

/**
\file VertexShaderExplosion.glsl

\brief Pass through Vertex shader.

\param [in] vposition --- vec4 vertex position from memory.
\param [in] vvel --- vec3 random numbers in [0, 1) representing a velocity vector.

\param [out] vs_position --- vec4 vertex position from memory.
\param [out] vs_vel --- vec3 velocity vector.

*/

layout(location = 0) in vec4 vposition;
layout(location = 1) in vec3 vvel;

out vec4 vs_position;
out vec3 vs_vel;

void main()
{
    vs_position = vposition;
    vs_vel = vvel;
}
