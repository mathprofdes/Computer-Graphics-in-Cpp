#version 400 core

/**
\file StrangeFrag.glsl

\brief Several different fragment shaders to experiment with the fragment
coloring in GLSL.

*/

in vec4 pos;
out vec4 col;

uniform dvec2 center;
uniform double scale;
uniform int exponent;
uniform int maxiter;

dvec2 cmult(dvec2 a, dvec2 b)
{
    return dvec2(a.x * b.x - a.y * b.y, a.x * b.y + a.y * b.x);
}

dvec2 cadd(dvec2 a, dvec2 b)
{
    return dvec2(a.x + b.x, a.y + b.y);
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
    dvec2 c = scale * dvec2(p) - center;
    dvec2 q = dvec2(0, 0);
    int i = 0;

    while(i < maxiter && length(q) < 4)
    {
        dvec2 t = dvec2(1, 0);
        for(int j = 0; j < power; j++)
            t = cmult(t, q);

        q = cadd(t, c);
        i++;
    }

    if(i >= maxiter)
        return vec4(0, 0, 0, 1);
    else if(i >= maxiter/4.0)
        return vec4(1, 1, 1, 1);
    else
        return vec4(float(i) / 25, 0, 0, 1);

    return vec4(0, 0, 0, 1);
}

void main()
{
    col = mandColor(pos, exponent);
}
