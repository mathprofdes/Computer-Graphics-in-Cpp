#ifndef Explosion_H_INCLUDED
#define Explosion_H_INCLUDED

#ifdef __APPLE__
#include <OpenGL/gl3.h>
#include <OpenGL/glu.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <math.h>

#include "Shape.h"
#include "SupportFunctions.h"

/**
\file Explosion.h
\brief Header file for Explosion.cpp

\author    Don Spickler
\version   1.1
\date      6/12/2018

*/

/**
\class Explosion

\brief The Explosion class is simply three orthogonal planes that intersect in
their centers.

The reason for the name explosion is that when these are used with a fire-like
texture and blending it can give the appearance of an explosion without the need
to create a more advanced and computationally intensive particle system.  This
is an older technique but it still produces a very effective look.

This object has only vertices and texture coordinates.  There are no colors or
normal vector data, so it should not be used in shaders that use colors or
lighting.

*/

class Explosion : public Shape {
private:
  GLint vPosition; ///< Shader position of the vertex data.
  GLint vTex;      ///< Shader position of the texture coordinate.

  GLuint vboptr; ///< ID for the VBO.
  GLuint bufptr; ///< ID for the data buffer.
  GLuint eboptr; ///< ID for the index buffer.

public:
  Explosion();
  ~Explosion();

  void LoadDataToGraphicsCard();
  void LoadDataToGraphicsCard(GLint v, GLint t);

  void draw();
};

#endif // Explosion_H_INCLUDED
