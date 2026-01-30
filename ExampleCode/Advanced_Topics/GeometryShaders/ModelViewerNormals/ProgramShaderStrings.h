#ifndef PROGRAMSHADERSTRINGS_H_INCLUDED
#define PROGRAMSHADERSTRINGS_H_INCLUDED

#include <string>

/**
    \file ProgramShaderStrings.h

    \brief Header file that defines a namespace of shaders to be used by the
   program.

    The file is simply to put all of the shader code, as strings, in one
   location so that it can be used by various objects in the program.

    \author    Don Spickler
    \version   1.1
    \date      11/18/2020

*/

/**
    \namespace Shaders

    \brief The Shaders namespace is simply a collection of shader code strings
    that can be loaded from memory instead of from their GLSL files.

    - Shaders::VertexShaderCubeMap --- Vertex shader for the environment cube
   map.
    - Shaders::FragmentCubeMap --- Fragment shader for the environment cube map.
    - Shaders::VertexShaderLightingTexture --- General vertex shader for
   lighting and texturing.
    - Shaders::PhongMultipleLightsAndTexture --- General fragment shader for
   lighting and texturing.
    - Shaders::ObjVertexShader --- Vertex shader for the wavefront obj models.
    - Shaders::ObjFragmentShader --- Fragment shader for the wavefront obj
   models.

*/

namespace Shaders {

// FragmentCubeMap.glsl

static std::string FragmentCubeMap = "#version 330 core\n"
                                     "in vec3 tex_coord;\n"
                                     "uniform samplerCube cmtex;\n"
                                     "out vec4 fColor;\n"
                                     "void main()\n"
                                     "{\n"
                                     "    fColor = texture(cmtex, tex_coord);\n"
                                     "}\n";

// VertexShaderCubeMap.glsl

static std::string VertexShaderCubeMap =
    "#version 330 core\n"
    "layout(location = 0) in vec4 vposition;\n"
    "uniform mat4 PVM;\n"
    "out vec3 tex_coord;\n"
    "void main()\n"
    "{\n"
    "    tex_coord = vec3(vposition);\n"
    "    gl_Position = PVM * vposition;\n"
    "}\n";

// PhongMultipleLightsAndTexture.glsl

static std::string PhongMultipleLightsAndTexture =
    "#version 330 core\n"
    "struct Light\n"
    "{\n"
    "    bool on;             \n"
    "    vec4 position;       \n"
    "    vec3 spotDirection;  \n"
    "    vec4 ambient;        \n"
    "    vec4 diffuse;        \n"
    "    vec4 specular;       \n"
    "    float spotCutoff;    \n"
    "    float spotExponent;  \n"
    "    vec3 attenuation;    \n"
    "};\n"
    "struct Material\n"
    "{\n"
    "    vec4 ambient;     \n"
    "    vec4 diffuse;     \n"
    "    vec4 specular;    \n"
    "    vec4 emission;    \n"
    "    float shininess;  \n"
    "};\n"
    "in vec4 position;\n"
    "in vec4 color;\n"
    "in vec3 normal;\n"
    "in vec2 tex_coord;\n"
    "uniform Light Lt[10];\n"
    "uniform Material Mat;\n"
    "uniform vec3 eye;\n"
    "uniform vec4 GlobalAmbient;\n"
    "uniform int numLights;\n"
    "out vec4 fColor;\n"
    "void main()\n"
    "{\n"
    "    float deg = 0.017453292519943296;\n"
    "    vec4 cc = vec4(0.0);\n"
    "    bool usingLights = false;\n"
    "    vec4 globalAmbientPortion = Mat.ambient*GlobalAmbient;\n"
    "    for (int i = 0; i < numLights; i++)\n"
    "    {\n"
    "        if (Lt[i].on)\n"
    "        {\n"
    "            usingLights = true;\n"
    "            vec3 n = normalize(normal);\n"
    "            vec3 l = normalize(vec3(Lt[i].position)-vec3(position));\n"
    "            vec3 r = normalize(2.0*dot(l,n)*n - l);\n"
    "            vec3 v = normalize(eye-vec3(position));\n"
    "            float lightDistance "
    "=length(vec3(Lt[i].position)-vec3(position));\n"
    "            float dfang = max(0.0, dot(l, n));\n"
    "            float specang = max(0.0, dot(r, v));\n"
    "            if (dfang == 0)\n"
    "                specang = 0;\n"
    "            float attenuation = 1.0 / (Lt[i].attenuation[0] +\n"
    "                                       Lt[i].attenuation[1] * "
    "lightDistance +\n"
    "                                       Lt[i].attenuation[2] * "
    "lightDistance * lightDistance);\n"
    "            float spotCos = dot(l, -normalize(Lt[i].spotDirection));\n"
    "            float SpotCosCutoff = cos(Lt[i].spotCutoff*deg);  \n"
    "            float spotFactor = 1.0;\n"
    "            if (spotCos < SpotCosCutoff && Lt[i].spotCutoff < 179.9)  \n"
    "            {\n"
    "                float range = 1 + SpotCosCutoff;\n"
    "                spotFactor = pow(1 - (SpotCosCutoff - spotCos)/range, "
    "Lt[i].spotExponent);\n"
    "            }\n"
    "            vec4 ambientPortion = Mat.ambient*Lt[i].ambient;\n"
    "            vec4 diffusePortion = "
    "Mat.diffuse*Lt[i].diffuse*dfang*attenuation*spotFactor;\n"
    "            vec4 specularPortion = "
    "Mat.specular*Lt[i].specular*pow(specang, "
    "Mat.shininess)*attenuation*spotFactor;\n"
    "            vec4 c = ambientPortion + diffusePortion + specularPortion;\n"
    "            cc += min(c, vec4(1.0));\n"
    "        }\n"
    "    }\n"
    "    cc = min(cc + globalAmbientPortion + Mat.emission, vec4(1.0));\n"
    "    if (usingLights)\n"
    "        fColor = cc;\n"
    "    else\n"
    "        fColor = color;\n"
    "    fColor = min(fColor, vec4(1.0));\n"
    "}\n";

// VertexShaderLightingTexture.glsl

static std::string VertexShaderLightingTexture =
    "#version 330 core\n"
    "layout(location = 0) in vec4 vposition;\n"
    "layout(location = 1) in vec4 vcolor;\n"
    "layout(location = 2) in vec3 vnormal;\n"
    "layout(location = 3) in vec2 in_tex_coord;\n"
    "uniform mat4 PVM;\n"
    "uniform mat4 Model;\n"
    "uniform mat3 NormalMatrix;\n"
    "out vec4 color;\n"
    "out vec4 position;\n"
    "out vec3 normal;\n"
    "out vec2 tex_coord;\n"
    "void main()\n"
    "{\n"
    "    tex_coord = in_tex_coord;\n"
    "    color = vcolor;\n"
    "    normal = normalize(NormalMatrix * vnormal);\n"
    "    position = Model * vposition;\n"
    "    gl_Position = PVM * vposition;\n"
    "}\n";

// ObjVertexShader.glsl

static std::string ObjVertexShader =
    "#version 330 core\n"
    "layout(location = 0) in vec4 vposition;\n"
    "layout(location = 1) in vec4 vcolor;\n"
    "layout(location = 2) in vec3 vnormal;\n"
    "layout(location = 3) in vec2 in_tex_coord;\n"
    "uniform mat4 PVM;\n"
    "uniform mat4 Model;\n"
    "uniform mat3 NormalMatrix;\n"
    "out vec4 color;\n"
    "out vec4 position;\n"
    "out vec3 normal;\n"
    "out vec2 tex_coord;\n"
    "void main()\n"
    "{\n"
    "    tex_coord = in_tex_coord;\n"
    "    color = vcolor;\n"
    "    normal = normalize(NormalMatrix * vnormal);\n"
    "    position = Model * vposition;\n"
    "    gl_Position = PVM * vposition;\n"
    "}\n";

// ObjFragmentShader.glsl

static std::string ObjFragmentShader =
    "#version 330 core\n"
    "struct Light\n"
    "{\n"
    "    bool on;             \n"
    "    vec4 position;       \n"
    "    vec3 spotDirection;  \n"
    "    vec4 ambient;        \n"
    "    vec4 diffuse;        \n"
    "    vec4 specular;       \n"
    "    float spotCutoff;    \n"
    "    float spotExponent;  \n"
    "    vec3 attenuation;    \n"
    "};\n"
    "struct Material\n"
    "{\n"
    "    vec4 ambient;     \n"
    "    vec4 diffuse;     \n"
    "    vec4 specular;    \n"
    "    vec4 emission;    \n"
    "    float shininess;  \n"
    "};\n"
    "in vec4 position;\n"
    "in vec4 color;\n"
    "in vec3 normal;\n"
    "in vec2 tex_coord;\n"
    "uniform Light Lt[10];\n"
    "uniform Material Mat;\n"
    "uniform vec3 eye;\n"
    "uniform vec4 GlobalAmbient;\n"
    "uniform int numLights;\n"
    "uniform sampler2D texA;\n"
    "uniform sampler2D texD;\n"
    "uniform sampler2D texS;\n"
    "uniform bool useTexA;\n"
    "uniform bool useTexD;\n"
    "uniform bool useTexS;\n"
    "uniform float texRatio;\n"
    "out vec4 fColor;\n"
    "void main()\n"
    "{\n"
    "    float deg = 0.017453292519943296;\n"
    "    vec4 cc = vec4(0.0);\n"
    "    bool usingLights = false;\n"
    "    vec4 globalAmbientPortion = Mat.ambient*GlobalAmbient;\n"
    "    vec4 AmbientSum = vec4(0.0);\n"
    "    vec4 DiffuseSum = vec4(0.0);\n"
    "    vec4 SpecularSum = vec4(0.0);\n"
    "    for (int i = 0; i < numLights; i++)\n"
    "    {\n"
    "        if (Lt[i].on)\n"
    "        {\n"
    "            usingLights = true;\n"
    "            vec3 n = normalize(normal);\n"
    "            vec3 l = normalize(vec3(Lt[i].position)-vec3(position));\n"
    "            vec3 r = normalize(2.0*dot(l,n)*n - l);\n"
    "            vec3 v = normalize(eye-vec3(position));\n"
    "            float lightDistance "
    "=length(vec3(Lt[i].position)-vec3(position));\n"
    "            float dfang = max(0.0, dot(l, n));\n"
    "            float specang = max(0.0, dot(r, v));\n"
    "            if (dfang == 0)\n"
    "                specang = 0;\n"
    "            float attenuation = 1.0 / (Lt[i].attenuation[0] +\n"
    "                                       Lt[i].attenuation[1] * "
    "lightDistance +\n"
    "                                       Lt[i].attenuation[2] * "
    "lightDistance * lightDistance);\n"
    "            float spotCos = dot(l, -normalize(Lt[i].spotDirection));\n"
    "            float SpotCosCutoff = cos(Lt[i].spotCutoff*deg);  \n"
    "            float spotFactor = 1.0;\n"
    "            if (spotCos < SpotCosCutoff && Lt[i].spotCutoff < 179.9)  \n"
    "            {\n"
    "                float range = 1 + SpotCosCutoff;\n"
    "                spotFactor = pow(1 - (SpotCosCutoff - spotCos)/range, "
    "Lt[i].spotExponent);\n"
    "            }\n"
    "            vec4 ambientPortion = Mat.ambient*Lt[i].ambient;\n"
    "            vec4 diffusePortion = "
    "Mat.diffuse*Lt[i].diffuse*dfang*attenuation*spotFactor;\n"
    "            vec4 specularPortion = "
    "Mat.specular*Lt[i].specular*pow(specang, "
    "Mat.shininess)*attenuation*spotFactor;\n"
    "            AmbientSum += ambientPortion;\n"
    "            DiffuseSum += diffusePortion;\n"
    "            SpecularSum += specularPortion;\n"
    "        }\n"
    "    }\n"
    "    mat2 textrans = mat2(1, 0, 0, -1);  \n"
    "    if (useTexA)\n"
    "        AmbientSum = (1-texRatio)*AmbientSum+texRatio*texture(texA, "
    "textrans*tex_coord);\n"
    "    if (useTexD)\n"
    "        DiffuseSum = (1-texRatio)*DiffuseSum+texRatio*texture(texD, "
    "textrans*tex_coord);\n"
    "    if (useTexS)\n"
    "        SpecularSum = (1-texRatio)*SpecularSum+texRatio*texture(texS, "
    "textrans*tex_coord);\n"
    "    vec4 c = AmbientSum + DiffuseSum + SpecularSum;\n"
    "    cc = min(c + globalAmbientPortion + Mat.emission, vec4(1.0));\n"
    "    if (usingLights)\n"
    "        fColor = cc;\n"
    "    else\n"
    "        fColor = color;\n"
    "    fColor = min(fColor, vec4(1.0));\n"
    "}\n";

static std::string NormalVertexShader =
    "#version 330 core\n"
    "layout(location = 0) in vec4 vposition;\n"
    "layout(location = 2) in vec3 vnormal;\n"
    "uniform mat4 Model;\n"
    "uniform mat3 NormalMatrix;\n"
    "out vs_info{\n"
    "    vec3 normal;\n"
    "    vec4 position;\n"
    "} vs_out;\n"
    "void main()\n"
    "{\n"
    "    vs_out.normal = normalize(NormalMatrix * vnormal);\n"
    "    vs_out.position = Model * vposition;\n"
    "}\n";

static std::string NormalGeometryShader =
    "#version 330 core\n"
    "layout(triangles) in;\n"
    "layout(line_strip, max_vertices = 6) out;\n"
    "uniform mat4 PV;\n"
    "uniform float scale;\n"
    "in vs_info\n"
    "{\n"
    "    vec3 normal;\n"
    "    vec4 position;\n"
    "} gs_in[];\n"
    "void GenerateLine(int i)\n"
    "{\n"
    "    gl_Position = PV * gs_in[i].position;\n"
    "    EmitVertex();\n"
    "    gl_Position = PV * (gs_in[i].position + vec4(gs_in[i].normal, 0) * "
    "scale);\n"
    "    EmitVertex();\n"
    "    EndPrimitive();\n"
    "}\n"
    "void main()\n"
    "{\n"
    "    GenerateLine(0);\n"
    "    GenerateLine(1);\n"
    "    GenerateLine(2);\n"
    "}\n";

static std::string NormalFragmentShader =
    "#version 330 core\n"
    "out vec4 fColor;\n"
    "void main()\n"
    "{\n"
    "    fColor = vec4(1.0, 1.0, 0.0, 1.0);\n"
    "}\n";

}; // namespace Shaders

#endif // PROGRAMSHADERSTRINGS_H_INCLUDED
