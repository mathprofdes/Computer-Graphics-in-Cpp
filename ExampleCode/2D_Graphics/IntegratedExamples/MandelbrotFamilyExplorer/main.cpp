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
\mainpage z = z^n + c Explorer

\tableofcontents

\section intro Introduction

This example is an extension of some of the 2-D shader examples for the course.
It graphs the Mandelbrot Set and other sets in the same family, z^n+c for n = 2,
3, 4, ..., 10.  There are many user interface options that allow for color
scheme changes and set parameter changes.

<IMG SRC="OutputImages/ScreenShot2.png">

\subsection options User Options

\subsubsection keyoptions Keyboard Options

- Escape + Alt:  Ends the program.
- D: Toggles the precision between single and double.
- S: Toggles the smooth graphing.
- F10: Saves a screen shot of the graphics window to a png file.
        In addition it saves a text file containing the parameter settings for
the image.
- F11: Saves a screen shot of the graphics window to a jpg file.
        In addition it saves a text file containing the parameter settings for
the image.
- Ctrl+F12: Resets the fractal to the starting fractal.
- I Key is Down: Iteration mode
    - 0: Sets bailout iteration to 50.
    - 1: Sets bailout iteration to 100.
    - 2: Sets bailout iteration to 250.
    - 3: Sets bailout iteration to 500.
    - 4: Sets bailout iteration to 1000.
    - 5: Sets bailout iteration to 2500.
    - 6: Sets bailout iteration to 5000.
    - 7: Sets bailout iteration to 7500.
    - 8: Sets bailout iteration to 10000.
    - 9: Sets bailout iteration to 20000.
- B Key is Down: Boarder mode
    - 0: Sets border percentage to 0%.
    - 1: Sets border percentage to 10%.
    - 2: Sets border percentage to 20%.
    - 3: Sets border percentage to 30%.
    - 4: Sets border percentage to 40%.
    - 5: Sets border percentage to 50%.
    - 6: Sets border percentage to 60%.
    - 7: Sets border percentage to 70%.
    - 8: Sets border percentage to 80%.
    - 9: Sets border percentage to 90%.
- E Key is Down: Exponent mode, the exponent for z^n+c.
    - 0: Sets exponent to 10.
    - 1: Sets exponent to 2.
    - 2: Sets exponent to 2.
    - 3: Sets exponent to 3.
    - 4: Sets exponent to 4.
    - 5: Sets exponent to 5.
    - 6: Sets exponent to 6.
    - 7: Sets exponent to 7.
    - 8: Sets exponent to 8.
    - 9: Sets exponent to 9.
- O Key is Down: Iteration Offset mode
    - 0: Sets the offset to 0.
    - 1: Sets the offset to 10.
    - 2: Sets the offset to 20.
    - 3: Sets the offset to 30.
    - 4: Sets the offset to 40.
    - 5: Sets the offset to 50.
    - 6: Sets the offset to 60.
    - 7: Sets the offset to 70.
    - 8: Sets the offset to 80.
    - 9: Sets the offset to 90.
- R Key is Down: Color palette scaling mode
    - 1: Sets the palette scale to 0.1.
    - 2: Sets the palette scale to 0.25.
    - 3: Sets the palette scale to 0.5.
    - 4: Sets the palette scale to 0.75.
    - 5: Sets the palette scale to 1.
    - 6: Sets the palette scale to 2.5.
    - 7: Sets the palette scale to 5.
    - 8: Sets the palette scale to 10.
    - 9: Sets the palette scale to 25.
- T Key is Down: Color palette selection mode
    - 1: Sets the palette to a single color fade in and fade out.  The color can
be altered by the user using the keyboard interface.
    - 2: Sets the palette to alternating color to black and the color is faded
in and out in the sequence.  The color can be altered by the user using the
keyboard interface.
    - 3: Sets the palette to a repeating ROYGBIV scheme.
    - 4: Sets the palette to a repeating RGB scheme.
    - 5: Sets the palette to a repeating KROYGBIV scheme with K = black.
    - 6: Sets the palette to a repeating RGB scheme with K = black.
    - 7: Sets the palette to a repeating KRKGKBKW scheme with K = black and W =
white.
    - 8: Sets the palette to a repeating KRYGCBPW scheme.
    - 9: Sets the palette to a repeating 10 random color scheme.
    - 0: Sets the palette to a repeating random color scheme with between 5 and
25 colors.

\subsubsection keyarrowoptions Keyboard + Arrow Key Options

- Arrow keys alone
    - Left: Moves the image to the left.
    - Right: Moves the image to the right.
    - Up: Moves the image up.
    - Down: Moves the image down.

- I Key is Down: Iteration mode
    - Up: Increases the bailout iteration by 1.
    - Down: Decreases the bailout iteration by 1.

- U Key is Down: Fast iteration mode
    - Up: Increases the bailout iteration by 10.
    - Down: Decreases the bailout iteration by 10.

- Y Key is Down: Very fast iteration mode
    - Up: Increases the bailout iteration by 100.
    - Down: Decreases the bailout iteration by 100.

- B Key is Down: Boarder color mode
    - Up: Increases the boarder color percentage.
    - Down: Decreases the boarder color percentage.

- R Key is Down: Palette scale mode.
    - Up: Increases the palette scale.
    - Down: Decreases the palette scale.

- O Key is Down: Palette offset mode.
    - Up: Increases the palette offset.
    - Down: Decreases the palette offset.

- N Key is Down: Bailout radius mode
    - Up: Increases the bailout radius.
    - Down: Decreases the bailout radius.

- Z Key is Down: Zoom mode
    - Up: Zooms In
    - Down: Zooms Out

- C and R Keys are Down: Color selection for Red
    - Up: Increases component.
    - Down: Decreases component.

- C and G Keys are Down: Color selection for Green
    - Up: Increases component.
    - Down: Decreases component.

- C and B Keys are Down: Color selection for Blue
    - Up: Increases component.
    - Down: Decreases component.


\subsubsection mouseoptions Mouse Options

- Wheel movement zooms the image in and out.
- Z Key is Down: Zoom mode: Click and drag vertically zooms the image in and out
maintaining the current center.
- Q Key is Down: Quick zoom mode: Left click zooms in by a factor of 2 and right
click zooms out by a factor of 2. It will also recenter the image at the click
position.
- Right click alone with recenter the image to the click position.

\note Note that the shader programs "AspectRatioVert.glsl" and
"StrangeFrag.glsl" are expected to be in the same folder as the executable. Your
graphics card must also be able to support OpenGL version 4.0 to run this
program.


---

\subsection copyright Copyright

\author    Don Spickler
\version   1.2
\date      4/7/2019
\copyright 2019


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
\version   1.1
\date      4/7/2019

*/

/**
\brief The Main function, program entry point.

\return Standard EXIT_SUCCESS return on successful run.

The main function, responsible for initializing OpenGL and setting up
the SFML interface for OpenGL.

*/

int main() {
  //  Program setup variables.
  std::string programTitle = "z = z^n+c Explorer";
  GLint MinMajor = 4;
  GLint MinMinor = 0;
  GLint WindowWidth = 800;
  GLint WindowHeight = 600;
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
    if (timesec > 3.0) {
      float fps = framecount / timesec;
      sprintf(titlebar, "%s     FPS: %.2f", programTitle.c_str(), fps);
      ge.setTitle(titlebar);
      time = clock.restart();
      framecount = 0;
    }
  }

  return EXIT_SUCCESS;
}
