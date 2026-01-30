#ifndef POLYGON_H_INCLUDED
#define POLYGON_H_INCLUDED

#ifdef __APPLE__
#include <OpenGL/gl3.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

#include <iostream>
#include <math.h>

#include "Shape.h"
#include "SupportFunctions.h"

/**
\file Polygon.h

\brief Header file for Polygon.cpp

\author    Don Spickler
\version   1.3
\date      1/10/2018

*/

/**
\class Polygon

\brief The Polygon class holds position and color data for a single colored
polygon.  It also has facilities for loading the data to the graphics card and
invoking draw commands on the data.

*/

class Polygon : public Shape {
private:
  GLfloat radius;   ///< Radius of the polygon.
  GLint sides;      ///< The number of sides of the polygon.
  GLfloat centerX;  ///< X coordinate of the center of the polygon.
  GLfloat centerY;  ///< Y coordinate of the center of the polygon.
  GLfloat color[4]; ///< (r, g, b) values for the color, in that order.

  GLuint PolygonVAO;       ///< Vertex Array Object ID.
  GLuint ArrayBuffer;      ///< Vertex and Color Information Array Buffer ID.
  GLuint PolygonEBO;       ///< Indices Array Object ID.
  GLuint PolygonBorderEBO; ///< Indices Array Object ID for border.

  GLint vPosition; ///< Array Buffer position index.
  GLint vColor;    ///< Array Buffer color index.

  GLboolean
      drawBorder; ///< Determines if the polygon is drawn in fill or line mode.

  void LoadDataToGraphicsCard();

public:
  Polygon(GLfloat cx = 0, GLfloat cy = 0, GLfloat r = 1, GLint s = 8);
  ~Polygon();

  void setRadius(GLfloat r);
  void setSides(GLint s);
  void setCenter(GLfloat cx, GLfloat cy);
  void setColor(GLfloat r, GLfloat g, GLfloat b);
  GLfloat getRadius();
  GLint getSides();
  void getCenter(GLfloat *c);
  GLfloat *getColor();

  void setDrawLine();
  void setDrawFill();

  void draw();
};

#endif // POLYGON_H_INCLUDED
