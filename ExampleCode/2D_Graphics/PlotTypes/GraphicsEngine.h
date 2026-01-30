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
#include <math.h>
#include <stdio.h>
#include <string>

#include "LoadShaders.h"
#include "PointSet.h"
#include "SupportFunctions.h"

/**
\file GraphicsEngine.h
\brief Header file for GraphicsEngine.cpp

\author    Don Spickler
\version   1.2
\date      1/4/2018

*/

/**
\class GraphicsEngine

\brief The GraphicsEngine class is an extension of sf::RenderWindow which
handles all of the graphics rendering in the program.

*/

class GraphicsEngine : public sf::RenderWindow {
private:
  GLenum mode;             ///< Mode, either point, line or fill.
  bool verticalSync;       ///< Vertical synchronization is on or off.
  PointSet ptSet1;         ///< Point Set #1
  PointSet ptSet2;         ///< Point Set #2
  GLint PointSetSelection; ///< Which point set is being viewed.
  GLint PlotStyle;         ///< Which plot style is being viewed.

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
  void setPointSet(GLint ps);
  void setPlotStyle(GLint ps);
  void adjustPointSize(GLint ps);
  void adjustLineWidth(GLint lw);
  void printInformation();
  void printOpenGLErrors();
};

#endif // GRAPHICSENGINE_H_INCLUDED
