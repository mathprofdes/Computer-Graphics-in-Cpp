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

#include "LoadShaders.h"
#include "SupportFunctions.h"

#define BUFFER_OFFSET(x) ((const void *)(x))

using namespace std;

/**
    \file GraphicsEngine.h
    \brief Header file for GraphicsEngine.cpp

    \author    Don Spickler
    \version   1.2
    \date      12/21/2017 - 11/12/2020

*/

/**
    \struct VertexData

    \brief Convenience structure for points and colors.

    The VertexData struct holds color and vertex data for a single point.

*/

struct VertexData {
  GLfloat color[3];    ///< 3-D color array for (r, g, b) colors.
  GLfloat position[4]; ///< 4-D position array for (x, y, z, w) coordinates.
};

/**
    \class GraphicsEngine

    \brief The GraphicsEngine class is an extension of sf::RenderWindow which
    handles all of the graphics rendering in the program.

*/

class GraphicsEngine : public sf::RenderWindow {
private:
  // Program Data
  GLuint NumVertices; ///< Number of Vertices
  GLenum mode;        ///< Mode, either line or fill.
  bool verticalSync;  ///< Vertical synchronization is on or off.

  // Position indexes for shader streams
  GLint vPosition; ///< Vertex data position, for the shader.
  GLint vColor;    ///< Color data position, for the shader.

  // Arrays to hold buffer "addresses"
  GLuint VAO;    ///< Array of Vertex Array Object addresses.
  GLuint Buffer; ///< Array of Buffer addresses.

  // Tess values
  GLint InnerDivisions; ///< The number of inner divisions for the shader.
  GLint OuterDivisions; ///< The number of outer divisions for the shader.
  GLint maxDiv; ///< The maximum number of divisions determined by the graphics
                ///< card.

  // Shader program
  GLuint program; ///< The shader program address.

public:
  GraphicsEngine(string title = "OpenGL Window", GLint MajorVer = 3,
                 GLint MinorVer = 3, int width = 600, int height = 600);
  ~GraphicsEngine();

  void init();
  void display();
  void changeMode();
  void setVerticalSync(bool);
  void toggleVerticalSync();
  void screenshot();
  void resize();
  void setSize(unsigned int, unsigned int);

  void ChangeInnerDivisions(int n);
  void ChangeOuterDivisions(int n);

  void printOpenGLErrors();
};

#endif // GRAPHICSENGINE_H_INCLUDED
