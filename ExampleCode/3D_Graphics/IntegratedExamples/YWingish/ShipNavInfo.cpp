#include "ShipNavInfo.h"

/**
\file ShipNavInfo.cpp
\brief Implementation for ShipNavInfo.h.

\author    Don Spickler
\version   1.1
\date      6/14/2018

*/

/**
\brief Constructor

Sets the default values for the ship information attributes.

*/

ShipNavInfo::ShipNavInfo(int numl) {
  numLasers = numl;
  LaserStartOffsets = new glm::vec3[numLasers];
  shiptype = 0;
  FireLaser = false;
  lastLaserFire = 0;
  laserposition = 0;
  lastupdatetime = 0;

  linearSpeed = 0;
  rotationalSpeed = 0;
  rotationVector = glm::vec3(0, 0, 0);

  minCourseChangeTime = 0;
  maxCourseChangeTime = 0;
  targetVector = ypr.getView();
}

/**
\brief Destructor

*/
ShipNavInfo::~ShipNavInfo() {}

/**
\brief Sets the offset of a laser cannon.

\param lasernum --- Cannon number to set.
\param v --- Coordinates of the offset relative to the origin position of the
ship.

*/
void ShipNavInfo::setLaserStartOffset(int lasernum, glm::vec3 v) {
  if (lasernum >= numLasers || lasernum < 0)
    return;

  LaserStartOffsets[lasernum] = v;
}

/**
\brief Returns the vector of the cannon offset.

\param lasernum --- Cannon number.

*/
glm::vec3 ShipNavInfo::getLaserStartOffset(int lasernum) {
  if (lasernum >= numLasers || lasernum < 0)
    return glm::vec3(0, 0, 0);

  return LaserStartOffsets[lasernum];
}

/**
\brief Sets the number of lasers the ship has.

\param numl --- Number of lasers for the ship.

*/
void ShipNavInfo::setNumLasers(int numl) {
  numLasers = numl;
  delete[] LaserStartOffsets;
  LaserStartOffsets = new glm::vec3[numLasers];
}

/**
\brief Returns the number of lasers the ship has.

*/
int ShipNavInfo::getNumLasers() { return numLasers; }

/**
\brief Sets the speed of the ship.

*/
void ShipNavInfo::setSpeed(float lsp) {
  linearSpeed = lsp;
  MaxLinearSpeed = lsp;
}

/**
\brief Sets the rotational speed for the ship.

\param rsp --- Speed of the rotation, in degrees per second.
\param rv --- Coordinates of the offset relative to the origin position of the
ship.

*/
void ShipNavInfo::setRotation(float rsp, glm::vec3 rv) {
  rotationalSpeed = rsp;
  rotationVector = rv;
}

/**
\brief Sets the ship type.

\param type --- Type of ship.

*/
void ShipNavInfo::setShipType(int type) { shiptype = type; }

/**
\brief Returns the ship type.

*/
int ShipNavInfo::getShipType() { return shiptype; }

/**
\brief Returns true if the ship should fire a laser.

This would be used by a driver program to create a laser object for that ship.

*/
bool ShipNavInfo::shouldFireLaser() { return FireLaser; }

/**
\brief Function to keep track of when the last laser was fired.

This should be called by a driver when a laser object is created for the ship.
This sets a timestamp for the last fire of the laser, so that lasers are not
fired too rapidly.

\param now --- Current time in seconds.

*/
void ShipNavInfo::LaserFired(float now) {
  FireLaser = false;
  lastLaserFire = now;
}

/**
\brief Returns the timestamp for the last fire of the laser.

*/
float ShipNavInfo::getLastLaserFiredTime() { return lastLaserFire; }

/**
\brief Sets the last laser that was fired, that is, the laser cannon number.

*/
void ShipNavInfo::setLastLaserFired(int laserpos) { laserposition = laserpos; }

/**
\brief Returns the last laser that was fired, that is, the laser cannon number.

*/
int ShipNavInfo::getLastLaserFired() { return laserposition; }

/**
\brief Sets the target vector for the ship.

This is used for ships that are in autopilot mode.  When in autopilot mode the
program will adjust the yaw and pitch to position the direction of the ship
along this target vector.  The program does this altering of direction over
several seconds to make the transition smooth.

\param tv --- The new target vector.

*/
void ShipNavInfo::setTargetVector(glm::vec3 tv) { targetVector = tv; }

/**
\brief Returns the target vector for the ship.

*/
glm::vec3 ShipNavInfo::getTargetVector() { return targetVector; }

/**
\brief Returns a random number between the given min and max numbers.

\param min --- Minimum value in return range.
\param max --- Maximum value in return range.

*/
float ShipNavInfo::Random(float min, float max) {
  float randf = ((float)rand()) / RAND_MAX;
  return min + randf * (max - min);
}

/**
\brief Sets the last update time.

This should be used by the driver program for new ships that enter the game
which use some type of autopilot.  This will synchronize the ship movement with
the current time of the game.

\param LastTime --- Current time, in seconds.

*/
void ShipNavInfo::setLastUpdateTime(float LastTime) {
  lastupdatetime = LastTime;
}

/**
\brief Updates the ship navigation and laser fire.

For ships that are on autopilot or have automatic defenses this should be called
before each rendering of the game. This method will update the ship position,
set new target vectors if the ship's position is too close to the YWing, alter
the ship's course to align with the target vector, and determine the position of
the YWing with respect to the ship coordinates.  If the YWing is in front of the
ship the laser will be set to fire.

\param now --- Current time, in seconds.
\param ywing --- Current ShipNavInfo object for the YWing fighter.

*/
void ShipNavInfo::update(float now, ShipNavInfo ywing) {
  float elptime = now - lastupdatetime;
  glm::mat4 invShipTrans = glm::inverse(ypr.getWorldTransform());
  glm::vec4 ywingTransPos =
      invShipTrans * glm::vec4(ywing.ypr.getPosition(), 1);
  float distance = glm::distance(ywing.ypr.getPosition(), ypr.getPosition());

  if (shiptype == 0) {
    targetVector = ypr.getView();
  } else if (shiptype == 1) {
    targetVector = ypr.getView();
    if (distance < 100)
      FireLaser = true;
  } else if (shiptype == 2) {
    if (ywingTransPos.z < 0 && distance < 100 &&
        now > minCourseChangeTime) //  Evade the ywing
    {
      YPRCamera tempypr = ypr;
      tempypr.addYaw(Random(-45, 45));
      tempypr.addPitch(Random(-45, 45));
      targetVector = tempypr.getView();
      minCourseChangeTime = now + Random(1, 3);
    } else if (now > maxCourseChangeTime) //  Change direction now and then.
    {
      YPRCamera tempypr = ypr;
      tempypr.addYaw(Random(-45, 45));
      tempypr.addPitch(Random(-45, 45));
      targetVector = tempypr.getView();
      maxCourseChangeTime = now + Random(10, 25);
    }

    if (distance < 100 && ywingTransPos.z > 0)
      FireLaser = true;
  } else if (shiptype == 3) {
    if (now > maxCourseChangeTime) //  Change direction now and then.
    {
      YPRCamera tempypr = ypr;
      tempypr.addYaw(Random(-45, 45));
      tempypr.addPitch(Random(-45, 45));
      targetVector = tempypr.getView();
      maxCourseChangeTime = now + Random(10, 25);
    }

    if (distance < 100 && ywingTransPos.z > 0)
      FireLaser = true;
  }

  float turnfactor = 0.5;

  float dotprod = glm::dot(ypr.getView(), targetVector);
  ypr.addYaw(turnfactor);
  float newdotprod = glm::dot(ypr.getView(), targetVector);
  if (newdotprod < dotprod)
    ypr.addYaw(-turnfactor);
  else
    dotprod = newdotprod;

  ypr.addYaw(-turnfactor);
  newdotprod = glm::dot(ypr.getView(), targetVector);
  if (newdotprod < dotprod)
    ypr.addYaw(turnfactor);
  else
    dotprod = newdotprod;

  ypr.addPitch(turnfactor);
  newdotprod = glm::dot(ypr.getView(), targetVector);
  if (newdotprod < dotprod)
    ypr.addPitch(-turnfactor);
  else
    dotprod = newdotprod;

  ypr.addPitch(-turnfactor);
  newdotprod = glm::dot(ypr.getView(), targetVector);
  if (newdotprod < dotprod)
    ypr.addPitch(turnfactor);

  ypr.setPosition(ypr.getPosition() + linearSpeed * ypr.getView() * elptime);
  ypr.addYaw(rotationalSpeed * elptime * rotationVector.x);
  ypr.addPitch(rotationalSpeed * elptime * rotationVector.y);
  ypr.addRoll(rotationalSpeed * elptime * rotationVector.z);

  lastupdatetime = now;
}
