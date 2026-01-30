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
#include <stdio.h>
#include <string>

#include "Box.h"
#include "LoadShaders.h"
#include "Polygon.h"
#include "SupportFunctions.h"
#include "TextRendererTTF.h"

/**
\file GraphicsEngine.h
\brief Header file for GraphicsEngine.cpp

\author    Don Spickler
\version   1.2
\date      1/12/2018

*/

/**
\class GraphicsEngine

\brief The GraphicsEngine class is an extension of sf::RenderWindow which
handles all of the graphics rendering in the program.

*/

class GraphicsEngine : public sf::RenderWindow {
private:
  GLenum mode;          ///< Mode, either point, line or fill.
  bool verticalSync;    ///< Vertical synchronization is on or off.
  Box box;              ///< Simple box object.
  Polygon circle;       ///< Simple polygon object.
  TextRendererTTF text; ///< TextRendererTTF object for graphical text display.
  GLuint program;       ///< Shader program ID
  std::string fpsDisplay; ///< The frames per second display string.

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
  void setFPSDisplay(std::string fpsStr);
  void setSize(unsigned int, unsigned int);
};

#endif // GRAPHICSENGINE_H_INCLUDED
