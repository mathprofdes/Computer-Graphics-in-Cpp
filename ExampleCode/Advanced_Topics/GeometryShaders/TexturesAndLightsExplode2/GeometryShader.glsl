#version 330 core

/**
    \file GeometryShader.glsl

    \brief Geometry shader that creates an explosion with rotation. Some "randomness"
    has been added.  The random number generator was taken from several different sources
    and is untested.

    \param [in] vs_color --- Array of vec4 input color.
    \param [in] vs_position --- Array of vec4 input positions.
    \param [in] vs_normal --- Array of vec3 input normals.
    \param [in] vs_tex_coord --- Array of vec2 input texture coordinates.

    \param [out] color --- vec4 output color to the fragment shader.
    \param [out] position --- vec4 output transformed position.
    \param [out] normal --- vec3 output transformed normal to the fragment shader.
    \param [out] tex_coord --- vec2 pass through of the texture coordinates.

    \param [uniform] PV --- mat4 transformation matrix in the form projection*view.
    \param [uniform] Model --- mat4 model transformation matrix.
    \param [uniform] NormalMatrix --- mat3 normal transformation matrix.
    \param [uniform] vecscale --- scale for the size of the triangles.
    \param [uniform] explode --- Boolean for determining to apply the explosion transformation.
*/

layout(triangles) in;
layout(triangle_strip, max_vertices = 3) out;

uniform mat4 PV;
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

//  General rotation matrix about an axis.
mat4 rotationMatrix(vec3 axis, float angle)
{
    axis = normalize(axis);
    float s = sin(angle);
    float c = cos(angle);
    float oc = 1.0 - c;

    return mat4(oc * axis.x * axis.x + c,           oc * axis.x * axis.y - axis.z * s,  oc * axis.z * axis.x + axis.y * s,  0.0,
                oc * axis.x * axis.y + axis.z * s,  oc * axis.y * axis.y + c,           oc * axis.y * axis.z - axis.x * s,  0.0,
                oc * axis.z * axis.x - axis.y * s,  oc * axis.y * axis.z + axis.x * s,  oc * axis.z * axis.z + c,           0.0,
                0.0,                                0.0,                                0.0,                                1.0);
}

//  General translation matrix by a vector vec.  Transpose since GLSL is column major.
mat4 translateMatrix(vec3 vec)
{
    mat4 T = mat4(1.0, 0.0, 0.0, vec.x,
                  0.0, 1.0, 0.0, vec.y,
                  0.0, 0.0, 1.0, vec.z,
                  0.0, 0.0, 0.0, 1.0);

    return transpose(T);
}

// Pseudo-random number generator. Taken from the web and untested on randomness properties.
float rand(vec2 co)
{
    return fract(sin(dot(co.xy, vec2(12.9898, 78.233))) * 43758.5453);
}

void main()
{
    vec4 centriod = Model * (vs_position[0] + vs_position[1] + vs_position[2]) / 3;
    vec3 centriodNormal = NormalMatrix * (vs_normal[0] + vs_normal[1] + vs_normal[2]) / 3;

    float scale = vecscale;

    if(scale < 0)
        scale = 0;
    if(scale > 100)
        scale = 100;

    vec4 newcenpos = centriod + scale * vec4(centriodNormal, 0);
    vec4 pos = vs_position[0] + scale * vec4(centriodNormal, 0);
    vec4 pos2 = vs_position[1] + scale * vec4(centriodNormal, 0);
    vec4 pos3 = vs_position[2] + scale * vec4(centriodNormal, 0);
    mat4 rot = rotationMatrix((pos - newcenpos).xyz, scale * 23.4567 + scale / (scale + 1) * rand(pos2.xy + pos3.yz) * 0.1);

    rot = rot * rotationMatrix(newcenpos.xyz, scale * 2.95867);
    rot = rot * rotationMatrix(pos2.xyz, scale * 3.32554);
    rot = rot * rotationMatrix(pos3.xyz, -scale * 1.2345);
    rot = rot * rotationMatrix(pos.xyz, scale * 1.111111);

    mat4 trans = translateMatrix(centriodNormal * scale * 5);
    mat4 backtrans = translateMatrix(-centriod.xyz);
    mat4 centtrans = translateMatrix(centriod.xyz);

    mat3 nMat = NormalMatrix;

    mat3 nmat3 = mat3(trans * centtrans * rot * backtrans * Model);
    if(explode)
        nMat = inverse(transpose(nmat3));

    for(int i = 0; i < 3; i++)
    {
        tex_coord = vs_tex_coord[i];
        color = vs_color[i];
        normal = normalize(nMat * vs_normal[i]);

        vec4 pos = Model * vs_position[i];

        if(explode)
            pos = trans * centtrans * rot * backtrans * pos;

        position = pos;
        gl_Position = PV * position;
        EmitVertex();
    }
    EndPrimitive();
}
