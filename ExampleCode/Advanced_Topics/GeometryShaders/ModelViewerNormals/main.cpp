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
#include <string>

#include "GraphicsEngine.h"
#include "UI.h"

/**
\mainpage Wavefront OBJ File Viewer with Normal Vector Viewing

\tableofcontents

\section intro Introduction

This program is for loading and viewing Wavefront obj files that store
triangulated models.  The program incorporates file loading dialogs to
load the obj files, background color selection, starfield back ground,
axes, three types of cameras, and multiple light sources.

This version incorporates the viewing of normal vectors.  Note that the
normal vector viewing shaders (vertex, geometry, and fragment) are exactly
the same as in the normal vector example in the geometry shader examples.
The only additions to the viewer code were in the drawing to invoke the
normal shader pipeline and in the user interface options.

\subsection options User Options

- M: Toggles between fill mode and line mode to draw the triangles.
- F10: Saves a screen shot of the graphics window to a png file.
- F11 or S: Turns on the spherical camera.
- F12 or Y: Turns on the yaw-pitch-roll camera.
- I: Turns on the ship camera.
- R: Reverses the ship camera.
- A: Toggles the graphing of the axes.
- L: Toggles the graphing of the light spheres.
- N: Toggles drawing the normals.
- O: Opens a file open dialog box that allows the loading of a model.
- 0: Sets the background to the starfield.
- 1: Sets the background to black.
- 2: Sets the background to white.
- 3: Opens a color selection dialog for the user to select a background color.

If the spherical camera is currently selected,

If no modifier keys are pressed:

- Left: Increases the camera's theta value.
- Right: Decreases the camera's theta value.
- Up: Increases the camera's psi value.
- Down: Decreases the camera's psi value.

If the control or Z key is down:

- Up: Decreases the camera's radius.
- Down: Increases the camera's radius.

If the yaw-pitch-roll camera is currently selected,

If no modifier keys are pressed:

- Left: Increases the yaw.
- Right: Decreases the yaw.
- Up: Increases the pitch.
- Down: Decreases the pitch.

If the control or Z key is down:

- Left: Increases the roll.
- Right: Decreases the roll.
- Up: Moves the camera forward.
- Down: Moves the camera backward.

If the shift or S key is down:

- Left: Moves the camera left.
- Right: Moves the camera right.
- Up: Moves the camera up.
- Down: Moves the camera down.

If the ship camera is currently selected,

- Left: Moves the camera down the model.
- Right: Moves the camera up the model.
- Up: Increases the camera's height above the model.
- Down: Decreases the camera's height above the model.

If the Alt or X key is down then the arrow keys control the light,

If no modifier keys are pressed:

- Left: Increases the light's theta value.
- Right: Decreases the light's theta value.
- Up: Increases the light's psi value.
- Down: Decreases the light's psi value.

If the control or Z key is down:

- Up: Decreases the light's radius.
- Down: Increases the light's radius.

If the spherical camera is currently selected, a click and drag with the left
mouse button will alter the theta and psi angles of the spherical camera to give
the impression of the mouse grabbing and moving the coordinate system.  If the
control key is down the click and drag will zoom in and out of the origin.

If the W key is down:

- Up: Increases the length of the normals.
- Down: Decreases the length of the normals.


If the Q key is down:

If no modifier keys are pressed:

- Left: Increases the yaw.
- Right: Decreases the yaw.
- Up: Increases the pitch.
- Down: Decreases the pitch.

If the control or Z key is down:

- Left: Increases the roll.
- Right: Decreases the roll.
- Up: Moves the camera forward.
- Down: Moves the camera backward.

If the shift or S key is down:

- Left: Moves the camera left.
- Right: Moves the camera right.
- Up: Moves the camera up.
- Down: Moves the camera down.

If the alt or X key is down:

- Left: Decreases the texture ratio.
- Right: Increases the texture ratio.
- Up: Increases the model scale factor.
- Down: Decreases the model scale factor.


\note Your graphics card must also be able to support OpenGL version 3.3 to run
this program.


---

\subsection copyright Copyright

\author    Don Spickler
\version   1.4
\date      12/31/2020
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
\brief Main driver for the program.

This is the main program driver that sets up the graphics engine and links it to
the user interface processor.

\author    Don Spickler
\version   1.2
\date      12/22/2017

*/

/**
\brief The Main function, program entry point.

\return Standard EXIT_SUCCESS return on successful run.

The main function, responsible for initializing OpenGL and setting up
the SFML interface for OpenGL.

*/

int main() {
  //  Program setup variables.
  std::string programTitle = "Wavefront OBJ File Viewer";
  GLint MinMajor = 3;
  GLint MinMinor = 3;
  GLint WindowWidth = 1000;
  GLint WindowHeight = 800;
  bool DisplayInfo = true;

  //  Other variables
  GLint major;
  GLint minor;
  sf::Clock clock;
  sf::Time time = clock.restart();
  long framecount = 0;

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
    std::cerr << "\nUnable to initialize GLEW ... exiting. \n";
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
    std::cerr << "\nGraphics card OpenGL version is " << major << "." << minor
              << std::endl;
    std::cerr << "Program required OpenGL version is " << MinMajor << "."
              << MinMinor << std::endl;
    std::cerr << "Exiting\n";
    exit(EXIT_FAILURE);
  }

  //  Output OpenGL version to the console window.
  if (DisplayInfo) {
    std::cout << "\n";
    std::cout << "Version  = " << glGetString(GL_VERSION) << "\n";
    std::cout << "Major    = " << major << "\n";
    std::cout << "Minor    = " << minor << "\n";
    std::cout << "Vendor   = " << glGetString(GL_VENDOR) << "\n";
    std::cout << "Renderer = " << glGetString(GL_RENDERER) << "\n";
    std::cout << "\n";
  }
  //  Close setup window and context.
  window.close();

  //  Create graphics engine.
  GraphicsEngine ge(programTitle, major, minor, WindowWidth, WindowHeight);
  UI ui(&ge);

  // Start the Game/GUI loop
  while (ge.isOpen()) {
    // Call the display function to do the OpenGL rendering.
    ge.display();

    // Process any events.
    ui.processEvents();

    //  Increment frame counts
    framecount++;

    //  Get Elapsed Time
    float timesec = clock.getElapsedTime().asSeconds();
    char titlebar[1000];

    //  If another second has elapsed, display the FPS and total FPS.
    if (timesec > 1.0) {
      float fps = framecount / timesec;
      sprintf(titlebar, "%s     FPS: %.2f", programTitle.c_str(), fps);
      ge.setTitle(titlebar);
      time = clock.restart();
      framecount = 0;
    }
  }

  return EXIT_SUCCESS;
}
