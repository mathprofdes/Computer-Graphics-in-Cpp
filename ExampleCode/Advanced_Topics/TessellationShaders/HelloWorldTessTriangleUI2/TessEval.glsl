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

/**
    \brief Uses the three vertices of the triangle and the tessellation coordinates tc
    to interpolate vertex values pinching towards the center of the triangle.

    \param p1, p2, and p3 --- the three vertex points or the three vertex colors.
    \param tc --- the gl_TessCoord vector of barycentric coordinates for the interpolation.

*/

vec4 InterpolateVertexTriangle(vec4 p1, vec4 p2, vec4 p3, vec3 tc)
{
    vec4 center = (p1 + p2 + p3) / 3;
    vec4 intpt = InterpolateTriangle(p1, p2, p3, tc);

    float factor = max(tc.x, tc.y);
    factor = max(factor, tc.z);

    vec4 newpt = factor*(intpt - center) + center;

    return newpt;
}

/**
    \brief Uses the three vertices of the triangle and the tessellation coordinates tc
    to interpolate vertex values and translating the triangles by (0.25, 0.1).

    \param p1, p2, and p3 --- the three vertex points or the three vertex colors.
    \param tc --- the gl_TessCoord vector of barycentric coordinates for the interpolation.

*/

vec4 InterpolateVertexTriangle2(vec4 p1, vec4 p2, vec4 p3, vec3 tc)
{
    vec4 intpt = InterpolateTriangle(p1, p2, p3, tc);
    vec4 newpt = intpt + vec4(0.25, 0.1, 0, 1);

    return newpt;
}

void main()
{
    gl_Position = InterpolateVertexTriangle(gl_in[0].gl_Position,
                                            gl_in[1].gl_Position,
                                            gl_in[2].gl_Position,
                                            gl_TessCoord);

    color = InterpolateTriangle(In[0].color, In[1].color, In[2].color, gl_TessCoord);
}
