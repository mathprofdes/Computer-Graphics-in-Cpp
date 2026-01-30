#ifndef SIMPLESURFACE_H_INCLUDED
#define SIMPLESURFACE_H_INCLUDED

#ifdef __APPLE__
#include <OpenGL/gl3.h>
#include <OpenGL/glu.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

#include "SupportFunctions.h"

/**
\file SimpleSurface.h

\brief Header file for SimpleSurface.cpp

\author    Don Spickler
\version   1.2
\date      1/14/2018

*/

/**
\class SimpleSurface

\brief The SimpleSurface class draws a grid of (x, y, z) points.

*/

class SimpleSurface {
private:
  glm::vec4 Color;        ///< Solid color of the box, if the mode is selected.
  glm::vec4 BoarderColor; ///< Color of the border.

  GLfloat data[21][21][3]; ///< Surface data.

  GLuint vboptr; ///< ID for faces VBO.
  GLuint eboptr; ///< ID for faces index array.
  GLuint bufptr; ///< ID for faces array buffer.

  GLuint vboptrborder; ///< ID for faces VBO.
  GLuint eboptrborder; ///< ID for faces index array.
  GLuint bufptrborder; ///< ID for faces array buffer.

  GLboolean drawFaces;     ///< Boolean to draw the faces.
  GLboolean drawBorder;    ///< Boolean to draw the border.
  GLboolean colorByHeight; ///< Boolean to set face colors by the y height.

  void LoadDataToGraphicsCard();

public:
  SimpleSurface();
  ~SimpleSurface();

  void setDrawBorder(GLboolean d);
  void setDrawFaces(GLboolean d);
  void setColorByHeight(GLboolean d);

  GLboolean getDrawBorder();
  GLboolean getDrawFaces();
  GLboolean getColorByHeight();

  void setColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1);
  void setBorderColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1);

  void draw();
};

#endif // SIMPLESURFACE_H_INCLUDED
