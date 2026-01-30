#include "ExplosionInfo.h"

/**
\file ExplosionInfo.cpp
\brief Implementation for the ExplosionInfo class.

\author    Don Spickler
\version   1.1
\date      6/14/2018

*/

/**
\brief Constructor

Sets some default values of the attributes.

*/

ExplosionInfo::ExplosionInfo() {
  Fade = 1;
  scalefactor = 1;

  rotationAngle = (float)rand() / (float)RAND_MAX * 2 * PI;
  rotationVector.x = (float)rand() / (float)RAND_MAX * 2 - 1;
  rotationVector.y = (float)rand() / (float)RAND_MAX * 2 - 1;
  rotationVector.z = (float)rand() / (float)RAND_MAX * 2 - 1;
}

/**
\brief Destructor

*/

ExplosionInfo::~ExplosionInfo() {}

/**
\brief Returns the timestamp, when the explosion was to start, in seconds.

*/

float ExplosionInfo::getTimeStamp() { return Timestamp; }

/**
\brief Sets the timestamp, when the explosion started, in seconds.

*/

void ExplosionInfo::setTimeStamp(float ts) { Timestamp = ts; }

/**
\brief Returns the current scaling factor that should be used by the shader that
plots the Explosion.

*/

float ExplosionInfo::getScale() { return scalefactor; }

/**
\brief Returns the current fading factor that should be used by the shader that
plots the Explosion.

*/

float ExplosionInfo::getFade() { return Fade; }

/**
\brief Returns the center of the Explosion.

*/

glm::vec3 ExplosionInfo::getCenter() { return Center; }

/**
\brief Sets the center of the Explosion.

\param center --- The (x, y, z) coordinates for the center of the explosion.

*/

void ExplosionInfo::setCenter(glm::vec3 center) { Center = center; }

/**
\brief Sets the scaling factors for the explosion, both must be greater than 0.

\param start --- Starting scaling factor.
\param max --- Maximum/ending scaling factor.

*/

void ExplosionInfo::setScales(float start, float max) {
  ScaleStart = start;
  ScaleMax = max;
  scalefactor = ScaleStart;
}

/**
\brief Sets the duration, in seconds, of the explosion.

\param duration --- The duration, in seconds, of the explosion.

*/

void ExplosionInfo::setDuration(float duration) { Duration = duration; }

/**
\brief Returns the duration, in seconds, of the explosion.

*/

float ExplosionInfo::getDuration() { return Duration; }

/**
\brief Returns the rotation angle.

*/

float ExplosionInfo::getRotationAngle() { return rotationAngle; }

/**
\brief Returns the rotation vector.

*/

glm::vec3 ExplosionInfo::getRotationVector() { return rotationVector; }

/**
\brief Returns a boolean on whether the rotation has ended.  Used by a driver to
determine if the instance should be reused or purged.

*/
bool ExplosionInfo::explosionEnded(float now) {
  return ((Duration + Timestamp) - now <= 0);
}

/**
\brief Updates the scaling factor and fading factor for the animation.  These
are to be used by a driver method and shader with the Explosion class.

\param now --- Current time, in seconds, of the animation.  Should be linked to
the system clock or one in a library.

*/

void ExplosionInfo::update(float now) {
  float factor = ScaleMax - ScaleStart;
  Fade = (Duration - (now - Timestamp)) / Duration;

  if (Fade < 0)
    Fade = 0;

  scalefactor = ScaleStart + factor / pow(3, Fade);

  if (scalefactor > ScaleMax)
    scalefactor = ScaleMax;

  if (scalefactor < ScaleStart)
    scalefactor = ScaleStart;
}
