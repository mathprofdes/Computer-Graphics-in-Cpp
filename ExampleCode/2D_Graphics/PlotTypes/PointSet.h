#ifndef POINTSET_H_INCLUDED
#define POINTSET_H_INCLUDED

#ifdef __APPLE__
#include <OpenGL/gl3.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

#include <iostream>

#include "SupportFunctions.h"

/**
\file PointSet.h

\brief Header file for PointSet.cpp

\author    Don Spickler
\version   1.4
\date      1/5/2018

*/

/**
\class PointSet

\brief The PointSet class holds a set of points and colors. It also has
facilities for loading the data to the graphics card and invoking draw commands
on the data.

*/

class PointSet {
private:
  GLfloat
      *vertexData; ///< Array holding the (x, y, z, w) values for each point.
  GLfloat
      *colorData; ///< Array holding the (r,g,b) color values for each point.
  GLint size;     ///< Number of points in the set.

  GLuint PointsVAO;   ///< Vertex Array Object ID.
  GLuint ArrayBuffer; ///< Vertex and Color Information Array Buffer ID.
  GLuint PointsEBO;   ///< Indices Array Object ID.

  GLint vPosition; ///< Array Buffer position index.
  GLint vColor;    ///< Array Buffer color index.

  void LoadDataToGraphicsCard();

public:
  PointSet(GLint sz = 0);
  ~PointSet();

  void setSize(GLint size);
  GLint getSize();
  void setVertex(GLint pt, GLfloat x, GLfloat y, GLfloat z = 0, GLfloat w = 1);
  void setColor(GLint pt, GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1);
  void draw(GLenum mode = GL_TRIANGLES);
};

#endif // POINTSET_H_INCLUDED
