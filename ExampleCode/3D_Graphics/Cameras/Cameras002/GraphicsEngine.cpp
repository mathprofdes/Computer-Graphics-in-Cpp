#include "GraphicsEngine.h"

/**
\file GraphicsEngine.cpp
\brief Main graphics driver for the program.

This class extends sf::RenderWindow.

\author    Don Spickler
\version   1.2
\date      1/14/2018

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
      LoadShadersFromFile("VertexShaderBasic3D.glsl", "PassThroughFrag.glsl");

  if (!program) {
    std::cerr << "Could not load Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  // Turn on the shader & get location of transformation matrix.
  glUseProgram(program);
  ProjLoc = glGetUniformLocation(program, "Proj");
  ViewLoc = glGetUniformLocation(program, "View");
  ModelLoc = glGetUniformLocation(program, "Model");

  // Initialize some data.
  mode = GL_FILL;
  CameraNumber = 1;
  drawAxes = GL_TRUE;
  drawManyBoxes = GL_TRUE;
  drawBoxes = GL_TRUE;

  // Set position of spherical camera
  sphcamera.setPosition(30, 30, 20);

  // Enable depth and cull face.
  glEnable(GL_DEPTH_TEST);
  glEnable(GL_CULL_FACE);

  verticalSync = true;
  setVerticalSync(verticalSync);

  // Make it the active window for OpenGL calls, resize to set projection
  // matrix.
  setActive();
  glClearColor(0, 0, 0, 1);

  resize();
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
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  // Set view matrix via current camera.
  glm::mat4 view(1.0);
  if (CameraNumber == 1)
    view = sphcamera.lookAt();
  else if (CameraNumber == 2)
    view = yprcamera.lookAt();

  // Load view matrix to shader.
  glUniformMatrix4fv(ViewLoc, 1, GL_FALSE, glm::value_ptr(view));

  // Set axes scaling.
  glm::mat4 axesscale = glm::scale(glm::mat4(1.0), glm::vec3(10, 10, 10));

  // Load matrix product to shader.
  glUniformMatrix4fv(ModelLoc, 1, GL_FALSE, glm::value_ptr(axesscale));

  if (drawAxes)
    coords.draw();

  if (drawBoxes) {
    if (drawManyBoxes) {
      for (int i = -10; i <= 10; i += 4)
        for (int j = -10; j <= 10; j += 4)
          for (int k = -10; k <= 10; k += 4) {
            // Set translation matrix.
            glm::mat4 model(1.0);
            model = glm::translate(model, glm::vec3(i, j, k));

            // Load model matrix to shader.
            glUniformMatrix4fv(ModelLoc, 1, GL_FALSE, glm::value_ptr(model));
            box.draw();
          }
    } else {
      // Load model matrix to shader.
      glUniformMatrix4fv(ModelLoc, 1, GL_FALSE, glm::value_ptr(glm::mat4(1.0)));
      box.draw();
    }
  }

  sf::RenderWindow::display();
  printOpenGLErrors();
}

/**
\brief Changes the fill and line mode being used.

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

Sets the viewport to the entire screen and recalculates the projection matrix.
*/

void GraphicsEngine::resize() {
  glViewport(0, 0, getSize().x, getSize().y);
  projection = glm::perspective(50.0f * degf, (float)getSize().x / getSize().y,
                                0.01f, 500.0f);

  // Load projection matrix to shader.
  glUniformMatrix4fv(ProjLoc, 1, GL_FALSE, glm::value_ptr(projection));
}

/**
\brief Sets the size of the rendering window.

\param width --- the width in pixels of the new size.

\param height --- the height in pixels of the new size.

*/

void GraphicsEngine::setSize(unsigned int width, unsigned int height) {
  sf::RenderWindow::setSize(sf::Vector2u(width, height));
}

/**
\brief Returns a pointer to the box object.

*/

Cube *GraphicsEngine::getBox() { return &box; }

/**
\brief Returns a pointer to the spherical camera.

*/

SphericalCamera *GraphicsEngine::getSphericalCamera() { return &sphcamera; }

/**
\brief Returns a pointer to the yaw-pitch-roll camera.

*/

YPRCamera *GraphicsEngine::getYPRCamera() { return &yprcamera; }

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

/**
\brief Prints the glm matrix to the console window.  Remember that glm
matrices are column major.

\param m --- the glm matrix to be displayed.

*/

void GraphicsEngine::print_GLM_Matrix(glm::mat4 m) {
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++)
      printf("%7.2f", m[c][r]);

    std::cout << std::endl;
  }
  std::cout << std::endl;
}

/**
\brief Sets the boolean to draw a grid of boxes if true and a single box if
false.

\param b --- Draws a grid of boxes if true and a single box if false.

*/

void GraphicsEngine::setDrawManyBoxes(GLboolean b) { drawManyBoxes = b; }

/**
\brief Sets the boolean to draw any boxes or not.

\param b --- Draws boxes if true and not if false.

*/

void GraphicsEngine::setDrawBoxes(GLboolean b) { drawBoxes = b; }

/**
\brief Returns true if the spherical camera is currently in use.

\return True if the spherical camera is currently in use and false otherwise.

*/

GLboolean GraphicsEngine::isSphericalCameraOn() { return CameraNumber == 1; }

/**
\brief Turns the spherical camera on.

*/

void GraphicsEngine::setSphericalCameraOn() { CameraNumber = 1; }

/**
\brief Returns true if the yaw-pitch-roll camera is currently in use.

\return True if the yaw-pitch-roll camera is currently in use and false
otherwise.

*/

GLboolean GraphicsEngine::isYPRCameraOn() { return CameraNumber == 2; }

/**
\brief Turns the YPR camera on.

*/

void GraphicsEngine::setYPRCameraOn() { CameraNumber = 2; }

/**
\brief Sets the boolean to draw the axes or not.

\param b --- Draws the axes if true and not if false.

*/

void GraphicsEngine::setDrawAxes(GLboolean b) { drawAxes = b; }
