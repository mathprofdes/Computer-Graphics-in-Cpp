#ifndef LINE2D_H_INCLUDED
#define LINE2D_H_INCLUDED

#ifdef __APPLE__
#include <OpenGL/gl3.h>
#include <OpenGL/glu.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

#include "SupportFunctions.h"

/**
\file Line2D.h
\brief Header file for Line2D.cpp

\author    Don Spickler
\version   1.1
\date      6/2/2018

*/

/**
\class Line2D

\brief A simple straight line with constant color.

*/

class Line2D {
private:
  GLfloat startX;  ///< X coordinate of the starting point.
  GLfloat startY;  ///< Y coordinate of the starting point.
  GLfloat endX;    ///< X coordinate of the ending point.
  GLfloat endY;    ///< Y coordinate of the ending point.
  GLfloat colorR;  ///< Red component of the line color.
  GLfloat colorG;  ///< Green component of the line color.
  GLfloat colorB;  ///< Blue component of the line color.
  GLint lineWidth; ///< Width of the line.

  GLuint vboptr; ///< ID for the VBO.
  GLuint bufptr; ///< ID for the array buffer.
  GLuint eboptr; ///< ID for the index array buffer.

  void LoadDataToGraphicsCard();

public:
  Line2D(GLfloat sx = 0, GLfloat sy = 0, GLfloat ex = 1, GLfloat ey = 0,
         GLfloat cr = 1, GLfloat cg = 1, GLfloat cb = 1);
  ~Line2D();

  void setLine(GLfloat sx = 0, GLfloat sy = 0, GLfloat ex = 1, GLfloat ey = 0,
               GLfloat cr = 1, GLfloat cg = 1, GLfloat cb = 1);
  void setLineWidth(GLint w);

  void draw();
};

#endif // LINE2D_H_INCLUDED
