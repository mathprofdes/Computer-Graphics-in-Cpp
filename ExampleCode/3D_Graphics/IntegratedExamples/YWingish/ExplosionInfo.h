#ifndef ExplosionInfo_H_INCLUDED
#define ExplosionInfo_H_INCLUDED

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
#include <stdlib.h>

#include "SupportFunctions.h"

/**
\file ExplosionInfo.h
\brief Header file for ExplosionInfo.cpp

\author    Don Spickler
\version   1.1
\date      6/14/2018

*/

/**
\class ExplosionInfo

\brief This class holds information about the processing of an explosion.

It is used in conjunction with the Explosion class that draws the actual object.
This class holds the information and attributes of the explosion.  The reason
for splitting the graphing of explosions is so that one instance of the
explosion class data can be used to draw several explosions of different types
using separate instances of the ExplosionInfo objects.

*/

class ExplosionInfo {
private:
  glm::vec3 Center; ///<  Center of the explosion.
  float ScaleStart; ///<  Scaling factor for where the explosion is to start.
                    ///<  Must be greater than 0.
  float ScaleMax;  ///<  Scaling factor for where the explosion is to end.  Must
                   ///<  be greater than 0.
  float Timestamp; ///<  Time when explosion starts, in seconds.  Use a system
                   ///<  clock or one in a library to set this.
  float Duration;  ///<  Length of time, in seconds, for the explosion.
  float Fade; ///<  Fading factor used with blending to fade the explosion out
              ///<  during the animation.

  float rotationAngle; ///<  Rotation angle to use on the Explosion object so
                       ///<  that the user sees the explosion differently.
  glm::vec3 rotationVector; ///<  Vector around which the rotation is done.

  float scalefactor; ///<  Scaling factor to scale the Explosion class so that
                     ///<  the explosion grows.  This is linked to the duration
                     ///<  and scaling factor attributes.

public:
  ExplosionInfo();
  ~ExplosionInfo();

  float getTimeStamp();
  void setTimeStamp(float ts);
  glm::vec3 getCenter();
  void setCenter(glm::vec3 center);
  void setScales(float start, float max);
  void setDuration(float duration);
  float getDuration();
  bool explosionEnded(float now);

  float getRotationAngle();
  glm::vec3 getRotationVector();

  float getScale();
  float getFade();

  void update(float now);
};

#endif // ExplosionInfo_H_INCLUDED
