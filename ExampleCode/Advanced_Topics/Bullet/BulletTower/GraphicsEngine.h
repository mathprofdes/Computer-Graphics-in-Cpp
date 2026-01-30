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
#include "Models.h"
#include "SphericalCamera.h"
#include "SupportFunctions.h"
#include "YPRCamera.h"
#include "btModels.h"
#include "btTeapot.h"
#include "btYPRCamera.h"

/**
\file GraphicsEngine.h
\brief Header file for GraphicsEngine.cpp

\author    Don Spickler
\version   1.2
\date      3/3/2018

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
  int blocklevels;      ///< Number of levels.
  btModels CMSphere;    ///< Sphere Object for Cube Map.
  bool showViews;       ///< Boolean for showing the multiple views.

  Models water; ///< Model Object for a sphere.

  btModels torus;        ///< Model Object for the torus.
  btModels graphictorus; ///< Model Object for graphing the torus.

  GLuint ModelLoc;    ///< Location ID of the Model matrix in the shader.
  GLuint NormalLoc;   ///< Location ID of the Normal matrix in the shader.
  GLuint PVMLoc;      ///< Location ID of the PVM matrix in the shader.
  GLuint texTransLoc; ///< Location ID of the texture transformation matrix in
                      ///< the shader.

  GLuint program;   ///< ID of the shader program.
  GLuint CMprogram; ///< ID of the cube map shader program.

  btBvhTriangleMeshShape *ground; ///< Mesh for the ground.

  btYPRCamera
      *yprcamera; ///< Yaw-Pitch-Roll Camera that uses the bullet interface.
  SphericalCamera
      LtPos[10]; ///< Spherical "Camera" to control position of the light.

  Material mat;        ///< Material of the current object.
  Light lt[10];        ///< Light object.
  GLuint texID[6];     ///< Texture IDs.
  GLuint CubeMapTexId; ///< Cube Map Texture ID.
  glm::mat4 textrans;  ///< Texture transformation matrix.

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

  void LoadLights(Light Lt[], std::string name, int num);
  void LoadLight(Light Lt, std::string name, int i);
  void turnLightOn();
  void turnLightOff();
  void turnLightOn(std::string name, int i);
  void turnLightOff(std::string name, int i);
  void turnLightsOn(std::string name, int num);
  void turnLightsOff(std::string name, int num);
  void turnTexturesOff(std::string name, int num);
  void turnTexturesOn(std::string name, int num);
  void turnTextureOff(std::string name, int i);
  void turnTextureOn(std::string name, int i);

  btYPRCamera *getYPRCamera();
  btRigidBody *addBox(float cx, float cy, float cz, float xhe, float yhe,
                      float zhe, float m, std::string name = "Box");
  btRigidBody *addSphere(float cx, float cy, float cz, float rad, float m,
                         std::string name = "Sphere");

  void addSphere();
  void addCube();
  void addTeapot();
  void addTorus();
  void ResetScene();
  void ResetCamera();
  void UpdateScene();
  int getNumObjects();
  void FireSphere();
  void FireBox();
  void FireRandomSphere();
  void FireRandomBox();
  void FireRandomTeapot();
  void FireRandomTorus();
};

#endif // GRAPHICSENGINE_H_INCLUDED
