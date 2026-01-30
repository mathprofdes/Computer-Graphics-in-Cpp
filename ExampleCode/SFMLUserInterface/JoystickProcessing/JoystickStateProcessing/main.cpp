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
#include "UI.h"

/**
\mainpage Joystick State Processing

\tableofcontents

\section intro Introduction

In this example we simply track the mouse position output from a move and a
press event. It also updates the box by centering it on the cursor if the click
was a left click. It also incorporates a click and drag feature that will resize
the box.  The program also tracks joystick events in a state processor that is
not dependent on event firing.  Some joystick movement will alter the center of
the box and the dimensions of the box.  Four of the joystick buttons will reset
the center and the dimensions of the box as well as increase and decrease the
dimensions of the box.

The console window will display your graphics card OpenGL version support and
the graphics window will display a multicolored box.  The title bar of the
window will also display the number of frames per second for the last second.
When the mouse is moved the position of the mouse will be displayed on the
console screen.  When a mouse button is pressed or released the position of the
mouse will be displayed on the console screen along with which button was
pressed or released and a note on which action was taken. The position output
will be displayed in both pixel position coordinates and in converted screen
coordinates. It also updates the box by centering it on the cursor if the click
was a left click and adjusting the size of the box on a click and drag.  On a
click and drag the box will be adjusted so that the green corner of the box will
be on the cursor.  The program also tracks joystick states.  Button 0 resizes
the box to the default 1 X 1, button 1 resets the box center to the origin,
button 2 increases both the height and width of the box, and button 3 decreases
both the height and width of the box.  The center of the box is fixed to the x
and y axis positions of the joystick and the u and r axes increase and decrease
the width and height of the box.

\subsection options User Options

\subsubsection keyoptions Keyboard Options

If no modifier keys are pressed:

- Escape:  Ends the program.
- M: Toggles between fill mode and line mode to draw the triangles.
- R: Resets the window size to 700 X 500.
- A: Resets the window size to 600 X 600.
- F10: Saves a screen shot of the graphics window to a png file.
- Left: Moves the box to the left.
- Right: Moves the box to the right.
- Up: Moves the box up.
- Down: Moves the box down.

If the control key is down:

- R: Resets the box size.

If the control or Z10key is down:

- Left: Decreases the width of the box.
- Right: Increases the width of the box.
- Up: Decreases the height of the box.
- Down: Increases the height of the box.

\subsubsection joystickoptions Joystick Options

- Button 0 resizes the box to the default 1 X 1.
- Button 1 resets the box center to the origin.
- Button 2 increases both the height and width of the box.
- Button 3 decreases both the height and width of the box.
- The center of the box is fixed to the x and y axis positions of the joystick.
- The u and v axes increase and decrease the width and height of the box.

\note Note that the shader programs "PassThroughVert.glsl" and
"PassThroughFrag.glsl" are expected to be in the same folder as the executable.
Your graphics card must also be able to support OpenGL version 3.3 to run this
program.


---

\subsection copyright Copyright

\author    Don Spickler
\version   1.2
\date      1/3/2018
\copyright 2018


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
  std::string programTitle = "Joystick State Processing";
  GLint MinMajor = 3;
  GLint MinMinor = 3;
  GLint WindowWidth = 700;
  GLint WindowHeight = 500;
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
