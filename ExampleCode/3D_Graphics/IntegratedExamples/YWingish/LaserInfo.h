#ifndef LaserInfo_H_INCLUDED
#define LaserInfo_H_INCLUDED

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
\file LaserInfo.h
\brief Header file for LaserInfo.cpp

\author    Don Spickler
\version   1.1
\date      6/10/2018

*/

/**
\class LaserInfo

\brief The LaserInfo class is a control class for the Laser object.

The two should be used together where there is one laser object loaded to the
graphics card and a LaserInfo object for each laser blast.  The LaserInfo
object, along with the appropriate shader programs, will control and render the
single Laser object in multiple positions and colors for each frame.

*/

class LaserInfo {
private:
  glm::vec3 start;     ///<  Starting position of the laser fire.
  glm::vec3 direction; ///<  Direction of the laser fire.
  float length; ///<  Length of the line segment to use for drawing the laser.
  glm::vec4 color; ///<  Color of the laser (r, g, b, a).
  float timestamp; ///<  Time, in seconds, of the beginning of the laser blast
                   ///<  animation.

public:
  LaserInfo(glm::vec3 s, glm::vec3 d, float l);
  ~LaserInfo();

  float getTimeStamp();
  void setTimeStamp(float ts);
  void setColor(glm::vec4 c);
  glm::vec4 getColor();

  void update(float now, float speed);

  bool intersectSphere(glm::vec3 center, float radius);

  glm::vec3 getStart();
  glm::vec3 getDirection();
  float getLength();
};

#endif // LaserInfo_H_INCLUDED
