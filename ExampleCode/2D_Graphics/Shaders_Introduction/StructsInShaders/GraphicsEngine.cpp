#include "GraphicsEngine.h"

/**
\file GraphicsEngine.cpp
\brief Main graphics driver for the program.

This class extends sf::RenderWindow.

\author    Don Spickler
\version   1.2
\date      1/11/2018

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
  // Set the seed for the random number generator.
  srand(clock());

  // Set the number of boxes to draw.
  numBoxes = 9;

  // Set the seed of the random number generator to the clock value.
  srand(clock());

  // Set the program data attributes.
  mode = GL_FILL;
  verticalSync = true;
  setVerticalSync(verticalSync);

  rotateAng = 0;
  scaleVec = glm::vec3(1, 1, 1);
  transVec = glm::vec3(.1, .2, .1);
  pass = rand() % 2;
  colorVec = glm::vec4(0, 0, 1, 1);

  program = LoadShadersFromFile("AspectRatioAndMoreVert.glsl",
                                "PassThroughOrConstantFrag.glsl");

  if (!program) {
    std::cerr << "Could not load Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  // Turn on the shader.
  glUseProgram(program);

  // Find the location of the uniform variables.
  projLoc = glGetUniformLocation(program, "Mats.Projection");
  rotateLoc = glGetUniformLocation(program, "Mats.Rotation");
  scaleLoc = glGetUniformLocation(program, "Mats.Scale");
  translateLoc = glGetUniformLocation(program, "Mats.Translate");
  passLoc = glGetUniformLocation(program, "info.pass");
  colorLoc = glGetUniformLocation(program, "info.constantColor");

  // Load the matrices, vectors and other variable values into the shaders.
  setMatrices();

  // Create the array of boxes.
  box = new Box[numBoxes];

  float sidelength = (float)rand() / (float)RAND_MAX;
  while (sidelength < 0.2 || sidelength > 0.3)
    sidelength = (float)rand() / (float)RAND_MAX;

  // Randomize the box attributes.
  for (int i = 0; i < numBoxes; i++) {
    box[i].setCenter(-1.0 + 2 * (float)rand() / (float)RAND_MAX,
                     -1.0 + 2 * (float)rand() / (float)RAND_MAX);
    box[i].setHeight(sidelength);
    box[i].setWidth(sidelength);

    for (int j = 0; j < 4; j++)
      box[i].setVertexColor(j, (float)rand() / (float)RAND_MAX,
                            (float)rand() / (float)RAND_MAX,
                            (float)rand() / (float)RAND_MAX);
  }

  // Make it the active window for OpenGL calls
  setActive();
  glClearColor(0, 0, 0, 1);
}

/**
\brief Destructor

Clear memory allocations

*/

GraphicsEngine::~GraphicsEngine() { delete[] box; }

/**
\brief The function responsible for drawing to the OpenGL frame buffer.

This function clears the screen and calls the draw functions of the box and
circle.

*/

void GraphicsEngine::display() {
  // Clear the screen (Frame Buffer)
  glClear(GL_COLOR_BUFFER_BIT);

  // Draw the objects.
  for (int i = 0; i < numBoxes; i++)
    box[i].draw();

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
  setMatrices();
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

Box *GraphicsEngine::getBox(int i) {
  if (i >= numBoxes)
    i = numBoxes - 1;
  if (i < 0)
    i = 0;

  return &box[i];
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
\brief Loads the matrices and other data values into the shaders.

Calculates the aspect ratio projection matrix for the current screen size
and loads it into the shader.  Creates the matrices for the rotation,
translation, and scaling, loads them into the shader program and loads the color
vector along with the pass variable value, which determines how the fragment
shader will be used. The later portion of the method calculates the "screen
coordinates" and displays them along with the projection matrix to the console
window.

*/

void GraphicsEngine::setMatrices() {
  glm::mat4 ProjectionMatrix = glm::mat4(1.0);

  if (getSize().x > getSize().y) {
    GLfloat aspratio = (GLfloat)getSize().x / getSize().y;
    ProjectionMatrix = glm::ortho(-aspratio, aspratio, -1.0f, 1.0f);
  } else {
    GLfloat aspratio = (GLfloat)getSize().y / getSize().x;
    ProjectionMatrix = glm::ortho(-1.0f, 1.0f, -aspratio, aspratio);
  }

  glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(ProjectionMatrix));

  glm::mat4 RotationMatrix = glm::mat4(1.0);
  RotationMatrix =
      glm::rotate(RotationMatrix, (float)(rotateAng * deg), glm::vec3(0, 0, 1));
  glUniformMatrix4fv(rotateLoc, 1, GL_FALSE, glm::value_ptr(RotationMatrix));

  glm::mat4 ScaleMatrix = glm::mat4(1.0);
  ScaleMatrix = glm::scale(ScaleMatrix, scaleVec);
  glUniformMatrix4fv(scaleLoc, 1, GL_FALSE, glm::value_ptr(ScaleMatrix));

  glm::mat4 TranslateMatrix = glm::mat4(1.0);
  TranslateMatrix = glm::translate(TranslateMatrix, transVec);
  glUniformMatrix4fv(translateLoc, 1, GL_FALSE,
                     glm::value_ptr(TranslateMatrix));

  glUniform1i(passLoc, pass);
  glUniform4fv(colorLoc, 1, glm::value_ptr(colorVec));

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

  print_GLM_Matrix(ProjectionMatrix);
}
