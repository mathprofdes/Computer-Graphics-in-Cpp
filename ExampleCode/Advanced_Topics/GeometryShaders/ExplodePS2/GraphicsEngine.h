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
#include <time.h>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Axes.h"
#include "Explosion.h"
#include "LoadShaders.h"
#include "SphericalCamera.h"
#include "SupportFunctions.h"
#include "YPRCamera.h"

/**
\file GraphicsEngine.h
\brief Header file for GraphicsEngine.cpp

\author    Don Spickler
\version   1.3
\date      12/29/2020

*/

struct ExplosionWithTime {
  float timestamp;
  Explosion *explode;
};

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

  GLuint axesprogram;      ///< ID of the axes shader program.
  GLuint explosionprogram; ///< ID of the explosion shader program.

  SphericalCamera sphcamera; ///< Spherical Camera
  YPRCamera yprcamera;       ///< Yaw-Pitch-Roll Camera
  int CameraNumber; ///< Camera number 1 = spherical, 2 = yaw-pitch-roll.

  glm::mat4 projection; ///< Projection Matrix

  GLboolean drawAxes; ///< Boolean for axes being drawn.
  float vecscale;     ///< Scale factor used for controlling the explosion.

  sf::Clock clock; ///< SFML Clock for explosion animation.

  std::vector<ExplosionWithTime>
      explosions; ///< Vector of explosion and timestamp structures.

  void printOpenGLErrors();
  void print_GLM_Matrix(glm::mat4 m);
  void print_GLM_Matrix(glm::mat3 m);

public:
  GraphicsEngine(std::string title = "OpenGL Window", GLint MajorVer = 3,
                 GLint MinorVer = 3, int width = 600, int height = 600);
  ~GraphicsEngine();

  void display();
  void displayAxes();
  void displayObjects();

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

  void toggleDrawAxes();
  void ChangeScale(float s);

  SphericalCamera *getLtPos();
  SphericalCamera *getSphericalCamera();
  YPRCamera *getYPRCamera();
};

#endif // GRAPHICSENGINE_H_INCLUDED
