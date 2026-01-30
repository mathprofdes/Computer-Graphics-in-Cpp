#version 330 core

/**
    \file GeometryShaderViewNormals.glsl

    \brief Geometry shader that creates a line segment (vector) representing the
    normal vector to the vertex.

    \param [in] gs_in --- array of vs_info structures holding the position and
    normal for the vertex.

    \param [uniform] PV --- mat4 transformation matrix in the form projection*view.

*/

layout(triangles) in;
layout(line_strip, max_vertices = 6) out;

uniform mat4 PV;
uniform float scale;

in vs_info
{
    vec3 normal;
    vec4 position;
} gs_in[];

void GenerateLine(int i)
{
    gl_Position = PV * gs_in[i].position;
    EmitVertex();
    gl_Position = PV * (gs_in[i].position + vec4(gs_in[i].normal, 0) * scale);
    EmitVertex();
    EndPrimitive();
}

void main()
{
    GenerateLine(0);
    GenerateLine(1);
    GenerateLine(2);
}
