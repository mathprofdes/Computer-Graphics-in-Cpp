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
\brief Complex modulus,

\param z --- Complex number

Returns the complex modulus of the complex number z.

*/

double cmod(complex z) { return sqrt(z.r * z.r + z.i * z.i); }

/**
\brief Complex addition,

\param z1 --- Complex number
\param z2 --- Complex number

Returns z1 + z2.

*/

complex cadd(complex z1, complex z2) {
  complex z3;
  z3.r = z1.r + z2.r;
  z3.i = z1.i + z2.i;
  return z3;
}

/**
\brief Complex multiplication,

\param z1 --- Complex number
\param z2 --- Complex number

Returns z1 * z2.

*/

complex cmult(complex z1, complex z2) {
  complex z3;
  z3.r = z1.r * z2.r - z1.i * z2.i;
  z3.i = z1.r * z2.i + z1.i * z2.r;
  return z3;
}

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
                       sf::ContextSettings(24, 8, 0, MajorVer, MinorVer,
                                           sf::ContextSettings::Core)) {
  verticalSync = true;
  setVerticalSync(verticalSync);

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
\brief Sets the c value for the Julia Set.

*/

void GraphicsEngine::setC(complex cv) { c = cv; }

/**
\brief The function responsible for drawing to the OpenGL frame buffer.

This function clears the screen and calls the draw functions of the box and
circle.

*/

void GraphicsEngine::display() {
  // Clear the screen (Frame Buffer)
  glClear(GL_COLOR_BUFFER_BIT);

  // Draw the Julia Set.
  GLint curWidth = getSize().x;
  GLint curHeight = getSize().y;

  glViewport(0, 0, curWidth, curHeight);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(-2, 2, -2, 2, 0, 1);

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  for (double i = 0; i <= curWidth; i += 0.99)
    for (double j = 0; j <= curHeight; j += 0.99) {
      complex z;
      double xpos = -2 + 4 * i / (double)curWidth;
      double ypos = 2 - 4 * j / (double)curHeight;
      z.r = xpos;
      z.i = ypos;
      int n = 0;
      while (n < 100 && cmod(z) < 4) {
        z = cadd(cmult(z, z), c);
        n++;
      }

      if (n == 100)
        glColor3f(0.0, 0.0, 0.0);
      else if (n > 25)
        glColor3f(1.0, 1.0, 1.0);
      else
        glColor3f((float)n / 25 * 1.0, 0.0, 0.0);

      glBegin(GL_POINTS);
      glVertex2f(xpos, ypos);
      glEnd();
    }

  sf::RenderWindow::display();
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
