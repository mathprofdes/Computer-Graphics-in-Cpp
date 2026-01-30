#version 330 core

/**
\file JuliaVertexShader.glsl

\brief Shader that calculates an escape iteration for a Julia set point
initialized at the current vertex.  It then calculates the pixel's
corresponding color and passes this to the fragment shader.

This is a simple GLSL pass through fragment shader.

\param [in] position --- vec4 position of the vertex (pixel).

\param [out] color --- vec4 output pixel color to the frame buffer.

- uniform mat4 Projection;  Projection matrix to convert (x, y) positions to normalized coordinates.
- uniform vec4 realbounds;  Bounds for the real and imaginary axes.
- uniform float screenbounds[5];  Fractal attributes.
- uniform vec2 c;  Current value of c that defines the Julia set.
- vec4 pos;  The position of the pixel in the [-2, 2] X [-2, 2] frame.

*/

layout(location = 0) in vec4 position;
out vec4 color;

uniform mat4 Projection;
uniform vec4 realbounds;
uniform float screenbounds[5];
uniform vec2 c;
vec4 pos;

void main()
{
    float width = realbounds[1] - realbounds[0];
    float height = realbounds[3] - realbounds[2];

    float cx = position.x/screenbounds[0]*width + realbounds[0];
    float cy = position.y/screenbounds[1]*height + realbounds[2];
    pos.x = cx;
    pos.y = cy;
    pos.z = 0;
    pos.w = 1;

    int count = 0;
    float icx = cx;
    float icy = cy;

    while ((icx*icx+icy*icy < screenbounds[4]) && (count < screenbounds[2]))
    {
        float tempcx = icx*icx-icy*icy + c.x;
        float tempcy = 2*icx*icy + c.y;
        icx = tempcx;
        icy = tempcy;
        count++;
    }

    if (count >= screenbounds[2])
    {
        color.r = 0;
        color.g = 0;
        color.b = 0;
        color.a = 1;
    }
    else if (count >= screenbounds[3])
    {
        color.r = 1;
        color.g = 1;
        color.b = 1;
        color.a = 1;
    }
    else
    {
        color.r = count/screenbounds[3];
        color.g = 0;
        color.b = 0;
        color.a = 1;
    }

    gl_Position = Projection*pos;
}
