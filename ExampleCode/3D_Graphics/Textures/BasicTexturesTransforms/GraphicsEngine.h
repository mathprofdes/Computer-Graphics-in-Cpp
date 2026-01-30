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
#include "LoadShaders.h"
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
\version   1.2
\date      1/30/2018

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

  GLuint PVMLoc;        ///< Location ID of the PVM matrix in the shader.
  GLuint texTransLoc;   ///< Location ID of the texture transformation matrix in
                        ///< the shader.
  GLuint useTextureLoc; ///< Location ID of the texture use flag in the shader.
  GLuint program;       ///< ID of the shader program.

  SphericalCamera sphcamera; ///< Spherical Camera
  YPRCamera yprcamera;       ///< Yaw-Pitch-Roll Camera
  int CameraNumber; ///< Camera number 1 = spherical, 2 = yaw-pitch-roll.

  Plane plane;   ///< Plane
  Sphere sphere; ///< Sphere
  teapot pot;    ///< Teapot

  glm::mat4 projection; ///< Projection Matrix
  glm::mat4 model;      ///< Model Matrix
  glm::mat4 textrans;   ///< Texture transformation matrix.
  GLboolean drawAxes;   ///< Boolean for axes being drawn.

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
  void toggleDrawAxes();

  GLboolean isSphericalCameraOn();
  void setSphericalCameraOn();
  GLboolean isYPRCameraOn();
  void setYPRCameraOn();

  SphericalCamera *getSphericalCamera();
  YPRCamera *getYPRCamera();
};

#endif // GRAPHICSENGINE_H_INCLUDED
