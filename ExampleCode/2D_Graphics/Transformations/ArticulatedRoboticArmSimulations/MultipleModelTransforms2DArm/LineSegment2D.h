#ifndef LINESEGMENT2D_H
#define LINESEGMENT2D_H

#ifdef __APPLE__
#include <OpenGL/gl3.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

#include <iostream>
#include <stdlib.h>

#include "Shape.h"
#include "SupportFunctions.h"

/**
\file LineSegment2D.h

\brief Header file for LineSegment2D.cpp

\author    Don Spickler
\version   1.1
\date      1/7/2018

*/

/**
\class LineSegment2D

\brief The LineSegment2D class is for displaying a single 2D line segment.

*/

class LineSegment2D : public Shape {
private:
  GLfloat length;   ///< Length of the segment.
  GLfloat Color[3]; ///< Array holding the (r,g,b) color values for the segment.

  GLuint VAO;         ///< Vertex Array Object ID.
  GLuint ArrayBuffer; ///< Vertex and Color Information Array Buffer ID.

  GLint vPosition; ///< Array Buffer position index.
  GLint vColor;    ///< Array Buffer color index.

  void LoadDataToGraphicsCard();

public:
  LineSegment2D(GLfloat len = 1, GLfloat r = 1, GLfloat g = 1, GLfloat b = 1);
  ~LineSegment2D();

  void setLength(GLfloat len = 1);
  GLfloat getLength();
  void setColor(GLfloat r, GLfloat g, GLfloat b);
  GLfloat *getColor();

  void draw();
};

#endif // LINESEGMENT2D_H
