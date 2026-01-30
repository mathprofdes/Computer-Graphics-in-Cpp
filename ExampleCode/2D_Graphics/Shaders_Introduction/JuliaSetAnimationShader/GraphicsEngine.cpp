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
                       sf::ContextSettings(24, 8, 0, MajorVer, MinorVer,
                                           sf::ContextSettings::Core)) {
  //  Load the shaders
  program =
      LoadShadersFromFile("JuliaVertexShader.glsl", "PassThroughFrag.glsl");

  if (!program) {
    std::cerr << "Could not load Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  degcount = 0;
  verticalSync = true;
  setVerticalSync(verticalSync);

  // Make it the active window for OpenGL calls
  setActive();
  glClearColor(0, 0, 0, 1);

  // Turn on the shader.
  glUseProgram(program);

  // Generate IDs for the object and the two array buffers.
  glGenVertexArrays(1, &vao);
  glGenBuffers(1, &eboptr);
  glGenBuffers(1, &buf);

  LoadDataToGraphicsCard();
}

/**
\brief Destructor

Currently empty, no allocated memory to clear.

*/

GraphicsEngine::~GraphicsEngine() {}

void GraphicsEngine::LoadDataToGraphicsCard() {
  glm::vec4 *pts = NULL;
  GLuint *indices = NULL;

  // Set layout position for the vertex data.  Note that color data is not
  // stored, it will be calculated inside the vertex shader.
  GLint vPosition = 0;

  // Set the viewport and create a transformation matrix to convert [-2, 2]X
  // [-2, 2] to normalized device coordinates.
  glViewport(0, 0, getSize().x, getSize().y);
  glm::mat4 projection = glm::ortho(-2.0f, 2.0f, -2.0f, 2.0f, 0.0f, 1.0f);

  // Load the projection matrix into the shader.
  GLuint projloc = glGetUniformLocation(program, "Projection");
  glUniformMatrix4fv(projloc, 1, GL_FALSE, glm::value_ptr(projection));

  // Setup the array of vertices, one vertex for each point on the screen.
  GLint k = 0;
  pts = new glm::vec4[(getSize().y + 1) * (getSize().x + 1)];
  for (unsigned int i = 0; i < getSize().y + 1; i++)
    for (unsigned int j = 0; j < getSize().x + 1; j++) {
      pts[k][0] = j;
      pts[k][1] = i;
      pts[k][2] = 0;
      pts[k][3] = 1;
      k++;
    }

  // Setup the indexing array.
  k = 0;
  numvertices = 6 * (getSize().y) * (getSize().x);
  indices = new GLuint[numvertices];
  for (unsigned int i = 0; i < getSize().y; i++)
    for (unsigned int j = 0; j < getSize().x; j++) {
      indices[k++] = i * (getSize().x + 1) + j;
      indices[k++] = (i + 1) * (getSize().x + 1) + j;
      indices[k++] = (i + 1) * (getSize().x + 1) + j + 1;

      indices[k++] = (i + 1) * (getSize().x + 1) + j + 1;
      indices[k++] = i * (getSize().x + 1) + j + 1;
      indices[k++] = i * (getSize().x + 1) + j;
    }

  glBindVertexArray(vao);

  // Load the indexing array on the graphics card.
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboptr);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, numvertices * sizeof(GLuint), indices,
               GL_DYNAMIC_DRAW);

  // Load the vertex array on the graphics card.
  glBindBuffer(GL_ARRAY_BUFFER, buf);
  glBufferData(GL_ARRAY_BUFFER,
               (getSize().y + 1) * (getSize().x + 1) * sizeof(glm::vec4), pts,
               GL_DYNAMIC_DRAW);

  glVertexAttribPointer(vPosition, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));
  glEnableVertexAttribArray(vPosition);

  // Create the array of bounds.
  glm::vec4 RealBounds;
  RealBounds[0] = -2;
  RealBounds[1] = 2;
  RealBounds[2] = -2;
  RealBounds[3] = 2;

  // Load the bounds array into the shader.
  GLuint vecloc = glGetUniformLocation(program, "realbounds");
  glUniform4fv(vecloc, 1, glm::value_ptr(RealBounds));

  // Create the array of fractal attributes.
  GLfloat ScreenBounds[5];
  ScreenBounds[0] = getSize().x;
  ScreenBounds[1] = getSize().y;
  ScreenBounds[2] = 100;
  ScreenBounds[3] = 25;
  ScreenBounds[4] = 4;

  // Load the attribute array into the shader.
  vecloc = glGetUniformLocation(program, "screenbounds");
  glUniform1fv(vecloc, 5, ScreenBounds);

  delete[] pts;
  delete[] indices;
}

/**
\brief The function responsible for drawing to the OpenGL frame buffer.

This function clears the screen, updates the c value, loads it into the shader
and then invokes the drawing command.

*/

void GraphicsEngine::display() {
  // Clear the screen (Frame Buffer)
  glClear(GL_COLOR_BUFFER_BIT);

  // Calculate the Julia set defining point.
  c.x = cos(degcount * deg);
  c.y = sin(degcount * deg);

  // Load the Julia set defining point into the shader.
  GLuint vecloc = glGetUniformLocation(program, "c");
  glUniform2fv(vecloc, 1, glm::value_ptr(c));

  // Draw the Julia Set.
  glBindVertexArray(vao);
  glDrawElements(GL_TRIANGLES, numvertices, GL_UNSIGNED_INT, NULL);

  sf::RenderWindow::display();
  degcount++;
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
  glViewport(0, 0, getSize().x, getSize().y);
  LoadDataToGraphicsCard();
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
