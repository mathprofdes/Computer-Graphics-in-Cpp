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

#include "Axes.h"
#include "Light.h"
#include "LoadShaders.h"
#include "Material.h"
#include "MaterialPresets.h"
#include "Models.h"
#include "Plane.h"
#include "Sphere.h"
#include "SphericalCamera.h"
#include "SupportFunctions.h"
#include "YPRCamera.h"
#include "teapot.h"

/**
\file GraphicsEngine.h
\brief Header file for GraphicsEngine.cpp

\author    Don Spickler
\version   1.3
\date      2/1/2018

*/

/**
\class GraphicsEngine

\brief The GraphicsEngine class is an extension of sf::RenderWindow which
handles all of the graphics rendering in the program.

*/

class GraphicsEngine : public sf::RenderWindow {
private:
  GLenum mode;       ///< Mode, either point, line or fill.
  bool verticalSync; ///< Vertical synchronization is on or off.
  Axes coords;       ///< Axes Object
  teapot pot;        ///< Teapot Object
  Plane plane;       ///< Plane Object
  Sphere sphere;     ///< Sphere Object

  GLuint ModelLoc;    ///< Location ID of the Model matrix in the shader.
  GLuint NormalLoc;   ///< Location ID of the Normal matrix in the shader.
  GLuint PVMLoc;      ///< Location ID of the PVM matrix in the shader.
  GLuint texTransLoc; ///< Location ID of the texture transformation matrix in
                      ///< the shader.
  GLuint program;     ///< ID of the shader program.
  GLuint CMprogram;   ///< ID of the cube map shader program.

  SphericalCamera sphcamera; ///< Spherical Camera
  YPRCamera yprcamera;       ///< Yaw-Pitch-Roll Camera
  int CameraNumber; ///< Camera number 1 = spherical, 2 = yaw-pitch-roll.
  SphericalCamera
      LtPos[10]; ///< Spherical "Camera" to control position of the light.

  Material mat;        ///< Material of the current object.
  Light lt[10];        ///< Light object.
  GLuint texID[6];     ///< Texture IDs.
  GLuint CubeMapTexId; ///< Cube Map Texture ID.

  Models lightobj; ///< Used for sphere at light source.
  Models obj;      ///< Model Object
  Models CMSphere; ///< Sphere Object for Cube Map

  glm::mat4 projection; ///< Projection Matrix
  glm::mat4 model;      ///< Model Matrix
  glm::mat4 textrans;   ///< Texture transformation matrix.

  GLboolean drawAxes;      ///< Boolean for axes being drawn.
  GLboolean drawLights;    ///< Boolean for lights being drawn.
  GLboolean drawCubeMap;   ///< Boolean for cube map being drawn.
  GLboolean drawCubeFirst; ///< Boolean for cube map to be drawn before other
                           ///< objects, otherwise after.

  void printOpenGLErrors();
  void print_GLM_Matrix(glm::mat4 m);
  void print_GLM_Matrix(glm::mat3 m);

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
  void setDrawAxes(GLboolean b);

  GLboolean isSphericalCameraOn();
  void setSphericalCameraOn();
  GLboolean isYPRCameraOn();
  void setYPRCameraOn();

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

  void turnTexturesOff(std::string name, int num);
  void turnTexturesOn(std::string name, int num);
  void turnTextureOff(std::string name, int i);
  void turnTextureOn(std::string name, int i);

  void toggleDrawAxes();
  void toggleDrawLights();
  void toggleDrawCubeMap();
  void toggleDrawCubeMapFirst();

  void LoadLights(Light Lt[], std::string name, int num);
  void LoadLight(Light Lt, std::string name, int i);

  SphericalCamera *getLtPos();
  SphericalCamera *getSphericalCamera();
  YPRCamera *getYPRCamera();
};

#endif // GRAPHICSENGINE_H_INCLUDED
