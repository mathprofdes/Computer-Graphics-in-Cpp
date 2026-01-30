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
\mainpage The "Hello World" of OpenGL/GLSL using a geometry shader.

\tableofcontents

\section intro Introduction

This program is essentially the Hello World of computer graphics. It simply
displays two colored triangles on the screen.  This version creates three
triangles inside one in the geometry shader and uses altered color values to
keep the triangle smooth.

\subsection options User Options

- Escape:  Ends the program.
- M: Toggles between fill mode and line mode to draw the triangles.
- R: Resets the window size back to 700 X 500.
- F10: Saves a screen shot of the graphics window to a png file.

\note Note that the shader programs "PassThroughVert.glsl", geom.glsl, and
"PassThroughFrag.glsl" are expected to be in the same folder as the executable.
Your graphics card must also be able to support OpenGL version 3.3 to run this
program.


---

\subsection copyright Copyright

\author    Don Spickler
\version   1.2
\date      12/21/2017 - 12/28/2020
\copyright 2020


---

\subsection license License

GNU Public License

This software is provided as-is, without warranty of ANY KIND, either expressed
or implied, including but not limited to the implied warranties of merchant
ability and/or fitness for a particular purpose. The authors shall NOT be held
liable for ANY damage to you, your computer, or to anyone or anything else, that
may result from its use, or misuse. All trademarks and other registered names
contained in this package are the property of their respective owners.  USE OF
THIS SOFTWARE INDICATES THAT YOU AGREE TO THE ABOVE CONDITIONS.

*/

/**
\file main.cpp
\brief Hello World program for graphics with FPS calculations.

This is the main program that displays two colored triangles on the screen.

\author    Don Spickler
\version   1.2
\date      12/21/2017 - 12/28/2020

*/

/**
\brief The function handles the keyboard input from the user.

\param key --- The SFML key code for the key pressed.
\param ge --- graphics engine object reference.

\remark

- M: Toggles between fill mode and line mode to draw the triangles.
- R: Resets the window size to 700 X 500.
- F10: Saves a screen shot of the graphics window to a png file.

*/

void keyPressed(int key, GraphicsEngine &ge) {
  switch (key) {
  // If the M key is pressed toggle the display mode between Fill and Line.
  case sf::Keyboard::M:
    ge.changeMode();
    break;

  case sf::Keyboard::V:
    ge.toggleVerticalSync();
    break;

  // F10 takes a screnshot.
  case sf::Keyboard::F10:
    ge.screenshot();
    break;

  case sf::Keyboard::R:
    ge.setSize(700, 500);
    break;

  default:
    break;
  }
}

/**
\brief The Main function, program entry point.

\return Standard EXIT_SUCCESS return on successful run.

This is the main function, responsible for initializing OPenGL and setting up
the SFML interface for OpenGL.
*/

int main() {
  //  Program setup variables.
  string programTitle = "Hello World with a Geometry Shader";
  GLint MinMajor = 3;
  GLint MinMinor = 3;
  GLint WindowWidth = 700;
  GLint WindowHeight = 500;
  bool DisplayInfo = true;

  //  Other variables
  char fpstitle[1000];
  long framecount = 0;
  long totalframecount = 0;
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

  //  Set SFML clocks for FPS calculations.
  sf::Clock clock;
  sf::Clock totalclock;
  sf::Time time = clock.restart();
  time = totalclock.restart();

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
    }

    //  Increment frame counts
    framecount++;
    totalframecount++;

    //  Get Elapsed Time
    float timesec = clock.getElapsedTime().asSeconds();

    //  If another second has elapsed, display the FPS and total FPS.
    if (timesec > 1.0) {
      float fps = framecount / timesec;
      sprintf(fpstitle, "%s%s%f", programTitle.c_str(), " - ", fps);
      ge.setTitle(fpstitle);
      time = clock.restart();
      framecount = 0;
    }
  }

  return EXIT_SUCCESS;
}
