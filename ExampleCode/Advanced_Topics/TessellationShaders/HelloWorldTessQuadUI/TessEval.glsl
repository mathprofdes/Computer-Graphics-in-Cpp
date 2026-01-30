#version 400 core

/**
    \file TessEval.glsl

    \brief Simple tessellation evaluation shader.

    This is a simple GLSL tessellation evaluation shader for quads.  It does
    per-vertex color interpolation on the added vertices.

    \param [in] In[] --- Array of vec4 color from the vertex data.

    \param [out] color --- The vertex color value.

*/

layout(quads, equal_spacing, ccw) in;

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
    \brief Uses the four vertices of the quad and the tessellation coordinates tc
    to interpolate both vertex and color values.

    \param p1, p2, p3, and p4 --- the four vertex points or the four vertex colors.
    \param tc --- the gl_TessCoord vector for the interpolation.

*/

vec4 InterpolateQuad(vec4 p1, vec4 p2, vec4 p3, vec4 p4, vec3 tc)
{
    vec4 tp1 = mix(p1, p2, tc.x);
    vec4 tp2 = mix(p3, p4, tc.x);
    return mix(tp1, tp2, tc.y);
}

void main()
{
    gl_Position = InterpolateQuad(gl_in[0].gl_Position,
                                  gl_in[1].gl_Position,
                                  gl_in[2].gl_Position,
                                  gl_in[3].gl_Position,
                                  gl_TessCoord);

    color = InterpolateQuad(In[0].color, In[1].color, In[2].color, In[3].color, gl_TessCoord);
}
