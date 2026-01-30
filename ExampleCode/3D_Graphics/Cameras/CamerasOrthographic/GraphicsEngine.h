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

#include "Axes.h"
#include "Cube.h"
#include "LoadShaders.h"
#include "SimpleSurface.h"
#include "SphericalCamera.h"
#include "SupportFunctions.h"
#include "YPRCamera.h"

/**
\file GraphicsEngine.h
\brief Header file for GraphicsEngine.cpp

\author    Don Spickler
\version   1.2
\date      1/14/2018

*/

/**
\class GraphicsEngine

\brief The GraphicsEngine class is an extension of sf::RenderWindow which
handles all of the graphics rendering in the program.

*/

class GraphicsEngine : public sf::RenderWindow {
private:
  GLenum mode;      ///< Mode, either line or fill.
  GLenum frontface; ///< The front face, CW or CCW
  GLenum cullface;  ///< Face mode for culling.

  bool verticalSync;     ///< Vertical synchronization is on or off.
  Cube box;              ///< Simple cube object.
  Axes coords;           ///< Axes Object
  SimpleSurface surface; ///< Simple surface object.

  GLuint PVMLoc; ///< Location ID of the PVM matrix in the shader.

  SphericalCamera sphcamera; ///< Spherical Camera
  YPRCamera yprcamera;       ///< Yaw-Pitch-Roll Camera
  int CameraNumber; ///< Camera number 1 = spherical, 2 = yaw-pitch-roll.

  glm::mat4 projection; ///< Projection Matrix

  GLboolean drawAxes; ///< Boolean for axes being drawn.
  GLboolean
      drawManyBoxes;     ///< Boolean for many boxes verses one box being drawn.
  GLboolean drawBoxes;   ///< Boolean for boxes being drawn.
  GLboolean drawSurface; ///< Boolean for surface being drawn.
  GLboolean isPrespective; ///< Boolean for perspective verses orthographic.
  GLboolean culling;       ///< Boolean for culling or not.

  void printOpenGLErrors();
  void print_GLM_Matrix(glm::mat4 m);

public:
  GraphicsEngine(std::string title = "OpenGL Window", GLint MajorVer = 3,
                 GLint MinorVer = 3, int width = 600, int height = 600);
  ~GraphicsEngine();

  void display();
  void changeMode();
  void setVerticalSync(bool);
  void toggleVerticalSync();
  void changeCullface();
  void changeFrontFace();
  void changeCulling();
  void screenshot();
  void resize();
  void setSize(unsigned int, unsigned int);
  Cube *getBox();
  SimpleSurface *getSurface();

  void setDrawManyBoxes(GLboolean b);
  void setDrawBoxes(GLboolean b);
  void setDrawAxes(GLboolean b);
  void setDrawSurface(GLboolean b);

  void setProjectionMatrix();
  void setPrespective(GLboolean b);
  GLboolean getPrespective();
  GLboolean isSphericalCameraOn();
  void setSphericalCameraOn();
  GLboolean isYPRCameraOn();
  void setYPRCameraOn();

  SphericalCamera *getSphericalCamera();
  YPRCamera *getYPRCamera();
};

#endif // GRAPHICSENGINE_H_INCLUDED
