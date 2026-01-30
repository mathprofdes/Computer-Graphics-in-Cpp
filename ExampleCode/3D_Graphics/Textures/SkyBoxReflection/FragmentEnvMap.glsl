#version 330 core

/**
\file FragmentEnvMap.glsl

\brief Fragment shader that is specific for an environment map.

\param [in] normal --- vec3 normal vector at the vertex.

\param [in] position --- vec3 transformed position of the vertex, prior to
the view and projection transformations.

\param [out] fColor --- vec4 output color to the frame buffer.

\param [uniform] cmtex --- samplerCube, the texture.

\param [uniform] eye --- vec3 position of the camera.

*/

in vec3 normal;
in vec3 position;

uniform samplerCube cmtex;
uniform vec3 eye;

out vec4 fColor;

void main()
{
    vec3 tc = reflect(-eye + position, normalize(normal));
    fColor = texture(cmtex, tc);
}
