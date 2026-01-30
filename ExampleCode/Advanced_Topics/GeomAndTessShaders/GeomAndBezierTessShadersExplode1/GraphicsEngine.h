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
    \version   1.3
    \date      12/29/2020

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

  GLuint ModelLoc;      ///< Location ID of the Model matrix in the shader.
  GLuint NormalLoc;     ///< Location ID of the Normal matrix in the shader.
  GLuint PVLoc;         ///< Location ID of the PVM matrix in the shader.
  GLuint texTransLoc;   ///< Location ID of the texture transformation matrix in
                        ///< the shader.
  GLuint useTextureLoc; ///< Location ID of the texture use flag in the shader.
  GLuint program;       ///< ID of the shader program.
  GLuint axesprogram;   ///< ID of the axes shader program.
  GLuint AxesPVMLoc;    ///< Location ID of the PVM matrix in the axes shader.

  GLfloat randArray[1000]; ///< Array of 1000 pseudo-random numbers between 0
                           ///< and 1 for use in the geometry shader.

  SphericalCamera sphcamera; ///< Spherical Camera
  YPRCamera yprcamera;       ///< Yaw-Pitch-Roll Camera
  int CameraNumber; ///< Camera number 1 = spherical, 2 = yaw-pitch-roll.
  SphericalCamera
      LtPos[10]; ///< Spherical "Camera" to control position of the light.

  Material mat; ///< Material of the current object.
  Light lt[10]; ///< Light object.

  Models lightobj; ///< Used for sphere at light source.
  Models obj;      ///< Model Object

  glm::mat4 projection; ///< Projection Matrix
  glm::mat4 model;      ///< Model Matrix
  glm::mat4 textrans;   ///< Texture transformation matrix.

  GLboolean drawAxes; ///< Boolean for axes being drawn.
  float vecscale;     ///< Scale factor used for controlling the explosion.

  // Tess values
  GLint InnerDivisions; ///< The number of inner divisions for the shader.
  GLint OuterDivisions; ///< The number of outer divisions for the shader.
  GLint maxDiv; ///< The maximum number of divisions determined by the graphics
                ///< card.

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

  void toggleDrawAxes();
  void ChangeScale(float s);

  void LoadLights(Light Lt[], std::string name, int num);
  void LoadLight(Light Lt, std::string name, int i);

  void ChangeInnerDivisions(int n);
  void ChangeOuterDivisions(int n);

  SphericalCamera *getLtPos();
  SphericalCamera *getSphericalCamera();
  YPRCamera *getYPRCamera();
};

#endif // GRAPHICSENGINE_H_INCLUDED
