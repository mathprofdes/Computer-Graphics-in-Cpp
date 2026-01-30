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

    \param [out] color --- The vertex color value.
    \param [out] position --- The transformed position of the vertex in world coordinates
    for use in the lighting calculations.
    \param [out] normal --- The transformed normal of the vertex for use in the lighting
    calculations.
    \param [out] tex_coord --- The texture coordinate of the vertex.

    \param [uniform] PVM --- mat4 transformation matrix in the form projection*view*model.
    \param [uniform] Model --- mat4 model transformation matrix.
    \param [uniform] NormalMatrix --- mat3 normal transformation matrix.
*/

layout(triangles, equal_spacing, ccw) in;

uniform mat4 PVM;
uniform mat4 Model;
uniform mat3 NormalMatrix;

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
    vec4 color;
};

in OutputPatch outPatch[];
OutputPatch oPatch;

out vec4 position;
out vec4 color;
out vec3 normal;
out vec2 tex_coord;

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

    position = vec4(xyzposition, 1.0);
    gl_Position = PVM * position;

    position = Model * position;
    normal = normalize(NormalMatrix * InterpolateTriangle(oPatch.Normal[0], oPatch.Normal[1], oPatch.Normal[2]));
    tex_coord = InterpolateTriangle(oPatch.TexCoord[0], oPatch.TexCoord[1], oPatch.TexCoord[2]);
    color = outPatch[0].color;

}
