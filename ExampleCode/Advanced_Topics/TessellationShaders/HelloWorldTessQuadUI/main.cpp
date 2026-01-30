#ifdef __APPLE__
#include <OpenGL/gl3.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

#include <SFML/Graphics.hpp>
#include <SFML/OpenGL.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <string>

#include "GraphicsEngine.h"

using namespace std;

/**
    \mainpage The "Hello World" of OpenGL/GLSL with Tessellation Shaders.

    \tableofcontents

    \section intro Introduction

    This program is essentially the Hello World of computer graphics. It
   displays a single colored quad on the screen which is constructed from two
   triangles. This version uses Tessellation Shaders to subdivide the triangles
   using different inside and outside divisions that are controlled by the user.

    \subsection options User Options

    - Escape:  Ends the program.
    - M: Toggles between fill mode and line mode to draw the triangles.
    - R: Resets the window size back to 700 X 500.
    - F10: Saves a screen shot of the graphics window to a png file.
    - Up Arrow with I pressed increases the inner divisions.
    - Up Arrow with O pressed increases the outer divisions.
    - Down Arrow with I pressed decreases the inner divisions.
    - Down Arrow with O pressed decreases the outer divisions.

    \note Note that the shader programs "PassThroughVert.glsl",
   "TessControl.glsl", "TessEval.glsl",  and "PassThroughFrag.glsl" are expected
    to be in the same folder as the executable.  Your graphics card must also be
   able to support OpenGL version 4.0 to run this program.

    ---

    \subsection copyright Copyright

    \author    Don Spickler
    \version   1.1
    \date      11/11/2020
    \copyright 2020


    ---

    \subsection license License

    GNU Public License

    This software is provided as-is, without warranty of ANY KIND, either
   expressed or implied, including but not limited to the implied warranties of
   merchant ability and/or fitness for a particular purpose. The authors shall
   NOT be held liable for ANY damage to you, your computer, or to anyone or
   anything else, that may result from its use, or misuse. All trademarks and
   other registered names contained in this package are the property of their
   respective owners.  USE OF THIS SOFTWARE INDICATES THAT YOU AGREE TO THE
   ABOVE CONDITIONS.

*/

/**
    \file main.cpp
    \brief Hello World program for graphics.

    This is the main program that displays the quad on the screen.

    \author    Don Spickler
    \version   1.3
    \date      11/11/2020

*/

/**
    \brief The function handles the keyboard input from the user.

    \param key --- The SFML key code for the key pressed.
    \param ge --- graphics engine object reference.

    \remark

    - M: Toggles between fill mode and line mode to draw the triangles.
    - R: Resets the window size to 700 X 500.
    - F10: Saves a screen shot of the graphics window to a jpeg file.

*/

void keyPressed(int key, GraphicsEngine &ge) {
  switch (key) {
  // If the M key is pressed toggle the display mode between Fill and Line.
  case sf::Keyboard::M:
    ge.changeMode();
    break;

  // F10 takes a screnshot.
  case sf::Keyboard::F10:
    ge.screenshot();
    break;

  case sf::Keyboard::R:
    ge.setSize(700, 500);
    break;

  case sf::Keyboard::V:
    ge.toggleVerticalSync();
    break;

  default:
    break;
  }
}

/**
    \brief The function handles the key state processing.

    \param ge --- graphics engine object reference.

    \remark

    - Up Arrow with I pressed increases the inner divisions.
    - Up Arrow with O pressed increases the outer divisions.
    - Down Arrow with I pressed decreases the inner divisions.
    - Down Arrow with O pressed decreases the outer divisions.

*/

void keyDownProcess(GraphicsEngine &ge) {
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::I))
      ge.ChangeInnerDivisions(1);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::O))
      ge.ChangeOuterDivisions(1);
  }

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::I))
      ge.ChangeInnerDivisions(-1);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::O))
      ge.ChangeOuterDivisions(-1);
  }
}

/**
    \brief The Main function, program entry point.

    \return Standard EXIT_SUCCESS return on successful run.

    This is the main function, responsible for initializing OPenGL and setting
   up the SFML interface for OpenGL.
*/

int main() {
  //  Program setup variables.
  string programTitle = "Hello World with Tessellation Shaders";
  GLint MinMajor = 4;
  GLint MinMinor = 0;
  GLint WindowWidth = 700;
  GLint WindowHeight = 500;
  bool DisplayInfo = true;

  //  Other variables
  GLint major;
  GLint minor;

  // Try core context of 10.10 (too advanced) and see what card will resort to.
  // For setting up OpenGL, GLEW, and check versions.
  sf::RenderWindow window(
      sf::VideoMode(WindowWidth, WindowHeight), "OpenGL Setup",
      sf::Style::Default,
      sf::ContextSettings(24, 8, 4, 10, 10, sf::ContextSettings::Core));

  window.setVisible(false);

#ifndef __APPLE__
  // Turn on GLEW for Windows and Linux.
  glewExperimental = true;
  if (glewInit()) {
    cerr << "\nUnable to initialize GLEW ... exiting. \n";
    exit(EXIT_FAILURE);
  }
#endif // __APPLE__

  //  Get major and minor OpenGL version from graphics card.
  glGetIntegerv(GL_MAJOR_VERSION, &major);
  glGetIntegerv(GL_MINOR_VERSION, &minor);

  //  Check card version to minimum required version.
  bool versionOK = true;
  if (major < MinMajor)
    versionOK = false;
  else if (major == MinMajor && minor < MinMinor)
    versionOK = false;

  if (!versionOK) {
    cerr << "\nGraphics card OpenGL version is " << major << "." << minor
         << endl;
    cerr << "Program required OpenGL version is " << MinMajor << "." << MinMinor
         << endl;
    cerr << "Exiting\n";
    exit(EXIT_FAILURE);
  }

  //  Output OpenGL version to the console window.
  if (DisplayInfo) {
    cout << "\n";
    cout << "Version  = " << glGetString(GL_VERSION) << "\n";
    cout << "Major    = " << major << "\n";
    cout << "Minor    = " << minor << "\n";
    cout << "Vendor   = " << glGetString(GL_VENDOR) << "\n";
    cout << "Renderer = " << glGetString(GL_RENDERER) << "\n";
    cout << "\n";
  }
  //  Close setup window and context.
  window.close();

  //  Create graphics engine.
  GraphicsEngine ge(programTitle, major, minor, WindowWidth, WindowHeight);

  int maxVerts;
  glGetIntegerv(GL_MAX_PATCH_VERTICES, &maxVerts);
  cout << "GL_MAX_PATCH_VERTICES = " << maxVerts << "\n";

  int maxDivs;
  glGetIntegerv(GL_MAX_TESS_GEN_LEVEL, &maxDivs);
  cout << "GL_MAX_TESS_GEN_LEVEL = " << maxDivs << "\n";

  // Start the Game/GUI loop
  while (ge.isOpen()) {
    // Call the display function to do the OpenGL rendering.
    ge.display();

    // Process user events
    sf::Event event;
    while (ge.pollEvent(event)) {
      // Close Window or Escape Key Pressed: exit
      if (event.type == sf::Event::Closed ||
          (event.type == sf::Event::KeyPressed &&
           event.key.code == sf::Keyboard::Escape))
        ge.close();

      // Key is pressed.
      if (event.type == sf::Event::KeyPressed)
        keyPressed(event.key.code, ge);

      // Window is resized.
      if (event.type == sf::Event::Resized)
        ge.resize();

      keyDownProcess(ge);
    }
  }

  return EXIT_SUCCESS;
}
