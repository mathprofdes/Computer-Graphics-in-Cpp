#ifndef GRAPHICSENGINE_H_INCLUDED
#define GRAPHICSENGINE_H_INCLUDED

#ifdef __APPLE__
#include <OpenGL/gl3.h>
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

#include "SupportFunctions.h"

/**
\file GraphicsEngine.h
\brief Header file for GraphicsEngine.cpp

\author    Don Spickler
\version   1.2
\date      1/12/2018

*/

/**
\class complex

\brief Structure that defines a single complex number.

*/

struct complex {
  double r;
  double i;
};

/**
\class GraphicsEngine

\brief The GraphicsEngine class is an extension of sf::RenderWindow which
handles all of the graphics rendering in the program.

*/

class GraphicsEngine : public sf::RenderWindow {
private:
  bool verticalSync; ///< Vertical synchronization is on or off.
  complex c;         ///< The complex c value that defines the Julia set.

public:
  GraphicsEngine(std::string title = "OpenGL Window", GLint MajorVer = 3,
                 GLint MinorVer = 3, int width = 600, int height = 600);
  ~GraphicsEngine();

  void display();
  void screenshot();
  void setVerticalSync(bool);
  void toggleVerticalSync();
  void resize();
  void setC(complex cv);
  void setSize(unsigned int, unsigned int);
};

#endif // GRAPHICSENGINE_H_INCLUDED
