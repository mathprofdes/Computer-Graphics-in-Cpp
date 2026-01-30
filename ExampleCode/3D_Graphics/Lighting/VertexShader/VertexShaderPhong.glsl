#version 330 core

/**
\file VertexShaderPhong.glsl

\brief Vertex shader that incorporates the transformation of vertices
by a projection*view*model matrix. Also updates position and normal
vectors by pre-projected matrices.

\param [in] vposition --- vec4 vertex position from memory.

\param [in] vcolor --- vec4 vertex color from memory.

\param [in] vnormal --- vec3 normal vector from memory.

\param [out] fColor --- vec4 output color to the fragment shader.

\param [uniform] PVM --- mat4 transformation matrix in the form projection*view*model.

\param [uniform] Model --- mat4 model transformation matrix.

\param [uniform] NormalMatrix --- mat3 normal transformation matrix.

\param [uniform] Lt --- Light struct containing a single light attribute set.

\param [uniform] Mat --- Material struct containing a single material attribute set.

\param [uniform] eye --- vec3 position of the viewer/camera.

\param [uniform] GlobalAmbient --- vec4 global ambient color vector.

*/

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

layout(location = 0) in vec4 vposition;
layout(location = 1) in vec4 vcolor;
layout(location = 2) in vec3 vnormal;

uniform mat4 PVM;
uniform mat4 Model;
uniform mat3 NormalMatrix;

uniform Light Lt;
uniform Material Mat;
uniform vec3 eye;
uniform vec4 GlobalAmbient;

out vec4 fColor;

void main()
{
    vec4 color = vcolor;
    vec3 normal = normalize(NormalMatrix * vnormal);
    vec4 position = Model * vposition;

    float deg = 0.017453292519943296;
    vec4 cc = color;  // If no lighting, pass-through.

    if (Lt.on)  // Color has been replaced by Material Properties
    {
        vec3 n = normalize(normal);
        vec3 l = normalize(vec3(Lt.position)-vec3(position));
        vec3 r = normalize(2.0*dot(l,n)*n - l);
        vec3 v = normalize(eye-vec3(position));
        float lightDistance =length(vec3(Lt.position)-vec3(position));

        float dfang = max(0.0, dot(l, n));
        float specang = max(0.0, dot(r, v));
        if (dfang == 0)
            specang = 0;

        float attenuation = 1.0 / (Lt.attenuation[0] +
                                   Lt.attenuation[1] * lightDistance +
                                   Lt.attenuation[2] * lightDistance * lightDistance);

        float spotCos = dot(l, -normalize(Lt.spotDirection));
        float SpotCosCutoff = cos(Lt.spotCutoff*deg);  // assumes that spotCutoff is in degrees

/*
        float spotFactor = 1.0;
        if (spotCos < SpotCosCutoff)
            spotFactor = 0.0;
        else if (Lt.spotCutoff < 179.9) // Only fade if a spotlight
            spotFactor = pow((spotCos+1)/2, Lt.spotExponent);
*/

		float spotFactor = 1.0;
        if (spotCos < SpotCosCutoff && Lt.spotCutoff < 179.9)  // Only fade if a spotlight
        {
            float range = 1 + SpotCosCutoff;
            spotFactor = pow(1 - (SpotCosCutoff - spotCos)/range, Lt.spotExponent);
        }

        vec4 globalAmbientPortion = Mat.ambient*GlobalAmbient;
        vec4 ambientPortion = Mat.ambient*Lt.ambient;
        vec4 diffusePortion = Mat.diffuse*Lt.diffuse*dfang*attenuation*spotFactor;
        vec4 specularPortion = Mat.specular*Lt.specular*pow(specang, Mat.shininess)*attenuation*spotFactor;

        vec4 c = ambientPortion + diffusePortion + specularPortion + globalAmbientPortion + Mat.emission;
        cc = min(c, vec4(1.0));
    }

    fColor = cc;
    gl_Position = PVM * vposition;
}
