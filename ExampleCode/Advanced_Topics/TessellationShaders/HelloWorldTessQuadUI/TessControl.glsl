#version 400 core

/**
    \file TessControl.glsl

    \brief Simple tessellation control shader.

    This is a simple GLSL tessellation control shader for quads.  It does
    per-vertex color interpolation on the added vertices.  It sets the
    inner and outer tessellation levels to 10.

    \param [in] color[] --- Array of vec4 color from the vertex data.
    \param [out] Out[] --- Array of structs holding the vertex color values.

    \param [uniform] InnerTessVal --- Number of inner divisions.
    \param [uniform] OuterTessVal --- Number of outer divisions.

*/

layout(vertices = 4) out;

in vec4 color [];
uniform int InnerTessVal;
uniform int OuterTessVal;

out Tess
{
    vec4 color;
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
        gl_TessLevelInner[1] = InnerTess;

        for(int i = 0; i < 4; i++)
            gl_TessLevelOuter[i] = OuterTess;
    }

    gl_out[gl_InvocationID].gl_Position = gl_in[gl_InvocationID].gl_Position;
    Out[gl_InvocationID].color = color[gl_InvocationID];
}
