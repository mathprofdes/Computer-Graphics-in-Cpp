#version 330 core

/**
\file geom.glsl

\brief Simple geometry shader that makes three triangles for each input triangle.

The three triangles created use the three original vertices and the centriod.

\param [in] color[] --- array of vec4 color from each primitive.
\param [out] gcolor --- vec4 output color to the fragment shader.

*/

layout (triangles) in;
layout (triangle_strip, max_vertices = 9) out;

in vec4 color[];
out vec4 gcolor;

void main() {
    vec4 center = (gl_in[0].gl_Position + gl_in[1].gl_Position + gl_in[2].gl_Position)/3;

    gl_Position = gl_in[0].gl_Position;
    gcolor = color[0];
    EmitVertex();
    gl_Position = center;
    gcolor = color[0];
    EmitVertex();
    gl_Position = gl_in[1].gl_Position;
    gcolor = color[1];
    EmitVertex();
    EndPrimitive();

    gl_Position = gl_in[1].gl_Position;
    gcolor = color[1];
    EmitVertex();
    gl_Position = center;
    gcolor = color[1];
    EmitVertex();
    gl_Position = gl_in[2].gl_Position;
    gcolor = color[2];
    EmitVertex();
    EndPrimitive();

    gl_Position = gl_in[2].gl_Position;
    gcolor = color[2];
    EmitVertex();
    gl_Position = center;
    gcolor = color[2];
    EmitVertex();
    gl_Position = gl_in[0].gl_Position;
    gcolor = color[0];
    EmitVertex();
    EndPrimitive();
}
