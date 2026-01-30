#version 400 core

/**
    \file TessEval.glsl

    \brief Simple tessellation evaluation shader.

    This is a GLSL tessellation evaluation shader for Bezier interpolation
    of triangles. The tessellation control and evaluation shaders, with some
    minor alterations, were taken from Tutorial 31: PN Triangles Tessellation
    from http://ogldev.org/.  In this version we also do the lighting and texture
    calculations.

    \param [in] outPatch[] --- Array of OutputPatch structs holding the vertex
    color, normal, texture, and control point values.

    \param [out] fColor --- vec4 output color to the frame buffer.

    \param [uniform] PVM --- mat4 transformation matrix in the form projection*view*model.
    \param [uniform] Model --- mat4 model transformation matrix.
    \param [uniform] NormalMatrix --- mat3 normal transformation matrix.
    \param [uniform] Lt --- Light struct containing a single light attribute set.
    \param [uniform] Mat --- Material struct containing a single material attribute set.
    \param [uniform] eye --- vec3 position of the viewer/camera.
    \param [uniform] GlobalAmbient --- vec4 global ambient color vector.
    \param [uniform] useTexture --- boolean that determines if the texture is used.
    \param [uniform] textrans --- mat4 texture transformation.
    \param [uniform] tex1 --- sampler2D, the texture.

*/

layout(triangles, equal_spacing, ccw) in;

struct Light
{
    bool on;             ///< Light on or off.
    vec4 position;       ///< Position of the light.
    vec3 spotDirection;  ///< Direction of the spot light.
    vec4 ambient;        ///< Ambient color of the light.
    vec4 diffuse;        ///< Diffuse color of the light.
    vec4 specular;       ///< Specular color of the light.
    float spotCutoff;    ///< Spot cutoff angle.
    float spotExponent;  ///< Spot falloff exponent.
    vec3 attenuation;    ///< Attenuation vector, x = constant, y = linear, z = quadratic.
};

struct Material
{
    vec4 ambient;     ///< Ambient color of the material.
    vec4 diffuse;     ///< Diffuse color of the material.
    vec4 specular;    ///< Specular color of the material.
    vec4 emission;    ///< Emission color of the material.
    float shininess;  ///< Shininess exponent of the material.
};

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

uniform Light Lt[10];
uniform Material Mat;
uniform vec3 eye;
uniform vec4 GlobalAmbient;
uniform int numLights;
uniform bool useTexture;
uniform mat4 textrans;
uniform sampler2D tex1;

out vec4 fColor;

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
    vec4 position;
    vec4 color;
    vec3 normal;
    vec2 tex_coord;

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

    float deg = 0.017453292519943296;

    vec4 cc = vec4(0.0);
    bool usingLights = false;
    vec4 globalAmbientPortion = Mat.ambient * GlobalAmbient;

    for(int i = 0; i < numLights; i++)
    {
        if(Lt[i].on)
        {
            usingLights = true;
            vec3 n = normalize(normal);
            vec3 l = normalize(vec3(Lt[i].position) - vec3(position));
            vec3 r = normalize(2.0 * dot(l, n) * n - l);
            vec3 v = normalize(eye - vec3(position));
            float lightDistance = length(vec3(Lt[i].position) - vec3(position));

            float dfang = max(0.0, dot(l, n));
            float specang = max(0.0, dot(r, v));
            if(dfang == 0)
                specang = 0;

            float attenuation = 1.0 / (Lt[i].attenuation[0] +
                                       Lt[i].attenuation[1] * lightDistance +
                                       Lt[i].attenuation[2] * lightDistance * lightDistance);

            float spotCos = dot(l, -normalize(Lt[i].spotDirection));
            float SpotCosCutoff = cos(Lt[i].spotCutoff * deg); // assumes that spotCutoff is in degrees

            float spotFactor = 1.0;
            if(spotCos < SpotCosCutoff && Lt[i].spotCutoff < 179.9)   // Only fade if a spotlight
            {
                float range = 1 + SpotCosCutoff;
                spotFactor = pow(1 - (SpotCosCutoff - spotCos) / range, Lt[i].spotExponent);
            }

            vec4 ambientPortion = Mat.ambient * Lt[i].ambient;
            vec4 diffusePortion = Mat.diffuse * Lt[i].diffuse * dfang * attenuation * spotFactor;
            vec4 specularPortion = Mat.specular * Lt[i].specular * pow(specang, Mat.shininess) * attenuation * spotFactor;

            vec4 c = ambientPortion + diffusePortion + specularPortion;
            cc += min(c, vec4(1.0));
        }
    }

    cc = min(cc + globalAmbientPortion + Mat.emission, vec4(1.0));

    if(usingLights)
        fColor = cc;
    else
        fColor = color;

    if(useTexture)
    {
        vec4 texhom = vec4(tex_coord, 0, 1);
        vec4 transtex = textrans * texhom;
        vec2 transtex2 = vec2(transtex);

        fColor = 0.25 * fColor + 0.75 * texture(tex1, transtex2);
    }

    fColor = min(fColor, vec4(1.0));
}
