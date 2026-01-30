#version 330 core

/**
\file StrangeFrag.glsl

\brief Several different fragment shaders to experiment with the fragment
coloring in GLSL.

*/

in vec4 pos;
out vec4 col;

//uniform int shaderSelect;
//uniform float time;

vec2 cmult(vec2 a, vec2 b)
{
    return vec2(a.x * b.x - a.y * b.y, a.x * b.y + a.y * b.x);
}

vec2 cadd(vec2 a, vec2 b)
{
    return vec2(a.x + b.x, a.y + b.y);
}


/*
vec4 setColor4(vec4 p)
{
    vec2 c = 2 * vec2(p);
    vec2 q = vec2(0, 0);
    int i = 0;

    while(i < 100 && length(q) < 4)
    {
        q = cmult(q, q);
        q = cadd(q, c);
        i++;
    }

    if(i >= 100)
        return vec4(0, 0, 0, 1);
    else if(i >= 25)
        return vec4(1, 1, 1, 1);
    else
        return vec4(float(i) / 25, 0, 0, 1);

    return vec4(0, 0, 0, 1);
}
*/


vec4 mandColor(vec4 p, int power)
{
    vec2 c = 2 * vec2(p);
    vec2 q = vec2(0, 0);
    int i = 0;

    while(i < 100 && length(q) < 4)
    {
        vec2 t = vec2(1, 0);
        for(int j = 0; j < power; j++)
            t = cmult(t, q);

        q = cadd(t, c);
        i++;
    }

    if(i >= 100)
        return vec4(0, 0, 0, 1);
    else if(i >= 25)
        return vec4(1, 1, 1, 1);
    else
        return vec4(float(i) / 25, 0, 0, 1);

    return vec4(0, 0, 0, 1);
}

void main()
{
    col = mandColor(pos, 2);
}
