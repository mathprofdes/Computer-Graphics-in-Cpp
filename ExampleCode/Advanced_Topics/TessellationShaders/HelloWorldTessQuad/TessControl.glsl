#version 400 core

/**
    \file TessControl.glsl

    \brief Simple tessellation control shader.

    This is a simple GLSL tessellation control shader for quads.  It does
    per-vertex color interpolation on the added vertices.  It sets the
    inner and outer tessellation levels to 10.

    \param [in] color[] --- Array of vec4 color from the vertex data.

    \param [out] Out[] --- Array of structs holding the vertex color values.

*/

layout(vertices = 4) out;

in vec4 color [];

out Tess
{
    vec4 color;
} Out[];

void main()
{
    if(gl_InvocationID == 0)
    {
        gl_TessLevelInner[0] = 10;
        gl_TessLevelInner[1] = 10;

        for(int i = 0; i < 4; i++)
            gl_TessLevelOuter[i] = 10;
    }

    gl_out[gl_InvocationID].gl_Position = gl_in[gl_InvocationID].gl_Position;

    Out[gl_InvocationID].color = color[gl_InvocationID];
}
