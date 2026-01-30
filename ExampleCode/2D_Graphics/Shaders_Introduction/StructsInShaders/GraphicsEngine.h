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

#include "Box.h"
#include "LoadShaders.h"
#include "SupportFunctions.h"

/**
\file GraphicsEngine.h
\brief Header file for GraphicsEngine.cpp

\author    Don Spickler
\version   1.2
\date      1/11/2018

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
  Box *box;          ///< Array of box objects.

  GLuint projLoc; ///< Location of the projection matrix in the shader program.
  GLuint rotateLoc; ///< Location of the rotation matrix in the shader program.
  GLuint scaleLoc;  ///< Location of the scaling matrix in the shader program.
  GLuint translateLoc; ///< Location of the translation matrix in the shader
                       ///< program.

  GLuint passLoc;  ///< Location of the pass variable in the shader program.
  GLuint colorLoc; ///< Location of the constant color in the shader program.

  GLfloat ScreenBounds[4]; ///< Bounds of the screen.
  GLuint program;          ///< Shader program ID

  GLfloat rotateAng;  ///< Rotation angle
  glm::vec3 scaleVec; ///< Scaling vector (x, y, z)
  glm::vec3 transVec; ///< Translation vector (x, y, z)
  GLint pass; ///< Pass value determines if fragment shader will be pass through
              ///< or constant.
  glm::vec4 colorVec; ///< Color vector for the constant color, if used.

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
  Box *getBox(int i);
  void printOpenGLErrors();
  void setMatrices();
  void print_GLM_Matrix(glm::mat4 m);
};

#endif // GRAPHICSENGINE_H_INCLUDED
