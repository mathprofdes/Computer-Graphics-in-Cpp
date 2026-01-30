#version 400 core

/**
    \file TessControl.glsl

    \brief Simple tessellation control shader.

    This is a simple GLSL tessellation control shader for triangles.  It
    is essentually a pass through shader.  It sets the inner and outer
    tessellation levels to InnerTessVal and OuterTessVal respectively.

    \param [in] vs_color[] --- Array of vec4 color from the vertex data.
    \param [in] vs_position[] --- Array of vec4 positions from the vertex data.
    \param [in] vs_normal[] --- Array of vec3 normals from the vertex data.
    \param [in] vs_tex_coord[] --- Array of vec2 texture coordinates from the vertex data.
    \param [in] vs_rand --- Array of vec4 pseudo-random numbers.

    \param [out] Out[] --- Array of structs holding the vertex color values.

    \param [uniform] InnerTessVal --- Number of inner divisions.
    \param [uniform] OuterTessVal --- Number of outer divisions.

*/

layout(vertices = 3) out;

in vec4 vs_color[];
in vec4 vs_position[];
in vec3 vs_normal[];
in vec2 vs_tex_coord[];
in vec4 vs_rand[];

uniform int InnerTessVal;
uniform int OuterTessVal;

out Tess
{
    vec4 position;
    vec4 color;
    vec3 normal;
    vec2 tex;
    vec4 rand;
} Out[];

void main()
{
    int InnerTess = InnerTessVal;
    int OuterTess = OuterTessVal;

    if(InnerTess < 1)
        InnerTess = 1;
    if(OuterTess < 1)
        OuterTess = 1;

    if(gl_InvocationID == 0)
    {
        gl_TessLevelInner[0] = InnerTess;

        for(int i = 0; i < 3; i++)
            gl_TessLevelOuter[i] = OuterTess;
    }

    Out[gl_InvocationID].color = vs_color[gl_InvocationID];
    Out[gl_InvocationID].position = vs_position[gl_InvocationID];
    Out[gl_InvocationID].normal = vs_normal[gl_InvocationID];
    Out[gl_InvocationID].tex = vs_tex_coord[gl_InvocationID];
    Out[gl_InvocationID].rand = vs_rand[gl_InvocationID];
}
