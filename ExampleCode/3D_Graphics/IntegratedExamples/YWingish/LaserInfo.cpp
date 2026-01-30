#include "LaserInfo.h"

/**
\file LaserInfo.cpp
\brief Implementation for graphing a Laser object.

\author    Don Spickler
\version   1.1
\date      6/10/2018

*/

/**
\brief Constructor

Sets the attributes of the laser blast animation.

\param s --- Starting position (x, y, z).
\param d --- Direction vector <x, y, z>.
\param l --- Length.

*/

LaserInfo::LaserInfo(glm::vec3 s, glm::vec3 d, float l) {
  start = s;
  direction = glm::normalize(d);
  length = l;
  color = glm::vec4(1, 0, 0, 1);
}

/**
\brief Destructor

*/
LaserInfo::~LaserInfo() {}

/**
\brief Returns the start time, in seconds, of the laser blast animation.

*/
float LaserInfo::getTimeStamp() { return timestamp; }

/**
\brief Sets the start time, in seconds, of the laser blast animation.

\param ts --- Time, in seconds, of the start of the laser blast.

*/
void LaserInfo::setTimeStamp(float ts) { timestamp = ts; }

/**
\brief Sets the color of the laser.

\param c --- Color (r, g, b, a).

*/
void LaserInfo::setColor(glm::vec4 c) { color = c; }

/**
\brief Returns the color of the laser.

*/
glm::vec4 LaserInfo::getColor() { return color; }

/**
\brief Returns the starting position of the laser blast, (x, y, z).

*/
glm::vec3 LaserInfo::getStart() { return start; }

/**
\brief Returns the direction of the laser blast, <x, y, z)>.

*/
glm::vec3 LaserInfo::getDirection() { return direction; }

/**
\brief Returns the length of the laser blast.

*/
float LaserInfo::getLength() { return length; }

/**
\brief Determines if the laser (visible line segment) intersects a sphere.  This
is used to determine if the laser has hit a ship in the program.  The ships use
a simple sphere to determine a hit of the laser.

\param center --- Center of the sphere for intersection test.
\param radius --- Radius of the sphere for intersection test.

*/
bool LaserInfo::intersectSphere(glm::vec3 center, float radius) {
  glm::vec3 b = center - start;
  float comp = glm::dot(direction, b);

  if (comp < 0 || comp > 10 * length)
    return false;

  glm::vec3 p = comp * direction;
  if (glm::distance(p, b) <= radius)
    return true;

  return false;
}

/**
\brief Updates the position of the laser blast by the time and given speed of
the laser.

\param now --- The current time, in seconds.
\param speed --- The speed of the laser.

*/
void LaserInfo::update(float now, float speed) {
  float x = direction.x * speed * (now - timestamp);
  float y = direction.y * speed * (now - timestamp);
  float z = direction.z * speed * (now - timestamp);

  glm::vec3 move(x, y, z);
  start = start + move;
}
