#ifndef btYPRCAMERA_H
#define btYPRCAMERA_H

#define GLM_FORCE_SWIZZLE
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <btBulletDynamicsCommon.h>

#include "SupportFunctions.h"

/**
\file btYPRCamera.h

\brief Header file for btYPRCamera.cpp

\author    Don Spickler
\version   1.1
\date      Written: 4/18/2016  <BR> Revised: 4/18/2016

*/

/**
\class btYPRCamera

\brief Creates a Yaw-Pitch-Roll camera that integrates into the Bullet Physics
world.  The camera is an extension of the btRigidBody class.

*/

class btYPRCamera : public btRigidBody {
private:
  btVector3 Position; ///< Camera position.
  btVector3 View;     ///< Direction of the line of sight.
  btVector3 UpVector; ///< Direction of up.

public:
  btYPRCamera(btScalar cameraRadius = 1, btScalar mass = 0.000001);

  void PositionCamera(btScalar X, btScalar Y, btScalar Z, btScalar vX,
                      btScalar vY, btScalar vZ, btScalar upX, btScalar upY,
                      btScalar upZ);
  void setPosition(btScalar X, btScalar Y, btScalar Z);
  void setView(btScalar X, btScalar Y, btScalar Z);
  void setUp(btScalar X, btScalar Y, btScalar Z);

  void PositionCamera(btVector3 pos, btVector3 view, btVector3 up);
  void setPosition(btVector3 pos);
  void setView(btVector3 view);
  void setUp(btVector3 up);

  void Normalize();

  glm::vec3 getPosition();
  glm::vec3 getView();
  glm::vec3 getUpVector();

  btVector3 getbtPosition();
  btVector3 getbtView();
  btVector3 getbtUpVector();

  glm::mat4 lookAt();
  btVector3 CalculateMotionNormal();

  void addPitch(btScalar num);
  void addYaw(btScalar num);
  void addRoll(btScalar num);
  void addYPR(btScalar y, btScalar p, btScalar r);

  void moveForward(btScalar num);
  void moveRight(btScalar num);
  void moveUp(btScalar num);
  void moveCamera(btScalar f, btScalar r, btScalar u);
  void stop();

  void updatePosition();
  void updateSpherePosition();

  void setMass(btScalar m);
};

#endif
