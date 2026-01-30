#version 330 core

/**
    \file GeometryShader.glsl

    \brief Geometry shader that creates an explosion with rotation.

    \param [in] vs_color --- Array of vec4 input color.
    \param [in] vs_position --- Array of vec4 input positions.
    \param [in] vs_normal --- Array of vec3 input normals.
    \param [in] vs_tex_coord --- Array of vec2 input texture coordinates.

    \param [out] color --- vec4 output color to the fragment shader.
    \param [out] position --- vec4 output transformed position.
    \param [out] normal --- vec3 output transformed normal to the fragment shader.
    \param [out] tex_coord --- vec2 pass through of the texture coordinates.

    \param [uniform] PVM --- mat4 transformation matrix in the form projection*view.
    \param [uniform] Model --- mat4 model transformation matrix.
    \param [uniform] NormalMatrix --- mat3 normal transformation matrix.
    \param [uniform] vecscale --- scale for the size of the triangles.
    \param [uniform] explode --- Boolean for determining to apply the explosion transformation.
*/

layout(triangles) in;
layout(triangle_strip, max_vertices = 3) out;

uniform mat4 PVM;
uniform mat4 Model;
uniform mat3 NormalMatrix;
uniform float vecscale;
uniform bool explode;

in vec4 vs_color[];
in vec4 vs_position[];
in vec3 vs_normal[];
in vec2 vs_tex_coord[];

out vec4 color;
out vec4 position;
out vec3 normal;
out vec2 tex_coord;

void main()
{
    vec4 centriod = (vs_position[0] + vs_position[1] + vs_position[2]) / 3;
    vec3 centriodNormal = (vs_normal[0] + vs_normal[1] + vs_normal[2]) / 3;

    float scale = vecscale;
    vec4 pos;

    if(scale < 0)
        scale = 0;
    if(scale > 100)
        scale = 100;

    for(int i = 0; i < 3; i++)
    {
        tex_coord = vs_tex_coord[i];
        color = vs_color[i];
        normal = normalize(NormalMatrix * vs_normal[i]);

        if(explode)
            pos = vs_position[i] + scale * vec4(centriodNormal, 0);
        else
            pos = vs_position[i];

        position = Model * pos;
        gl_Position = PVM * pos;
        EmitVertex();
    }
    EndPrimitive();
}
