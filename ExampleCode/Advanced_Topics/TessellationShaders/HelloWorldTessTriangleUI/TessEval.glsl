#version 400 core

/**
    \file TessEval.glsl

    \brief Simple tessellation evaluation shader.

    This is a simple GLSL tessellation evaluation shader for triangles.  It does
    per-vertex color interpolation on the added vertices.

    \param [in] In[] --- Array of vec4 color from the vertex data.

    \param [out] color --- The vertex color value.

*/

layout(triangles, equal_spacing, ccw) in;

out vec4 color;

in Tess
{
    vec4 color;
} In[];


/**
    \brief Uses the three vertices of the triangle and the tessellation coordinates tc
    to interpolate both vertex and color values.

    \param p1, p2, and p3 --- the three vertex points or the three vertex colors.
    \param tc --- the gl_TessCoord vector of barycentric coordinates for the interpolation.

*/

vec4 InterpolateTriangle(vec4 p1, vec4 p2, vec4 p3, vec3 tc)
{
    return (tc.x * p1) + (tc.y * p2) + (tc.z * p3);
}

void main()
{
    gl_Position = InterpolateTriangle(gl_in[0].gl_Position,
                                      gl_in[1].gl_Position,
                                      gl_in[2].gl_Position,
                                      gl_TessCoord);

    color = InterpolateTriangle(In[0].color, In[1].color, In[2].color, gl_TessCoord);
}
