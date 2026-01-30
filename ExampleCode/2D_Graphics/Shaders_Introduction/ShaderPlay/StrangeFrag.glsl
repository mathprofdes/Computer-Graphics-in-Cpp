#version 330 core

/**
\file StrangeFrag.glsl

\brief Strange fragment shader that colors fragments by the gl_FragCoord.

The example also shows the use of functions inside a glsl shader.

*/

in vec4 pos;
out vec4 col;

vec4 setColor(vec4 p)
{
    return vec4(sin(p.x), cos(p.y-sin(p.x)), sin(cos(p.y) + p.x), 1);
}

void main()
{
    col = setColor(3*pos);
}
