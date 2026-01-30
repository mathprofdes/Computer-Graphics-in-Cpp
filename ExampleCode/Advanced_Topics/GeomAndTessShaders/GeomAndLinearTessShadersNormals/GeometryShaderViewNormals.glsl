#version 330 core

/**
    \file GeometryShaderViewNormals.glsl

    \brief Geometry shader that creates a line segment (vector) representing the
    normal vector to the vertex.

    \param [in] position[] --- Array of positions.
    \param [in] color[] --- Array of colors. So that it links with the tessellation shader.
    \param [in] normal[] --- Array of normals.
    \param [in] tex_coord[] --- Array of texture coordinates. So that it links with the tessellation shader.

    \param [uniform] PV --- mat4 transformation matrix in the form projection*view.
    \param [uniform] scale --- scale of the normal vector.

*/

layout(triangles) in;
layout(line_strip, max_vertices = 6) out;

uniform mat4 PV;
uniform float scale;

in vec4 position[];
in vec4 color[];
in vec3 normal[];
in vec2 tex_coord[];

void GenerateLine(int i)
{
    gl_Position = PV * position[i];
    EmitVertex();
    gl_Position = PV * (position[i] + vec4(normal[i], 0) * scale);
    EmitVertex();
    EndPrimitive();
}

void main()
{
    for(int i = 0; i < position.length(); i++)
        GenerateLine(i);
}
