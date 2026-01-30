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

#define GLM_FORCE_SWIZZLE
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "LoadShaders.h"
#include "SupportFunctions.h"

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
  bool verticalSync; ///< Vertical synchronization is on or off.
  int degcount; ///< Counter that is updated on each screen display, changes the
                ///< Julia set defining point.
  GLuint program;     ///< ID of the shader program.
  GLuint vao;         ///< ID of the vertex array object.
  GLuint buf;         ///< ID of the vertex array.
  GLuint eboptr;      ///< ID of the indexing array.
  GLuint numvertices; ///< Number of vertices in the image.
  glm::vec2 c;        ///< The c value that defines the Julia set.

  void LoadDataToGraphicsCard();

public:
  GraphicsEngine(std::string title = "OpenGL Window", GLint MajorVer = 3,
                 GLint MinorVer = 3, int width = 600, int height = 600);
  ~GraphicsEngine();

  void display();
  void screenshot();
  void setVerticalSync(bool);
  void toggleVerticalSync();
  void resize();
  void setSize(unsigned int, unsigned int);
};

#endif // GRAPHICSENGINE_H_INCLUDED
