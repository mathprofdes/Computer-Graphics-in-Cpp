#ifndef Laser_H_INCLUDED
#define Laser_H_INCLUDED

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
\file Laser.h
\brief Header file for Laser.cpp

\author    Don Spickler
\version   1.1
\date      6/10/2018

*/

/**
\class Laser

\brief Laser object for rendering a laser blast in three dimensions.

The class takes a starting position, direction, and length, and draws a line
segment with the given length to the screen starting at the starting position
and in the given direction.  Needs to used in conjunction with a simple vertex
and fragment shader that can handle three-dimensional graphing with color
attributes.

*/

class Laser {
private:
  GLuint vboptr; ///< ID for the VBO.
  GLuint bufptr; ///< ID for the array buffer.
  GLuint eboptr; ///< ID for the index array buffer.

  glm::vec3 start;     ///<  Starting position of the laser fire.
  glm::vec3 direction; ///<  Direction of the laser fire.
  float length; ///<  Length of the line segment to use for drawing the laser.

  glm::vec4 color; ///<  Color of the laser (r, g, b, a).

  void LoadDataToGraphicsCard();

public:
  Laser();
  Laser(glm::vec3 s, glm::vec3 d, float l);
  ~Laser();

  void setup(glm::vec3 s, glm::vec3 d, float l, glm::vec4 c);
  glm::vec3 getStart();
  glm::vec3 getDirection();
  float getLength();

  void setColor(glm::vec4 c);
  glm::vec4 getColor();

  void draw();
};

#endif // Laser_H_INCLUDED
