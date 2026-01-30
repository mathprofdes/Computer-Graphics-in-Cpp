#ifndef POLYGON_H_INCLUDED
#define POLYGON_H_INCLUDED

#ifdef __APPLE__
#include <OpenGL/gl3.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <math.h>
#include <stdlib.h>

#include "LoadShaders.h"
#include "Shape.h"
#include "SupportFunctions.h"

/**
\file Polygon.h

\brief Header file for Polygon.cpp

\author    Don Spickler
\version   1.2
\date      1/10/2018

*/

/**
\class Polygon

\brief The Polygon class holds position and color data for a single colored
polygon.  It also has facilities for loading the data to the graphics card and
invoking draw commands on the data.  This class also incorporates its own shader
program, the vertex shader is a simple pass through shader and the fragment
shader is a constant color shader.

*/

class Polygon : public Shape {
private:
  GLfloat radius;   ///< Radius of the polygon.
  GLint sides;      ///< The number of sides of the polygon.
  GLfloat centerX;  ///< X coordinate of the center of the polygon.
  GLfloat centerY;  ///< Y coordinate of the center of the polygon.
  GLfloat color[4]; ///< (r, g, b, a) values for the color, in that order.

  GLuint PolygonVAO;  ///< Vertex Array Object ID.
  GLuint ArrayBuffer; ///< Vertex and Color Information Array Buffer ID.
  GLuint PolygonEBO;  ///< Indices Array Object ID.

  GLint vPosition; ///< Array Buffer position index.
  GLuint program;  ///< Shader program ID
  GLint ColorLoc;  ///< Uniform location of the constant color in the shader.
  GLuint projLoc;  ///< Location of the projection matrix in the shader program.

  void LoadDataToGraphicsCard();

public:
  Polygon(GLfloat cx = 0, GLfloat cy = 0, GLfloat r = 1, GLint s = 8);
  ~Polygon();

  void setRadius(GLfloat r);
  void setSides(GLint s);
  void setCenter(GLfloat cx, GLfloat cy);
  void setColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1.0);
  GLfloat getRadius();
  GLint getSides();
  void getCenter(GLfloat *c);
  void setProjectionMatrix(glm::mat4 ProjectionMatrix);

  void draw();
};

#endif // POLYGON_H_INCLUDED
