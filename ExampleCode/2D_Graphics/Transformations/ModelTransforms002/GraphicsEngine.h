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

#include <iostream>
#include <stdio.h>
#include <string>

#include "Axes2D.h"
#include "Box.h"
#include "LoadShaders.h"
#include "SupportFunctions.h"

/**
\file GraphicsEngine.h
\brief Header file for GraphicsEngine.cpp

\author    Don Spickler
\version   1.3
\date      1/8/2018

*/

/**
\class GraphicsEngine

\brief The GraphicsEngine class is an extension of sf::RenderWindow which
handles all of the graphics rendering in the program.

*/

class GraphicsEngine : public sf::RenderWindow {
private:
  int numBoxes;      ///< Number of boxes to draw on the screen.
  GLenum mode;       ///< Mode, either point, line or fill.
  bool verticalSync; ///< Vertical synchronization is on or off.
  Box box;           ///< Box object.
  Axes2D axes;       ///< Axes

  GLuint matLoc; ///< Location of the projection times model matrix in the
                 ///< shader program.
  GLfloat ScreenBounds[4]; ///< Bounds of the screen.
  GLuint program;          ///< Shader program ID

  glm::mat4 ProjectionMatrix; ///< Projection Matrix
  glm::mat4 ModelMatrix;      ///< Model Matrix
  glm::mat4 PM;               ///< Projection * Model Matrix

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
  Box *getBox();
  void printOpenGLErrors();
  void setProjectionMatrix();
  void print_GLM_Matrix(glm::mat4 m);
};

#endif // GRAPHICSENGINE_H_INCLUDED
