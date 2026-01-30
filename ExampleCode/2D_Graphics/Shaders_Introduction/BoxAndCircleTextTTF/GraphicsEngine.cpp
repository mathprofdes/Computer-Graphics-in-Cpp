#include "GraphicsEngine.h"

/**
\file GraphicsEngine.cpp
\brief Main graphics driver for the program.

This class extends sf::RenderWindow.

\author    Don Spickler
\version   1.2
\date      1/12/2018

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
  program = LoadShadersFromFile("PassThroughVert.glsl", "PassThroughFrag.glsl");

  if (!program) {
    std::cerr << "Could not load Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  mode = GL_FILL;

  circle.setRadius(0.25);
  circle.setSides(100);
  circle.setCenter(0.3, 0.5);

  verticalSync = true;
  setVerticalSync(verticalSync);

  // Make it the active window for OpenGL calls
  setActive();
  glClearColor(0, 0, 0, 1);

  // Turn on the shader.
  glUseProgram(program);

  // Setup the text display.
  text.loadFont("fonts/arial.ttf");
  // text.loadFont("fonts/times.ttf");
  // text.loadFont("fonts/segoesc.ttf");
  text.setFontSize(26);
  text.setColor(1, 1, 1, 1);
  text.setScreenSize(getSize().x, getSize().y);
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

  glUseProgram(program);
  glPolygonMode(GL_FRONT_AND_BACK, mode);

  // Draw the objects.
  circle.draw();
  box.draw();

  text.draw("Box & Circle", 20, 20);
  text.draw(fpsDisplay, getSize().x - text.textWidth(fpsDisplay) - 20, 20);

  sf::RenderWindow::display();
}

/**
\brief Changes the fill, line, and point mode being used.

*/

void GraphicsEngine::changeMode() {
  if (mode == GL_LINE)
    mode = GL_FILL;
  else
    mode = GL_LINE;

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

void GraphicsEngine::resize() {
  text.setScreenSize(getSize().x, getSize().y);
  glViewport(0, 0, getSize().x, getSize().y);
}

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
\brief Sets the fps message to be used by the graphics engine.

\param fpsStr --- the message string.

*/

void GraphicsEngine::setFPSDisplay(std::string fpsStr) { fpsDisplay = fpsStr; }
