#include "GraphicsEngine.h"

/**
\file GraphicsEngine.cpp
\brief Main graphics driver for the program.

This class extends sf::RenderWindow.

\author    Don Spickler
\version   1.2
\date      1/30/2018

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
  program = LoadShadersFromFile("VertexShaderBasicTexture.glsl",
                                "SimpleTexture.glsl");

  if (!program) {
    std::cerr << "Could not load Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  // Turn on the shader & get location of transformation matrix.
  glUseProgram(program);
  PVMLoc = glGetUniformLocation(program, "PVM");
  useTextureLoc = glGetUniformLocation(program, "useTexture");
  texTransLoc = glGetUniformLocation(program, "textrans");

  sphere.resetArraySize(30, 30);
  pot.LoadDataToGraphicsCard();

  // Initialize some data.
  mode = GL_FILL;
  CameraNumber = 1;
  drawAxes = GL_TRUE;

  // Set position of spherical camera
  sphcamera.setPosition(30, 30, 20);

  glEnable(GL_DEPTH_TEST);
  verticalSync = true;
  setVerticalSync(verticalSync);

  model = glm::scale(glm::mat4(1.0), glm::vec3(10, 10, 10));

  //  Model matrix experiments
  //    model = glm::rotate(model, 90*degf, glm::vec3(1, 0, 0));
  //    model = glm::translate(model, glm::vec3(0.2, 0.5, 0.3));
  //    model = glm::rotate(model, 45*degf, glm::vec3(0, 1, 0));
  //    model = glm::translate(model, glm::vec3(1, 1, 1));

  textrans = glm::mat4(1.0);

  //  Texture transformation matrix experiments
  // textrans = glm::rotate(textrans, 45*degf, glm::vec3(1, 0, 0));
  //    textrans = glm::translate(textrans, glm::vec3(0.5, 0.25, 0));
  // textrans = glm::scale(textrans, glm::vec3(5, 5, 1));

  sf::Image texture;
  // bool texloaded = texture.loadFromFile("Textures/metal024.bmp");
  bool texloaded = texture.loadFromFile("Textures/Repeat-brick.jpg");
  // bool texloaded = texture.loadFromFile("Textures/amazaque.bmp");
  // bool texloaded = texture.loadFromFile("Textures/Heron.jpg");

  if (!texloaded) {
    std::cerr << "Could not load texture." << std::endl;
    exit(EXIT_FAILURE);
  }

  GLuint texID;
  glGenTextures(1, &texID);

  //  Link the texture to the shader.
  GLuint tex1_uniform_loc = glGetUniformLocation(program, "tex1");
  glUniform1i(tex1_uniform_loc, 0);

  //  Load the texture into texture memory.
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, texID);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());
  glGenerateMipmap(GL_TEXTURE_2D);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                  GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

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

  glUseProgram(program);

  // Set view matrix via current camera.
  glm::mat4 view(1.0);
  if (CameraNumber == 1)
    view = sphcamera.lookAt();
  else if (CameraNumber == 2)
    view = yprcamera.lookAt();

  // Set axes scaling.
  glm::mat4 axesscale = glm::scale(glm::mat4(1.0), glm::vec3(10, 10, 10));

  // Load matrix product to shader.
  glUniformMatrix4fv(PVMLoc, 1, GL_FALSE,
                     glm::value_ptr(projection * view * axesscale));
  glUniform1i(useTextureLoc, false);

  if (drawAxes)
    coords.draw();

  //*
  static int ang = 0;
  textrans = glm::mat4(1.0);
  textrans = glm::translate(textrans, glm::vec3(0.5, 0.5 + (float)ang / 60, 0));
  // textrans = glm::rotate(textrans, ang*degf, glm::vec3(0, 0, 1));
  // textrans = glm::scale(textrans, glm::vec3(sin((float)ang/60),
  // sin((float)ang/60), 0));
  ang++;
  //*/

  glUniform1i(useTextureLoc, true);
  glUniformMatrix4fv(PVMLoc, 1, GL_FALSE,
                     glm::value_ptr(projection * view * model));
  glUniformMatrix4fv(texTransLoc, 1, GL_FALSE, glm::value_ptr(textrans));

  plane.draw();
  // sphere.draw();
  // pot.draw();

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
matrices are column major. This is for the 3 X 3 matrices.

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
\brief Prints the glm matrix to the console window.  Remember that glm
matrices are column major. This is for the 3 X 3 matrices.

\param m --- the glm matrix to be displayed.

*/

void GraphicsEngine::print_GLM_Matrix(glm::mat3 m) {
  for (int r = 0; r < 3; r++) {
    for (int c = 0; c < 3; c++)
      printf("%7.2f", m[c][r]);

    std::cout << std::endl;
  }
  std::cout << std::endl;
}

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

/**
\brief Toggles the boolean to draw the axes or not.

*/

void GraphicsEngine::toggleDrawAxes() { drawAxes = !drawAxes; }
