#version 330 core

/**
    \file geom.glsl

    \brief Simple geometry shader that makes three triangles for each input triangle.

    The three triangles created use the three original vertices and the centroid.

    \param [in] color[] --- array of vec4 color from each primitive.
    \param [out] gcolor --- vec4 output color to the fragment shader.

*/

layout(triangles) in;
layout(triangle_strip, max_vertices = 9) out;

in vec4 color[];
out vec4 gcolor;

/**
    \brief Uses the three vertices of the triangle and a weight vector
    to interpolate.

    \param p1, p2, and p3 --- the three vec4 vertex points or the three vertex colors.
    \param tc --- the weight vector for the interpolation.

*/

vec4 InterpolateTriangle(vec4 p1, vec4 p2, vec4 p3, vec3 tc)
{
    return (tc.x * p1) + (tc.y * p2) + (tc.z * p3);
}


void main()
{
    vec4 center = (gl_in[0].gl_Position + gl_in[1].gl_Position + gl_in[2].gl_Position) / 3;

    vec3 weightVector = vec3(1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0);
    vec4 centerColor = InterpolateTriangle(color[0], color[1], color[2], weightVector);

    gl_Position = gl_in[0].gl_Position;
    gcolor = color[0];
    EmitVertex();
    gl_Position = center;
    gcolor = centerColor;
    EmitVertex();
    gl_Position = gl_in[1].gl_Position;
    gcolor = color[1];
    EmitVertex();
    EndPrimitive();

    gl_Position = gl_in[1].gl_Position;
    gcolor = color[1];
    EmitVertex();
    gl_Position = center;
    gcolor = centerColor;
    EmitVertex();
    gl_Position = gl_in[2].gl_Position;
    gcolor = color[2];
    EmitVertex();
    EndPrimitive();

    gl_Position = gl_in[2].gl_Position;
    gcolor = color[2];
    EmitVertex();
    gl_Position = center;
    gcolor = centerColor;
    EmitVertex();
    gl_Position = gl_in[0].gl_Position;
    gcolor = color[0];
    EmitVertex();
    EndPrimitive();
}
