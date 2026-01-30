#ifndef ShipNavInfo_H_INCLUDED
#define ShipNavInfo_H_INCLUDED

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
#include "YPRCamera.h"

/**
\file ShipNavInfo.h
\brief Header file for ShipNavInfo.cpp

\author    Don Spickler
\version   1.1
\date      6/14/2018

*/

/**
\class ShipNavInfo

\brief Companion class for the ObjModels class that tracks the position and
other attributes of the spaceships in the program.

This class holds speed, position, yaw-pitch-roll, laser cannon offsets, etc.
information associated with the ships in the game. It is so that a single
ObjModel model of a ship can be loaded to the graphics card and rendered many
times, once for each ShipNavInfo instance.

There are four ship types,

- 0 = SHIP_NO_DEFENSE --- No defense or evading.  The ship does not have any
automatic controls built into this class to fire a laser or auto-pilot evade the
YWing ship.
- 1 = SHIP_DRONE_FIRE --- Defense and no evading.  The ship will automatically
file a laser
- 2 = SHIP_TIE_EVADE --- Evade when YWing is close and change direction during
play.  Used by the Tie Fighters when the YWing is behind them and is getting
close.
- 3 = SHIP_TIE_CHANGE_DIR --- Change direction during play.  Ship changes
direction during gameplay and evades when YWing is close.

*/

#define SHIP_NO_DEFENSE 0
#define SHIP_DRONE_FIRE 1
#define SHIP_TIE_EVADE 2
#define SHIP_TIE_CHANGE_DIR 3

class ShipNavInfo {
private:
  glm::vec3 *LaserStartOffsets; ///< Array of offsets from the origin of the
                                ///< model to the laser cannon of the model.
  int numLasers;                ///< The number of laser cannons the ship has.

  float linearSpeed;     ///< Current speed of the ship.
  float MaxLinearSpeed;  ///< Maximum speed of the ship.
  float rotationalSpeed; ///< Rotational speed of the ship, if it rotates around
                         ///< an axis.
  glm::vec3 rotationVector; ///< Rotational vector of the ship, if it rotates
                            ///< around an axis.

  int shiptype; ///< Ship type.

  float lastupdatetime; ///< Timestamp for the last update done, used for
                        ///< auto-pilot movement of the ships of certain types.
  bool FireLaser; ///< Determines if the laser is due to fire.  A driver program
                  ///< would poll this and fire a laser object when true.
  float lastLaserFire; ///< Timestamp for the last laser fire.  Used to make
                       ///< sure that the lasers have some delay in firing.
  int laserposition; ///< Last position (cannon) that was fired, this helps when
                     ///< alternation of the cannon firing is desired.

  float minCourseChangeTime; ///< The minimum amount of time before a course
                             ///< change it made.
  float maxCourseChangeTime; ///< The maximum amount of time before a course
                             ///< change it made.
  glm::vec3
      targetVector; ///< New course heading for the ship to smoothly fly into.

  float Random(float min, float max);

public:
  ShipNavInfo(int numl = 1);
  ~ShipNavInfo();

  void setLaserStartOffset(int lasernum, glm::vec3 v);
  glm::vec3 getLaserStartOffset(int lasernum);

  void setNumLasers(int numl);
  int getNumLasers();

  void setShipType(int type);
  int getShipType();

  void setSpeed(float lsp);
  void setRotation(float rsp, glm::vec3 rv);

  bool shouldFireLaser();
  void LaserFired(float now);
  float getLastLaserFiredTime();

  void setLastLaserFired(int laserpos);
  int getLastLaserFired();

  void setLastUpdateTime(float LastTime);

  void setTargetVector(glm::vec3 tv);
  glm::vec3 getTargetVector();

  void update(float time, ShipNavInfo ywing);

  YPRCamera ypr; ///< Yaw-Pitch-Roll positioning for the ship.
};

#endif // Laser_H_INCLUDED
