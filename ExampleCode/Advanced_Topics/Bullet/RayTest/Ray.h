#ifndef RAY_H_INCLUDED
#define RAY_H_INCLUDED

#ifdef __APPLE__
#include <OpenGL/gl3.h>
#include <OpenGL/glu.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "SupportFunctions.h"

/**
\file Ray.h

\brief Header file for Ray.cpp

\author    Don Spickler
\version   1.2
\date      2/27/2018

*/

/**
\class Ray

\brief The ray class draws a ray from the From point to the To point
in the current color.

*/

class Ray {
private:
  glm::vec4 Color; ///< Solid color of the box, if the mode is selected.
  glm::vec3 From;  ///< Starting position of the ray.
  glm::vec3 To;    ///< Ending position of the ray.

  GLuint vboptr; ///< ID for VBO.
  GLuint eboptr; ///< ID for index array.
  GLuint bufptr; ///< ID for array buffer.

  void GenArrayIDs();
  void LoadDataToGraphicsCard();

public:
  Ray();
  Ray(GLfloat fx, GLfloat fy, GLfloat fz, GLfloat tx, GLfloat ty, GLfloat tz);
  Ray(glm::vec3 from, glm::vec3 to);
  Ray(GLfloat fx, GLfloat fy, GLfloat fz, GLfloat tx, GLfloat ty, GLfloat tz,
      GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1);
  Ray(glm::vec3 from, glm::vec3 to, glm::vec4 col);
  ~Ray();

  void setColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1);
  void setColor(glm::vec4 col);
  void setFrom(GLfloat x, GLfloat y, GLfloat z);
  void setTo(GLfloat x, GLfloat y, GLfloat z);
  void setFrom(glm::vec3 from);
  void setTo(glm::vec3 to);

  void draw();
};

#endif // CUBE_H_INCLUDED
