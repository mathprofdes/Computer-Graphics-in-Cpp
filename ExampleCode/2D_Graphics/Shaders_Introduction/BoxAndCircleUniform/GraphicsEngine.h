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

#include "Box.h"
#include "LoadShaders.h"
#include "Polygon.h"
#include "SupportFunctions.h"

/**
\file GraphicsEngine.h
\brief Header file for GraphicsEngine.cpp

\author    Don Spickler
\version   1.2
\date      1/8/2018

*/

/**
\class GraphicsEngine

\brief The GraphicsEngine class is an extension of sf::RenderWindow which
handles all of the graphics rendering in the program.

*/

class GraphicsEngine : public sf::RenderWindow {
private:
  GLenum mode;       ///< Mode, either line or fill.
  bool verticalSync; ///< Vertical synchronization is on or off.
  Box box;           ///< Simple box object.
  Polygon circle;    ///< Simple polygon object.

  GLuint passprogram;  ///< ID of the pass-through shader program.
  GLuint solidprogram; ///< ID of the solid color shader program.
  GLuint colorLoc;     ///< Uniform variable location of the color.

  GLfloat circlecolor[4]; ///< Color of circle (r, g, b, a).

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
  Polygon *getCircle();
  void SetCircleColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a);

  void printOpenGLErrors();
};

#endif // GRAPHICSENGINE_H_INCLUDED
