#include "GraphicsEngine.h"

/**
\file GraphicsEngine.cpp
\brief Main graphics driver for the program.

This class extends sf::RenderWindow.

\author    Don Spickler
\version   1.2
\date      1/8/2018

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
  passprogram =
      LoadShadersFromFile("PassThroughVert.glsl", "PassThroughFrag.glsl");

  if (!passprogram) {
    std::cerr << "Could not load Pass Through Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  solidprogram =
      LoadShadersFromFile("PassThroughVert.glsl", "ConstantColorFrag.glsl");

  if (!solidprogram) {
    std::cerr << "Could not load Constant Color Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  glUseProgram(solidprogram);
  colorLoc = glGetUniformLocation(solidprogram, "ConstantColor");
  SetCircleColor(0, 0, 1, 1);

  mode = GL_FILL;
  verticalSync = true;
  setVerticalSync(verticalSync);

  circle.setRadius(0.25);
  circle.setSides(100);
  circle.setCenter(0.3, 0.5);

  box.setCenter(-0.3, -0.3);

  // Make it the active window for OpenGL calls
  setActive();
  glClearColor(0, 0, 0, 1);
}

/**
\brief Destructor

Currently empty, no allocated memory to clear.

*/

GraphicsEngine::~GraphicsEngine() {}

/**
\brief The function responsible for drawing to the OpenGL frame buffer.

This function clears the screen and calls the draw functions of the box and
circle.

*/

void GraphicsEngine::display() {
  // Clear the screen (Frame Buffer)
  glClear(GL_COLOR_BUFFER_BIT);

  // Draw the objects.
  glUseProgram(solidprogram);
  circle.draw();

  glUseProgram(passprogram);
  box.draw();

  sf::RenderWindow::display();
  printOpenGLErrors();
}

/**
\brief Sets the color of the circle.

\param r --- Red component of the circle color.
\param g --- Green component of the circle color.
\param b --- Blue component of the circle color.
\param a --- Alpha component of the circle color.

*/

void GraphicsEngine::SetCircleColor(GLfloat r, GLfloat g, GLfloat b,
                                    GLfloat a) {
  glUseProgram(solidprogram);
  circlecolor[0] = r;
  circlecolor[1] = g;
  circlecolor[2] = b;
  circlecolor[3] = a;
  glUniform4fv(colorLoc, 1, circlecolor);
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
\brief Returns a pointer to the box object.

*/

Box *GraphicsEngine::getBox() { return &box; }

/**
\brief Returns a pointer to the circle object.

*/

Polygon *GraphicsEngine::getCircle() { return &circle; }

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
