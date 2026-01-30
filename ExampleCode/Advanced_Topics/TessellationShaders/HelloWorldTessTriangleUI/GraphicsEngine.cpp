#include "GraphicsEngine.h"

/**
    \file GraphicsEngine.cpp
    \brief Main graphics driver for the program.

    This class extends sf::RenderWindow.

    \author    Don Spickler
    \version   1.3
    \date      11/23/2020

*/

/**
    \brief Constructor

    \param title --- Title to be placed in the titlebar of the graphics window.

    Creates rendering window, enables GLEW, calls the initializer.

*/

GraphicsEngine::GraphicsEngine(string title, GLint MajorVer, GLint MinorVer,
                               int width, int height)
    : sf::RenderWindow(sf::VideoMode(width, height), title, sf::Style::Default,
                       sf::ContextSettings(24, 8, 4, MajorVer, MinorVer,
                                           sf::ContextSettings::Core)) {
  setVerticalSyncEnabled(true);
  verticalSync = true;
  setVerticalSync(verticalSync);

  // Make it the active window for OpenGL calls
  setActive();

  // Initialize program data and load shader programs.
  init();
}

/**
    \brief Destructor

    Deletes the VAO and Buffers address arrays.

*/

GraphicsEngine::~GraphicsEngine() {}

/**
    \brief The initialization function.

    This function loads vertex and color data to the graphics card, loads the
    shader programs from the disk to the graphics card, and links the data
    stream to the vertex/color data.

*/

void GraphicsEngine::init() {
  NumVertices = 6;
  mode = GL_FILL;
  vPosition = 0;
  vColor = 1;

  // Set background color.
  glClearColor(0, 0, 0, 1);

  // Vertex and Color data for the two triangles.
  VertexData vertices[6] = {{{1.00, 0.00, 0.00}, {-0.90, -0.90}}, // Triangle 1
                            {{0.00, 1.00, 0.00}, {0.85, -0.90}},
                            {{0.00, 0.00, 1.00}, {-0.90, 0.85}},

                            {{0.04, 0.04, 0.04}, {0.90, -0.85}}, // Triangle 2
                            {{0.40, 0.40, 0.40}, {0.90, 0.90}},
                            {{1.00, 1.00, 1.00}, {-0.85, 0.90}}};

  // Generate and bind (turn on) a vertex array.
  glGenVertexArrays(1, &VAO);
  glBindVertexArray(VAO);

  // Generate and bind (turn on) a buffer (storage location).
  glGenBuffers(1, &Buffer);
  glBindBuffer(GL_ARRAY_BUFFER, Buffer);

  // Transfer the vertex information to the buffer.
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  // Setup color data position information.
  glVertexAttribPointer(vColor, 3, GL_FLOAT, GL_TRUE, sizeof(VertexData),
                        BUFFER_OFFSET(0));

  // Setup vertex data position information.
  glVertexAttribPointer(vPosition, 2, GL_FLOAT, GL_FALSE, sizeof(VertexData),
                        BUFFER_OFFSET(sizeof(vertices[0].color)));

  // Set position indexes for shader streams.
  glEnableVertexAttribArray(vPosition);
  glEnableVertexAttribArray(vColor);

  //  Load the shaders
  //    GLuint program = LoadShadersFromFile("PassThroughVert.glsl",
  //    "PassThroughFrag.glsl");
  program = LoadShadersFromFile("PassThroughVert.glsl", "PassThroughFrag.glsl",
                                "TessControl.glsl", "TessEval.glsl");

  if (!program) {
    cerr << "Could not load Shader programs." << endl;
    exit(EXIT_FAILURE);
  }

  glUseProgram(program);

  InnerDivisions = 1;
  OuterDivisions = 1;

  glUniform1i(glGetUniformLocation(program, "InnerTessVal"), InnerDivisions);
  glUniform1i(glGetUniformLocation(program, "OuterTessVal"), OuterDivisions);

  glGetIntegerv(GL_MAX_TESS_GEN_LEVEL, &maxDiv);
}

/**
    \brief The function responsible for drawing to the OpenGL frame buffer.

    This function clears the screen, binds the vertex array containing the
    vertex/color data and then draws the array.

*/

void GraphicsEngine::display() {
  // Clear the screen (Frame Buffer)
  glClear(GL_COLOR_BUFFER_BIT);

  // Draw the triangles.
  glBindVertexArray(VAO);
  glPatchParameteri(GL_PATCH_VERTICES, 3);
  glDrawArrays(GL_PATCHES, 0, NumVertices);

  sf::RenderWindow::display();
  printOpenGLErrors();
}

/**
    \brief Changes the number of inner divisions.

    \param n --- Number to change the divisions.
*/

void GraphicsEngine::ChangeInnerDivisions(int n) {
  InnerDivisions += n;
  if (InnerDivisions < 1)
    InnerDivisions = 1;
  if (InnerDivisions > maxDiv)
    InnerDivisions = maxDiv;

  glUniform1i(glGetUniformLocation(program, "InnerTessVal"), InnerDivisions);
}

/**
    \brief Changes the number of outer divisions.

    \param n --- Number to change the divisions.
*/

void GraphicsEngine::ChangeOuterDivisions(int n) {
  OuterDivisions += n;
  if (OuterDivisions < 1)
    OuterDivisions = 1;
  if (OuterDivisions > maxDiv)
    OuterDivisions = maxDiv;

  glUniform1i(glGetUniformLocation(program, "OuterTessVal"), OuterDivisions);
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
