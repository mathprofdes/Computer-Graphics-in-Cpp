#version 400 core

/**
    \file TessControl.glsl

    \brief Simple tessellation control shader.

    This is a GLSL tessellation control shader for Bezier interpolation of
    triangles. It does per-vertex color interpolation on the added vertices.
    It sets the inner and outer tessellation levels to the uniform variables
    InnerTessVal and OuterTessVal respectively.

    The tessellation control and evaluation shaders, with some minor alterations,
    were taken from Tutorial 31: PN Triangles Tessellation from http://ogldev.org/.

    \param [in] vs_color[] --- Array of vec4 color from the vertex data.
    \param [in] vs_position[] --- Array of vec4 positions from the vertex data.
    \param [in] vs_normal[] --- Array of vec3 normals from the vertex data.
    \param [in] vs_tex_coord[] --- Array of vec2 texture coordinates from the vertex data.
    \param [in] vs_rand --- Array of vec4 pseudo-random numbers.

    \param [out] outPatch[] --- Array of OutputPatch structs holding the vertex
    color, normal, texture, and control point values.

    \param [uniform] InnerTessVal --- Number of inner divisions.
    \param [uniform] OuterTessVal --- Number of outer divisions.

*/

layout(vertices = 1) out;

in vec4 vs_color[];
in vec4 vs_position[];
in vec3 vs_normal[];
in vec2 vs_tex_coord[];
in vec4 vs_rand[];

uniform int InnerTessVal;
uniform int OuterTessVal;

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

OutputPatch oPatch;
out OutputPatch outPatch[];

vec3 ProjectToPlane(vec3 Point, vec3 PlanePoint, vec3 PlaneNormal)
{
    vec3 v = Point - PlanePoint;
    float Len = dot(v, PlaneNormal);
    vec3 d = Len * PlaneNormal;
    return (Point - d);
}

void CalcPositions()
{
    // The original vertices stay the same
    oPatch.WorldPos_B030 = vs_position[0].xyz;
    oPatch.WorldPos_B003 = vs_position[1].xyz;
    oPatch.WorldPos_B300 = vs_position[2].xyz;

    // Edges are names according to the opposing vertex
    vec3 EdgeB300 = oPatch.WorldPos_B003 - oPatch.WorldPos_B030;
    vec3 EdgeB030 = oPatch.WorldPos_B300 - oPatch.WorldPos_B003;
    vec3 EdgeB003 = oPatch.WorldPos_B030 - oPatch.WorldPos_B300;

    // Generate two midpoints on each edge
    oPatch.WorldPos_B021 = oPatch.WorldPos_B030 + EdgeB300 / 3.0;
    oPatch.WorldPos_B012 = oPatch.WorldPos_B030 + EdgeB300 * 2.0 / 3.0;
    oPatch.WorldPos_B102 = oPatch.WorldPos_B003 + EdgeB030 / 3.0;
    oPatch.WorldPos_B201 = oPatch.WorldPos_B003 + EdgeB030 * 2.0 / 3.0;
    oPatch.WorldPos_B210 = oPatch.WorldPos_B300 + EdgeB003 / 3.0;
    oPatch.WorldPos_B120 = oPatch.WorldPos_B300 + EdgeB003 * 2.0 / 3.0;

    // Project each midpoint on the plane defined by the nearest vertex and its normal
    oPatch.WorldPos_B021 = ProjectToPlane(oPatch.WorldPos_B021, oPatch.WorldPos_B030,
                                          oPatch.Normal[0]);
    oPatch.WorldPos_B012 = ProjectToPlane(oPatch.WorldPos_B012, oPatch.WorldPos_B003,
                                          oPatch.Normal[1]);
    oPatch.WorldPos_B102 = ProjectToPlane(oPatch.WorldPos_B102, oPatch.WorldPos_B003,
                                          oPatch.Normal[1]);
    oPatch.WorldPos_B201 = ProjectToPlane(oPatch.WorldPos_B201, oPatch.WorldPos_B300,
                                          oPatch.Normal[2]);
    oPatch.WorldPos_B210 = ProjectToPlane(oPatch.WorldPos_B210, oPatch.WorldPos_B300,
                                          oPatch.Normal[2]);
    oPatch.WorldPos_B120 = ProjectToPlane(oPatch.WorldPos_B120, oPatch.WorldPos_B030,
                                          oPatch.Normal[0]);

    // Handle the center
    vec3 Center = (oPatch.WorldPos_B003 + oPatch.WorldPos_B030 + oPatch.WorldPos_B300) / 3.0;
    oPatch.WorldPos_B111 = (oPatch.WorldPos_B021 + oPatch.WorldPos_B012 + oPatch.WorldPos_B102 +
                            oPatch.WorldPos_B201 + oPatch.WorldPos_B210 + oPatch.WorldPos_B120) / 6.0;
    oPatch.WorldPos_B111 += (oPatch.WorldPos_B111 - Center) / 2.0;
}

void main()
{
    // Set the control points of the output patch
    for(int i = 0 ; i < 3 ; i++)
        oPatch.Normal[i] = vs_normal[i];

    for(int i = 0 ; i < 3 ; i++)
        oPatch.TexCoord[i] = vs_tex_coord[i];

    for(int i = 0 ; i < 3 ; i++)
        oPatch.rand[i] = vs_rand[i];

    CalcPositions();

    if(gl_InvocationID == 0)
    {
        gl_TessLevelOuter[0] = OuterTessVal;
        gl_TessLevelOuter[1] = OuterTessVal;
        gl_TessLevelOuter[2] = OuterTessVal;
        gl_TessLevelInner[0] = InnerTessVal;
    }

    outPatch[gl_InvocationID] = oPatch;
    outPatch[gl_InvocationID].color = vs_color[gl_InvocationID];
}
