#version 400 core

/**
    \file TessEval.glsl

    \brief Simple tessellation evaluation shader.

    This is a GLSL tessellation evaluation shader for Bezier interpolation
    of triangles. The tessellation control and evaluation shaders, with some
    minor alterations, were taken from Tutorial 31: PN Triangles Tessellation
    from http://ogldev.org/.

    \param [in] outPatch[] --- Array of OutputPatch structs holding the vertex
    color, normal, texture, and control point values.

    \param [out] vs_color --- The vertex color value.
    \param [out] vs_position --- The transformed position of the vertex in world coordinates
    for use in the lighting calculations.
    \param [out] vs_normal --- The transformed normal of the vertex for use in the lighting
    calculations.
    \param [out] vs_tex_coord --- The texture coordinate of the vertex.
    \param [out] vs_rand --- vec4 random numbers in [0, 1).
*/

layout(triangles, equal_spacing, ccw) in;

struct OutputPatch
{
    vec3 WorldPos_B030;
    vec3 WorldPos_B021;
    vec3 WorldPos_B012;
    vec3 WorldPos_B003;
    vec3 WorldPos_B102;
    vec3 WorldPos_B201;
    vec3 WorldPos_B300;
    vec3 WorldPos_B210;
    vec3 WorldPos_B120;
    vec3 WorldPos_B111;
    vec3 Normal[3];
    vec2 TexCoord[3];
    vec4 rand[3];
    vec4 color;
};

in OutputPatch outPatch[];
OutputPatch oPatch;

out vec4 vs_position;
out vec4 vs_color;
out vec3 vs_normal;
out vec2 vs_tex_coord;
out vec4 vs_rand;

vec2 InterpolateTriangle(vec2 v0, vec2 v1, vec2 v2)
{
    return vec2(gl_TessCoord.x) * v0 + vec2(gl_TessCoord.y) * v1 + vec2(gl_TessCoord.z) * v2;
}

vec3 InterpolateTriangle(vec3 v0, vec3 v1, vec3 v2)
{
    return vec3(gl_TessCoord.x) * v0 + vec3(gl_TessCoord.y) * v1 + vec3(gl_TessCoord.z) * v2;
}

vec4 InterpolateTriangle(vec4 v0, vec4 v1, vec4 v2)
{
    return vec4(gl_TessCoord.x) * v0 + vec4(gl_TessCoord.y) * v1 + vec4(gl_TessCoord.z) * v2;
}

void main()
{
    oPatch = outPatch[0];

    float u = gl_TessCoord.x;
    float v = gl_TessCoord.y;
    float w = gl_TessCoord.z;

    float uPow3 = pow(u, 3);
    float vPow3 = pow(v, 3);
    float wPow3 = pow(w, 3);
    float uPow2 = pow(u, 2);
    float vPow2 = pow(v, 2);
    float wPow2 = pow(w, 2);

    vec3 xyzposition = oPatch.WorldPos_B300 * wPow3 +
                       oPatch.WorldPos_B030 * uPow3 +
                       oPatch.WorldPos_B003 * vPow3 +
                       oPatch.WorldPos_B210 * 3.0 * wPow2 * u +
                       oPatch.WorldPos_B120 * 3.0 * w * uPow2 +
                       oPatch.WorldPos_B201 * 3.0 * wPow2 * v +
                       oPatch.WorldPos_B021 * 3.0 * uPow2 * v +
                       oPatch.WorldPos_B102 * 3.0 * w * vPow2 +
                       oPatch.WorldPos_B012 * 3.0 * u * vPow2 +
                       oPatch.WorldPos_B111 * 6.0 * w * u * v;

    vs_position = vec4(xyzposition, 1.0);
    vs_normal = normalize(InterpolateTriangle(oPatch.Normal[0], oPatch.Normal[1], oPatch.Normal[2]));
    vs_tex_coord = InterpolateTriangle(oPatch.TexCoord[0], oPatch.TexCoord[1], oPatch.TexCoord[2]);
    vs_rand = InterpolateTriangle(oPatch.rand[0], oPatch.rand[1], oPatch.rand[2]);
    vs_color = outPatch[0].color;

}
