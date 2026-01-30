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
#include <stdlib.h>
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
#include "ObjModel.h"
#include "ProgramShaderStrings.h"
#include "SphericalCamera.h"
#include "SupportFunctions.h"
#include "YPRCamera.h"
#include "teapot.h"
#include "tinyfiledialogs.h"

/**
    \file GraphicsEngine.h
    \brief Header file for GraphicsEngine.cpp

    \author    Don Spickler
    \version   1.4
    \date      11/17/2020

*/

/**
    \class GraphicsEngine

    \brief The GraphicsEngine class is an extension of sf::RenderWindow which
    handles all of the graphics rendering in the program.

*/

class GraphicsEngine : public sf::RenderWindow {
private:
  std::string modelPath; ///< Path to the model files.
  std::string modelFile; ///< Filename of the model.

  float modelScaleFactor = 3;      ///< Model scaling factor.
  float modelTextureRatio = 0.3;   ///< Model texture ratio.
  float modelCameraupscale = 2;    ///< Ship camera vertical position.
  float modelCameraviewscale = 10; ///< Ship camera viewing vector position.
  bool modelCameraReverse =
      false;                   ///< Toggle for ship camera forward and backward.
  bool drawStarSphere = false; ///< Toggle for the starfield background.

  GLenum mode;       ///< Mode, either point, line or fill.
  bool verticalSync; ///< Vertical synchronization is on or off.
  bool drawAxes;     ///< Boolean for drawing the axes.
  bool drawLights;   ///< Boolean for drawing the lights.

  GLuint ModelLoc;  ///< Location ID of the Model matrix in the shader.
  GLuint NormalLoc; ///< Location ID of the Normal matrix in the shader.
  GLuint PVMLoc;    ///< Location ID of the PVM matrix in the shader.
  GLuint program;   ///< ID of the shader program.
  GLuint CMprogram; ///< ID of the cube map shader program.

  SphericalCamera sphcamera; ///< Spherical Camera
  YPRCamera yprcamera;       ///< Yaw-Pitch-Roll Camera
  YPRCamera yprObjPos;       ///< Yaw-Pitch-Roll Camera for ship
  int CameraNumber; ///< Camera number 1 = spherical, 2 = yaw-pitch-roll.
  SphericalCamera
      LtPos[10]; ///< Spherical "Camera" to control position of the light.

  Material mat; ///< Material of the current object.
  Light lt[10]; ///< Light object.

  Axes coords;         ///< Axes Object
  Models lightobj;     ///< Used for sphere at light source.
  ObjModel objmodel;   ///< Object wrapper for Wavefront obj file data.
  GLuint CubeMapTexId; ///< Cube Map Texture ID.
  Models CMSphere;     ///< Sphere Object for Cube Map

  float vecscale;        ///< The scale of the normal vectors.
  GLboolean drawNormals; ///< Boolean for normals being drawn.

  glm::mat4 projection; ///< Projection Matrix

  sf::Image texture; ///< Cube map texture.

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

  GLboolean isSphericalCameraOn();
  void setSphericalCameraOn();
  GLboolean isYPRCameraOn();
  GLboolean isShipCameraOn();
  void setYPRCameraOn();
  void setShipCameraOn();
  void toggleAxes();
  void toggleLights();

  void loadLight(Light Lt);
  void loadMaterial(Material Mat);
  void loadModel();

  void turnLightOn();
  void turnLightOff();
  void turnLightOn(std::string name, int i);
  void turnLightOff(std::string name, int i);
  void turnLightsOn(std::string name, int num);
  void turnLightsOff(std::string name, int num);

  void LoadLights(Light Lt[], std::string name, int num);
  void LoadLight(Light Lt, std::string name, int i);

  SphericalCamera *getLtPos();
  SphericalCamera *getSphericalCamera();
  YPRCamera *getYPRCamera();
  YPRCamera *getYPRObjPos();

  float getModelScaleFactor();
  void setModelScaleFactor(float sf);

  float getModelTextureRatio();
  void setModelTextureRatio(float tr);
  void setBackground(int mode);

  float getModelCameraupscale();
  float getModelCameraviewscale();
  void setModelCameraupscale(float s);
  void setModelCameraviewscale(float s);

  void setDrawNormals(bool b);
  bool getDrawNormals();
  void setNormalScale(float s);
  float getNormalScale();
  void toggleDrawNormals();

  bool getModelCameraReverse();
  void setModelCameraReverse(bool rev);
};

#endif // GRAPHICSENGINE_H_INCLUDED
