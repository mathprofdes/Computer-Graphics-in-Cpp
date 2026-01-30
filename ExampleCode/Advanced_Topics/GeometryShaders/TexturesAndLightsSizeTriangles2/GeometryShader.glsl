#version 330 core

/**
    \file GeometryShaderViewNormals.glsl

    \brief Geometry shader that alters the size of the triangle by scaling it.

    \param [in] vs_color --- Array of vec4 input color.
    \param [in] vs_position --- Array of vec4 input positions.
    \param [in] vs_normal --- Array of vec3 input normals.
    \param [in] vs_tex_coord --- Array of vec2 input texture coordinates.

    \param [out] color --- vec4 output color to the fragment shader.
    \param [out] position --- vec4 output transformed position.
    \param [out] normal --- vec3 output transformed normal to the fragment shader.
    \param [out] tex_coord --- vec2 pass through of the texture coordinates.

    \param [uniform] PVM --- mat4 transformation matrix in the form projection*view*model.
    \param [uniform] Model --- mat4 model transformation matrix.
    \param [uniform] NormalMatrix --- mat3 normal transformation matrix.
    \param [uniform] vecscale --- scale for the size of the triangles.
*/

layout(triangles) in;
layout(triangle_strip, max_vertices = 3) out;

uniform mat4 PVM;
uniform mat4 Model;
uniform mat3 NormalMatrix;
uniform float vecscale;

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
    vec2 tex_centriod = (vs_tex_coord[0] + vs_tex_coord[1] + vs_tex_coord[2]) / 3;

    float scale = vecscale;
    vec4 pos;
    vec2 tex_pos;

    if(scale < 0)
        scale = 0;
    if(scale > 1)
        scale = 1;

    for(int i = 0; i < 3; i++)
    {
        tex_pos = tex_centriod + scale * (vs_tex_coord[i] - tex_centriod);

        tex_coord = tex_pos;
        color = vs_color[i];
        normal = normalize(NormalMatrix * vs_normal[i]);

        pos = centriod + scale * (vs_position[i] - centriod);

        position = Model * pos;
        gl_Position = PVM * pos;
        EmitVertex();
    }
    EndPrimitive();
}
