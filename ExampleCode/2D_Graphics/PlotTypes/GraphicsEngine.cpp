#include "GraphicsEngine.h"

/**
\file GraphicsEngine.cpp
\brief Main graphics driver for the program.

This class extends sf::RenderWindow.

\author    Don Spickler
\version   1.2
\date      1/4/2018

*/

/**
\brief Constructor

\param title --- Title to be placed in the titlebar of the graphics window.
\param MajorVer --- The OpenGL major version that is requested.
\param MinorVer --- The OpenGL minor version that is requested.
\param width --- The width (in pixels) of the graphics window.
\param height --- The height (in pixels) of the graphics window.

Creates rendering window, loads the shaders, and sets some initial data
settings.

*/

GraphicsEngine::GraphicsEngine(std::string title, GLint MajorVer,
                               GLint MinorVer, int width, int height)
    : sf::RenderWindow(sf::VideoMode(width, height), title, sf::Style::Default,
                       sf::ContextSettings(24, 8, 4, MajorVer, MinorVer,
                                           sf::ContextSettings::Core)) {
  //  Load the shaders
  GLuint program =
      LoadShadersFromFile("PassThroughVert.glsl", "PassThroughFrag.glsl");

  if (!program) {
    std::cerr << "Could not load Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  mode = GL_FILL;
  PointSetSelection = 1;
  PlotStyle = 1;

  verticalSync = true;
  setVerticalSync(verticalSync);

  // Make it the active window for OpenGL calls
  setActive();

  glClearColor(0, 0, 0, 1);

  // Turn on the shader.
  glUseProgram(program);

  GLint ps1size = 20;
  GLfloat rad = 0.9;
  ptSet1.setSize(ps1size);
  for (int i = 0; i < ps1size; i++) {
    ptSet1.setVertex(i, rad * cos(i * 360.0 / ps1size * deg),
                     rad * sin(i * 360.0 / ps1size * deg));
    ptSet1.setColor(i, 1 - (float)(i + 1) / ps1size, (float)(i + 1) / ps1size,
                    0);
  }

  GLint ps2size = 20;
  ptSet2.setSize(ps2size);
  for (int i = 0; i < ps2size; i += 2) {
    ptSet2.setVertex(i, -0.90 + (2.0 * i) / ps2size, 0.5);
    ptSet2.setColor(i, 1.0 - (1.0 * i) / ps2size, (1.0 * i) / ps2size, 0.0);
    ptSet2.setVertex(i + 1, -0.90 + (2.0 * i) / ps2size, -0.5);
    ptSet2.setColor(i + 1, 0.0, 1.0 - (1.0 * i) / ps2size, (1.0 * i) / ps2size);
  }

  /*  Code for OpenGL Anti-aliasing
  glEnable(GL_LINE_SMOOTH);
  glEnable(GL_POINT_SMOOTH);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
  glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
  //*/
}

/**
\brief Destructor

Currently empty, no allocated memory to clear.

*/

GraphicsEngine::~GraphicsEngine() {}

/**
\brief Sets the point set to be viewed.

\param ps --- Point set number.

*/

void GraphicsEngine::setPointSet(GLint ps) { PointSetSelection = ps; }

/**
\brief Sets the plot style

\param ps --- plot style number.

- 1: GL_POINTS
- 2: GL_LINES
- 3: GL_LINE_STRIP
- 4: GL_LINE_LOOP
- 5: GL_TRIANGLES
- 6: GL_TRIANGLE_STRIP
- 7: GL_TRIANGLE_FAN

*/

void GraphicsEngine::setPlotStyle(GLint ps) { PlotStyle = ps; }

/**
\brief Sets the point size of the points.

\param ps --- Point size multiplier.

Makes the new size of the points the old point size plus ps times the
granularity of the point sizes.

newsize = ptsize + ps * ptgran;

*/

void GraphicsEngine::adjustPointSize(GLint ps) {
  GLfloat range[2];
  GLfloat ptsize;
  GLfloat ptgran;
  GLfloat newsize;

  glGetFloatv(GL_POINT_SIZE, &ptsize);
  glGetFloatv(GL_POINT_SIZE_GRANULARITY, &ptgran);
  glGetFloatv(GL_POINT_SIZE_RANGE, range);

  newsize = ptsize + ps * ptgran;

  if (newsize < range[0])
    newsize = range[0];

  if (newsize > range[1])
    newsize = range[1];

  glPointSize(newsize);
}

/**
\brief Sets the line width of the lines.

\param lw --- Line width multiplier.

Makes the new width of the lines the old line width plus ps times the
granularity of the line widths.

newsize = linewd + lw * linegran;

*/

void GraphicsEngine::adjustLineWidth(GLint lw) {
  GLfloat range[2];
  GLfloat linewd;
  GLfloat linegran;
  GLfloat newsize;

  glGetFloatv(GL_LINE_WIDTH, &linewd);
  glGetFloatv(GL_LINE_WIDTH_GRANULARITY, &linegran);
  glGetFloatv(GL_LINE_WIDTH_RANGE, range);

  newsize = linewd + lw * linegran;

  if (newsize < range[0])
    newsize = range[0];

  if (newsize > range[1])
    newsize = range[1];

  glLineWidth(newsize);
}

/**
\brief Prints the current settings for line width, point size, size ranges and
granularities to the console window.

*/

void GraphicsEngine::printInformation() {
  GLfloat info[2];

  std::cout << std::endl;

  glGetFloatv(GL_POINT_SIZE, info);
  std::cout << "GL_POINT_SIZE = " << info[0] << std::endl;

  glGetFloatv(GL_POINT_SIZE_RANGE, info);
  std::cout << "GL_POINT_SIZE_RANGE = " << info[0] << " to " << info[1]
            << std::endl;

  glGetFloatv(GL_POINT_SIZE_GRANULARITY, info);
  std::cout << "GL_POINT_SIZE_GRANULARITY = " << info[0] << std::endl;

  std::cout << std::endl;

  glGetFloatv(GL_LINE_WIDTH, info);
  std::cout << "GL_LINE_WIDTH = " << info[0] << std::endl;

  glGetFloatv(GL_LINE_WIDTH_RANGE, info);
  std::cout << "GL_LINE_WIDTH_RANGE = " << info[0] << " to " << info[1]
            << std::endl;

  glGetFloatv(GL_LINE_WIDTH_GRANULARITY, info);
  std::cout << "GL_LINE_WIDTH_GRANULARITY = " << info[0] << std::endl;

  std::cout << std::endl;
}

/**
\brief The function responsible for drawing to the OpenGL frame buffer.

This function clears the screen and calls the draw functions for the point sets.

*/

void GraphicsEngine::display() {
  // Clear the screen (Frame Buffer)
  glClear(GL_COLOR_BUFFER_BIT);

  // Draw the objects.

  if (PointSetSelection == 1) {
    switch (PlotStyle) {
    case 1:
      ptSet1.draw(GL_POINTS);
      break;

    case 2:
      ptSet1.draw(GL_LINES);
      break;

    case 3:
      ptSet1.draw(GL_LINE_STRIP);
      break;

    case 4:
      ptSet1.draw(GL_LINE_LOOP);
      break;

    case 5:
      ptSet1.draw(GL_TRIANGLES);
      break;

    case 6:
      ptSet1.draw(GL_TRIANGLE_STRIP);
      break;

    case 7:
      ptSet1.draw(GL_TRIANGLE_FAN);
      break;

    default:
      ptSet1.draw();
      break;
    }
  } else {
    switch (PlotStyle) {
    case 1:
      ptSet2.draw(GL_POINTS);
      break;

    case 2:
      ptSet2.draw(GL_LINES);
      break;

    case 3:
      ptSet2.draw(GL_LINE_STRIP);
      break;

    case 4:
      ptSet2.draw(GL_LINE_LOOP);
      break;

    case 5:
      ptSet2.draw(GL_TRIANGLES);
      break;

    case 6:
      ptSet2.draw(GL_TRIANGLE_STRIP);
      break;

    case 7:
      ptSet2.draw(GL_TRIANGLE_FAN);
      break;

    default:
      ptSet2.draw();
      break;
    }
  }

  sf::RenderWindow::display();

  // Force an error as a demo.
  // glPointSize(-1);

  printOpenGLErrors();
}

/**
\brief Changes the fill, line, and point mode being used.

*/

void GraphicsEngine::changeMode() {
  if (mode == GL_FILL)
    mode = GL_LINE;
  else
    mode = GL_FILL;

  glPolygonMode(GL_FRONT_AND_BACK, mode);
}

/**
\brief Saves a screenshot of the current display to a png file.

*/

void GraphicsEngine::screenshot() {
  sf::Vector2u windowSize = getSize();
  sf::Texture texture;
  texture.create(windowSize.x, windowSize.y);
  texture.update(*this);
  sf::Image img = texture.copyToImage();
  img.saveToFile(getScreenShotFilename());
}

/**
\brief Sets the vertical synchronization to the refresh rate if parameter is
true and sets it to maximum if false.

\param vs --- boolean for setting the framerate.
*/
void GraphicsEngine::setVerticalSync(bool vs) {
  if (vs) {
    setVerticalSyncEnabled(true);
    setFramerateLimit(60);
  } else {
    setVerticalSyncEnabled(false);
    setFramerateLimit(0);
  }
}

/**
\brief Toggles the vertical synchronization.
*/
void GraphicsEngine::toggleVerticalSync() {
  verticalSync = !verticalSync;
  setVerticalSync(verticalSync);
}

/**
\brief Handles the resizing events of the window.

*/

void GraphicsEngine::resize() { glViewport(0, 0, getSize().x, getSize().y); }

/**
\brief Sets the size of the rendering window.

\param width --- the width in pixels of the new size.

\param height --- the height in pixels of the new size.

*/

void GraphicsEngine::setSize(unsigned int width, unsigned int height) {
  sf::RenderWindow::setSize(sf::Vector2u(width, height));
  resize();
}

/**
\brief Prints all OpenGL errors to stderr.

*/

void GraphicsEngine::printOpenGLErrors() {
  GLenum errCode;
  const GLubyte *errString;

  while ((errCode = glGetError()) != GL_NO_ERROR) {
    errString = gluErrorString(errCode);
    fprintf(stderr, "OpenGL Error: %s\n", errString);
  }
}
