#ifndef BOX_H_INCLUDED
#define BOX_H_INCLUDED

#ifdef __APPLE__
#include <OpenGL/gl3.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

#include <iostream>

#include "Shape.h"
#include "SupportFunctions.h"

/**
\file Box.h

\brief Header file for Box.cpp

\author    Don Spickler
\version   1.2
\date      1/4/2018

*/

/**
\class Box

\brief The Box class holds position and color data for a multicolored rectangle.
It also has facilities for loading the data to the graphics card and invoking
draw commands on the data.

*/

class Box : public Shape {
private:
  GLfloat width;   ///< Width of the box.
  GLfloat height;  ///< Height of the box.
  GLfloat centerX; ///< X coordinate of the center of the box.
  GLfloat centerY; ///< Y coordinate of the center of the box.

  GLuint BoxVAO;      ///< Vertex Array Object ID.
  GLuint ArrayBuffer; ///< Vertex and Color Information Array Buffer ID.
  GLuint BoxEBO;      ///< Indices Array Object ID.

  GLint vPosition; ///< Array Buffer position index.

  void LoadDataToGraphicsCard();

public:
  Box(GLfloat cx = 0, GLfloat cy = 0, GLfloat w = 1, GLfloat h = 1);
  ~Box();

  void setWidth(GLfloat w);
  void setHeight(GLfloat h);
  void setCenter(GLfloat cx, GLfloat cy);
  GLfloat getWidth();
  GLfloat getHeight();
  void getCenter(GLfloat *c);

  void draw();
};

#endif // BOX_H_INCLUDED
