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
#include "SphericalCamera.h"
#include "SupportFunctions.h"
#include "YPRCamera.h"
#include "teapot.h"

/**
\file GraphicsEngine.h
\brief Header file for GraphicsEngine.cpp

\author    Don Spickler
\version   1.2
\date      1/20/2018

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

  GLuint ModelLoc;  ///< Location ID of the Model matrix in the shader.
  GLuint NormalLoc; ///< Location ID of the Normal matrix in the shader.
  GLuint PVMLoc;    ///< Location ID of the PVM matrix in the shader.
  GLuint program;   ///< ID of the shader program.
  GLuint axesprogram;
  GLuint AxesPVMLoc;

  SphericalCamera sphcamera; ///< Spherical Camera
  YPRCamera yprcamera;       ///< Yaw-Pitch-Roll Camera
  int CameraNumber; ///< Camera number 1 = spherical, 2 = yaw-pitch-roll.
  SphericalCamera
      LtPos; ///< Spherical "Camera" to control position of the light.

  Material mat; ///< Material of the current object.
  Light lt;     ///< Light object.

  Models lightobj; ///< Used for sphere at light source.
  Models plane;    ///< Plane
  Models obj;      ///< Model Object

  glm::mat4 projection; ///< Projection Matrix
  glm::mat4 model;      ///< Model Matrix

  GLboolean drawAxes; ///< Boolean for axes being drawn.

  void printOpenGLErrors();
  void print_GLM_Matrix(glm::mat4 m);
  void print_GLM_Matrix(glm::mat3 m);

  // Tess values
  GLint InnerDivisions; ///< The number of inner divisions for the shader.
  GLint OuterDivisions; ///< The number of outer divisions for the shader.
  GLint maxDiv; ///< The maximum number of divisions determined by the graphics
                ///< card.

  void displayAxes();
  void displayObjects();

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
  void toggleDrawAxes();

  GLboolean isSphericalCameraOn();
  void setSphericalCameraOn();
  GLboolean isYPRCameraOn();
  void setYPRCameraOn();

  void loadLight(Light Lt);
  void loadMaterial(Material Mat);

  void turnLightOn();
  void turnLightOff();

  void ChangeInnerDivisions(int n);
  void ChangeOuterDivisions(int n);

  SphericalCamera *getLtPos();
  SphericalCamera *getSphericalCamera();
  YPRCamera *getYPRCamera();
};

#endif // GRAPHICSENGINE_H_INCLUDED
