#ifndef GRAPHICSENGINE_H_INCLUDED
#define GRAPHICSENGINE_H_INCLUDED

#ifdef __APPLE__
#include <OpenGL/gl3.h>
#include <OpenGL/glu.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

#include <SFML/Graphics.hpp>
#include <SFML/OpenGL.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <stdio.h>
#include <string>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "TypedRigidBody.h"
#include <btBulletDynamicsCommon.h>

#include "Cube.h"
#include "Light.h"
#include "LoadShaders.h"
#include "Material.h"
#include "MaterialPresets.h"
#include "Ray.h"
#include "SphericalCamera.h"
#include "SupportFunctions.h"
#include "btModels.h"
#include "btTeapot.h"
#include "btYPRCamera.h"

/**
\file GraphicsEngine.h
\brief Header file for GraphicsEngine.cpp

\author    Don Spickler
\version   1.2
\date      2/27/2018

*/

/**
\class GraphicsEngine

\brief The GraphicsEngine class is an extension of sf::RenderWindow which
handles all of the graphics rendering in the program.

*/

class GraphicsEngine : public sf::RenderWindow {
private:
  GLenum mode;          ///< Mode, either point, line or fill.
  bool verticalSync;    ///< Vertical synchronization is on or off.
  Cube cube;            ///< Cube Object
  btModels sphere;      ///< Model Object for a sphere.
  btModels groundModel; ///< Model Object for the ground.
  btTeapot pot;         ///< Model Object for the teapot.
  Ray ray;              ///< Ray Object

  btModels torus;        ///< Model Object for the torus.
  btModels graphictorus; ///< Model Object for graphing the torus.

  GLuint ModelLoc;  ///< Location ID of the Model matrix in the shader.
  GLuint NormalLoc; ///< Location ID of the Normal matrix in the shader.
  GLuint PVMLoc;    ///< Location ID of the PVM matrix in the shader.
  GLuint program;   ///< ID of the shader program.

  btBvhTriangleMeshShape *ground; ///< Mesh for the ground.

  btYPRCamera
      *yprcamera; ///< Yaw-Pitch-Roll Camera that uses the bullet interface.
  SphericalCamera
      LtPos[10]; ///< Spherical "Camera" to control position of the light.

  Material mat; ///< Material of the current object.
  Light lt[10]; ///< Light object.

  glm::mat4 projection; ///< Projection Matrix
  glm::mat4 model;      ///< Model Matrix

  btClock bt_clock, bt_clocktotal; ///< Bullet Clocks for step timing.
  btDefaultCollisionConfiguration
      *collisionConfiguration;       ///< Bullet Collision Configuration
  btCollisionDispatcher *dispatcher; ///< Bullet Collision Dispatcher
  btBroadphaseInterface *overlappingPairCache; ///< Bullet Broadphase Interface
  btSequentialImpulseConstraintSolver
      *solver; ///< Bullet Sequential Impulse Constraint Solver
  btDiscreteDynamicsWorld *dynamicsWorld; ///< Bullet Dynamics World
  btAlignedObjectArray<btCollisionShape *>
      collisionShapes; ///< Bullet Array for the spheres and boxes.
  btAlignedObjectArray<btCollisionObject *>
      spinnerShapes;            ///< Bullet Array for the spinning sticks.
  btCollisionObject *groundObj; ///< The ground object.
  btScalar restitution;         ///< The bounce factor on all objects.

  btAlignedObjectArray<const btCollisionObject *>
      hitBoxes; ///< Array of objects hit by the ray.
  const btCollisionObject
      *closeHitBox; ///< Pointer to the closest object hit by the ray.

  void printOpenGLErrors();
  void print_GLM_Matrix(glm::mat4 m);
  void print_GLM_Matrix(glm::mat3 m);

  btScalar getTimeMicroseconds();
  btScalar getDeltaTimeMicroseconds();

  void ExitPhysics();
  void InitPhysics();

public:
  GraphicsEngine(std::string title = "OpenGL Window", GLint MajorVer = 3,
                 GLint MinorVer = 3, int width = 600, int height = 600);
  ~GraphicsEngine();

  void display();
  void changeMode();
  void setVerticalSync(bool);
  void toggleVerticalSync();
  void screenshot();
  void resize();
  void setSize(unsigned int, unsigned int);
  GLfloat *getScreenBounds();

  void loadLight(Light Lt);
  void loadMaterial(Material Mat);
  void loadMatrices(glm::mat4 projection, glm::mat4 view, glm::mat4 model,
                    GLuint PVMLocation, GLuint ModelLocation,
                    GLuint NormalLocation);

  void turnLightOn();
  void turnLightOff();
  void turnLightOn(std::string name, int i);
  void turnLightOff(std::string name, int i);
  void turnLightsOn(std::string name, int num);
  void turnLightsOff(std::string name, int num);

  void LoadLights(Light Lt[], std::string name, int num);
  void LoadLight(Light Lt, std::string name, int i);

  SphericalCamera *getSphericalCamera();
  btYPRCamera *getYPRCamera();

  void addRandomSphere();
  void addRandomCube();
  void addTeapot();
  void addTorus();
  void ResetScene();
  void ResetCamera();

  void addSphere(float cx = 0, float cy = 0, float cz = 0, float rad = 1,
                 float m = 1, float f = 0.5, float rf = 0.5, float res = 0.5,
                 std::string name = "");
  void addCube(float cx = 0, float cy = 0, float cz = 0, float xhe = 1,
               float yhe = 1, float zhe = 1, float m = 1, float f = 0.5,
               float rf = 0.5, float res = 0.5, std::string name = "");

  void doRayTestPrint();
  void doRayTest();
  void doRayTestFire(int killAll);

  void UpdateScene();
  int getNumObjects();
};

#endif // GRAPHICSENGINE_H_INCLUDED
