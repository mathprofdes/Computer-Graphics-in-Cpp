#version 330 core

/**
\file VertexShaderViewNormals.glsl

\brief Vertex shader that sets up the drawing of normals on a surface.

\param [in] vposition --- vec4 vertex position from memory.
\param [in] vnormal --- vec3 normal vector from memory.

\param [out] vs_out --- vs_info structure holding the vertex normal and position.
Both the position and normal are transformed by the current model transformations.

\param [uniform] Model --- mat4 model transformation matrix.
\param [uniform] NormalMatrix --- mat3 normal transformation matrix.

*/

layout(location = 0) in vec4 vposition;
layout(location = 2) in vec3 vnormal;

uniform mat4 Model;
uniform mat3 NormalMatrix;

out vs_info{
    vec3 normal;
    vec4 position;
} vs_out;


void main()
{
    vs_out.normal = normalize(NormalMatrix * vnormal);
    vs_out.position = Model * vposition;
}
