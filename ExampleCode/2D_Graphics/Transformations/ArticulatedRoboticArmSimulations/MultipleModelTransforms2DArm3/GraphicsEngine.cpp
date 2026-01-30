#include "GraphicsEngine.h"

/**
\file GraphicsEngine.cpp
\brief Main graphics driver for the program.

This class extends sf::RenderWindow.

\author    Don Spickler
\version   1.3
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
  // Set the seed of the random number generator to the clock value.
  srand(clock());

  mode = GL_FILL;
  verticalSync = true;
  setVerticalSync(verticalSync);

  program = LoadShadersFromFile("AspectRatioAndTransformVert.glsl",
                                "PassThroughFrag.glsl");

  if (!program) {
    std::cerr << "Could not load Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  // Turn on the shader.
  glUseProgram(program);

  // Find the location of the projection matrix.
  projLoc = glGetUniformLocation(program, "ProjectionMatrix");
  modelLoc = glGetUniformLocation(program, "ModelMatrix");

  setProjectionMatrix();

  //    arm[0].setLength(0.5);
  arm[0].setColor(1, 0, 0);
  //    arm[1].setLength(0.35);
  arm[1].setColor(0, 1, 0);
  //    arm[2].setLength(0.25);
  arm[2].setColor(0, 0, 1);

  for (int i = 0; i < 3; i++)
    rotations[i] = 0;

  scales[0] = 0.5;
  scales[1] = 0.35;
  scales[2] = 0.25;

  // Make it the active window for OpenGL calls
  setActive();
  glClearColor(0, 0, 0, 1);
}

/**
\brief Destructor

Clear memory allocations

*/

GraphicsEngine::~GraphicsEngine() {}

/**
\brief This function adds the given amount to the rotation in the given index.

*/
void GraphicsEngine::addRotations(int i, float val) { rotations[i] += val; }

/**
\brief This function adds the given amount to the scales in the given index.

*/
void GraphicsEngine::addScales(int i, float val) { scales[i] += val; }

/**
\brief The function responsible for drawing to the OpenGL frame buffer.

This function clears the screen and calls the draw functions for each arm
segment.

*/

void GraphicsEngine::display() {
  glClear(GL_COLOR_BUFFER_BIT);

  // This version uses an STL stack structure of glm::mat4 objects in the same
  // way that legacy OpenGL used its transformation stack.  A push multiplies
  // the top of the stack with the incoming transformation and pushes the result
  // onto the stack.
  std::stack<glm::mat4> matrixStack;
  matrixStack.push(glm::mat4(1.0));

  glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(matrixStack.top()));
  axes.draw();

  for (int i = 0; i < 3; i++) {
    // Rotate
    matrixStack.push(glm::rotate(matrixStack.top(), rotations[i] * degf,
                                 glm::vec3(0, 0, 1)));
    // Scale
    matrixStack.push(
        glm::scale(matrixStack.top(), glm::vec3(scales[i], scales[i], 0)));
    // Load transformation.
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE,
                       glm::value_ptr(matrixStack.top()));
    // Draw
    arm[i].draw();
    // Pop last scale matrix.
    matrixStack.pop();
    // Translate to the end of the arm to start the next arm.
    matrixStack.push(
        glm::translate(matrixStack.top(), glm::vec3(scales[i], 0, 0)));
  }

  sf::RenderWindow::display();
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
\brief Handles the resizing events of the window.

*/

void GraphicsEngine::resize() {
  glViewport(0, 0, getSize().x, getSize().y);
  setProjectionMatrix();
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
\brief Calculates the aspect ratio projection matrix for the current screen size
and loads it into the shader.

The later portion of the method calculates the "screen coordinates" and displays
them along with the projection matrix to the console window.

*/

void GraphicsEngine::setProjectionMatrix() {
  glm::mat4 ProjectionMatrix = glm::mat4(1.0);

  if (getSize().x > getSize().y) {
    GLfloat aspratio = (GLfloat)getSize().x / getSize().y;
    ProjectionMatrix = glm::ortho(-aspratio, aspratio, -1.0f, 1.0f);
  } else {
    GLfloat aspratio = (GLfloat)getSize().y / getSize().x;
    ProjectionMatrix = glm::ortho(-1.0f, 1.0f, -aspratio, aspratio);
  }

  glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(ProjectionMatrix));

  glm::mat4 inv = glm::inverse(ProjectionMatrix);
  glm::vec4 preImage = inv * glm::vec4(-1, 0, 0, 1);
  ScreenBounds[0] = preImage.x;
  preImage = inv * glm::vec4(1, 0, 0, 1);
  ScreenBounds[1] = preImage.x;
  preImage = inv * glm::vec4(0, -1, 0, 1);
  ScreenBounds[2] = preImage.y;
  preImage = inv * glm::vec4(0, 1, 0, 1);
  ScreenBounds[3] = preImage.y;

  std::cout << "[" << ScreenBounds[0] << ", " << ScreenBounds[1] << "] X ["
            << ScreenBounds[2] << ", " << ScreenBounds[3] << "]" << std::endl;
  std::cout << std::endl;

  // print_GLM_Matrix(ProjectionMatrix);
}
