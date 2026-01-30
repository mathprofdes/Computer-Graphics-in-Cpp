#version 330 core

/**
    \file GeometryShaderExplosion.glsl

    \brief Geometry shader that creates an explosion by scaling along the velocity vector.

    \param [in] vs_position --- Array of vec4 input positions.
    \param [in] vs_vel --- Array of vec3 velocity vectors.

    \param [out] color --- vec4 output color to the fragment shader.
    \param [out] alpha --- Fading alpha value.

    \param [uniform] PVM --- mat4 transformation matrix in the form projection*view*model.
    \param [uniform] vecscale --- scale for the size of the triangles.
*/

layout(points) in;
layout(points, max_vertices = 1) out;

in vec4 vs_position[];
in vec3 vs_vel[];

uniform mat4 PVM;
uniform float vecscale;

out vec4 color;
out float alpha;

void main()
{
    vec4 position = vs_position[0] + vecscale * vec4(vs_vel[0], 0);
    gl_Position = PVM * position;
    alpha = vecscale * 0.25;
    color = vec4(1.0, 0.5, 0.0, 1.0);
    EmitVertex();
    EndPrimitive();
}
