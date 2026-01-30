#version 400 core

/**
    \file TessEval.glsl

    \brief Simple tessellation evaluation shader.

    This is a simple GLSL tessellation evaluation shader for triangles.  It does
    per-vertex color interpolation on the added vertices.

    \param [in] In[] --- Array of Tess structs from the vertex data.

    \param [out] vs_color --- The vertex color value.
    \param [out] vs_position --- The vertex position in world coordinates for shading.
    \param [out] vs_normal --- The vertex normal for shading.
    \param [out] vs_tex_coord --- The vertex texture coordinates.
    \param [out] vs_rand --- vec4 random numbers in [0, 1).

*/

layout(triangles, equal_spacing, ccw) in;

out vec4 vs_color;
out vec4 vs_position;
out vec3 vs_normal;
out vec2 vs_tex_coord;
out vec4 vs_rand;

in Tess
{
    vec4 position;
    vec4 color;
    vec3 normal;
    vec2 tex;
    vec4 rand;
} In[];

/**
    \brief Uses the three vertices of the triangle and the tessellation coordinates tc
    to interpolate both vertex and color values.

    \param p1, p2, and p3 --- the three vec4 vertex points or the three vertex colors.
    \param tc --- the gl_TessCoord vector of barycentric coordinates for the interpolation.

*/

vec4 InterpolateTriangle(vec4 p1, vec4 p2, vec4 p3, vec3 tc)
{
    return (tc.x * p1) + (tc.y * p2) + (tc.z * p3);
}

/**
    \brief Uses the three vertices of the triangle and the tessellation coordinates tc
    to interpolate both vertex and color values.

    \param p1, p2, and p3 --- the three vec3 vertex points or the three vertex colors.
    \param tc --- the gl_TessCoord vector of barycentric coordinates for the interpolation.

*/

vec3 InterpolateTriangle(vec3 p1, vec3 p2, vec3 p3, vec3 tc)
{
    return (tc.x * p1) + (tc.y * p2) + (tc.z * p3);
}

/**
    \brief Uses the three vertices of the triangle and the tessellation coordinates tc
    to interpolate both vertex and color values.

    \param p1, p2, and p3 --- the three vec2 vertex points or the three vertex colors.
    \param tc --- the gl_TessCoord vector of barycentric coordinates for the interpolation.

*/

vec2 InterpolateTriangle(vec2 p1, vec2 p2, vec2 p3, vec3 tc)
{
    return (tc.x * p1) + (tc.y * p2) + (tc.z * p3);
}

void main()
{
    vs_color = InterpolateTriangle(In[0].color, In[1].color, In[2].color, gl_TessCoord);
    vs_position = InterpolateTriangle(In[0].position, In[1].position, In[2].position, gl_TessCoord);
    vs_normal = InterpolateTriangle(In[0].normal, In[1].normal, In[2].normal, gl_TessCoord);
    vs_tex_coord = InterpolateTriangle(In[0].tex, In[1].tex, In[2].tex, gl_TessCoord);
    vs_rand = InterpolateTriangle(In[0].rand, In[1].rand, In[2].rand, gl_TessCoord);
}
