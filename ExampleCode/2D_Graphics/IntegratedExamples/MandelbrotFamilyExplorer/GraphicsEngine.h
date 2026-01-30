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

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <iostream>
#include <stdio.h>
#include <string>

#include "Box.h"
#include "LoadShaders.h"
#include "SupportFunctions.h"

/**
    \file GraphicsEngine.h
    \brief Header file for GraphicsEngine.cpp

    \author    Don Spickler
    \version   1.2
    \date      3/3/2019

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
  Box box; ///< Box object to simply fill the screen so that fragments are
           ///< generated for the entire screen.

  GLuint projLoc; ///< Location of the projection matrix in the shader program.
  GLfloat ScreenBounds[4]; ///< Bounds of the screen.
  GLuint program;          ///< Shader program ID

  glm::dvec2 center; ///< Center point of the viewing area
  double scale;      ///< Scale of the image, for zooming.
  bool doublePrec;   ///< Flag for single or double precision arithmetic.
  bool smooth;       ///< Flag to use a smoothing algorithm or not.

  int exponent; ///< Exponent n in the z^n+c calculation, represents the member
                ///< of the family.
  int maxiter;  ///< Maximum iteration to use for bailout.

  double minScale; ///< Minimum scale factor allowed.
  int maxMaxiter;  ///< Maximum value for the largest possible maximum iteration
  float boarderPer; ///< The percentage of the iteration range to use for the
                    ///< border.
  float BailoutRad; ///< The bailout radius to use to determine escape.
  float iterationScale;  ///< Scaling factor for the iteration, controls the
                         ///< speed in which the pattern repeats.
  float iterationOffset; ///< Offset for the iteration range, controls the
                         ///< starting point of the pattern.

  int colorScheme;      ///< The number of the color scheme style.
  glm::vec4 solidColor; ///< The solid color used in several color schemes.

public:
  GraphicsEngine(std::string title = "OpenGL Window", GLint MajorVer = 4,
                 GLint MinorVer = 0, int width = 600, int height = 600);
  ~GraphicsEngine();

  void display();
  void changeMode();
  void setVerticalSync(bool);
  void toggleVerticalSync();
  void screenshot();
  void screenshot(std::string ext);
  void resize();
  void setSize(unsigned int, unsigned int);

  void saveFractalInformation(std::string);

  void addToCenter(double x, double y);
  void setCenterBySC(double x, double y);
  void multScaleFactor(double f);
  void setScaleFactor(double f);
  void setExponent(int e);
  void setMaximumIteration(int iter);
  int getMaximumIteration();
  void togglePrecision();
  void toggleSmooth();
  void resetFractal();

  void addToBorderFactor(float a);
  void setBorderFactor(float a);

  void setBailoutRadius(float rad);
  void addToBailoutRadius(float rad);
  void multBailoutRadius(float rad);
  float getBailoutRadius();

  void setBorderColor();
  void setSetColor();

  void setIterationScale(float iterscale);
  void multIterationScale(float mult);

  void setIterationOffset(float offset);
  void addIterationOffset(float addOffset);

  void setColorScheme(int num);
  int getColorScheme();
  void loadColorScheme(int colorScheme);

  void setSolidColor(float r, float g, float b, float a);
  void setSolidColor(glm::vec4 col);
  glm::vec4 getSolidColor();

  Box *getBox();
  void printOpenGLErrors();
  void setProjectionMatrix();
  void print_GLM_Matrix(glm::mat4 m);

  GLfloat *getScreenBounds();
};

#endif // GRAPHICSENGINE_H_INCLUDED
