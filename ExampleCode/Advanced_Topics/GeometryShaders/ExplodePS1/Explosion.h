#ifndef EXPLOSION_H
#define EXPLOSION_H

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

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

/**
\file Explosion.h
\brief Header file for Explosion.cpp

\author    Don Spickler
\version   1.2
\date      12/31/2020

*/

/**
\class Explosion

\brief Explosion particle system.

*/

class Explosion : Shape {
private:
  glm::vec4 position; ///< Position of the explosion, i.e. the center.
  int numPoints; ///< Number of points used in the rendering of the explosion.

  GLuint vboptr; ///< ID for the VBO.
  GLuint bufptr; ///< ID for the data buffer.
  GLuint eboptr; ///< ID for the index buffer.

public:
  Explosion(float x = 0, float y = 0, float z = 0, int pts = 1000);
  ~Explosion();

  void LoadDataToGraphicsCard();
  void draw();
};

#endif // EXPLOSION_H
