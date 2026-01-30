#include "GraphicsEngine.h"

/**
    \file GraphicsEngine.cpp
    \brief Main graphics driver for the program.

    This class extends sf::RenderWindow.

    \author    Don Spickler
    \version   1.2
    \date      1/20/2018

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
  pot.LoadDataToGraphicsCard(0, 2);

  //  Load the shaders
  // Change from original code.
  // program = LoadShadersFromFile("VertexShaderLighting.glsl",
  // "PhongOneLight.glsl");

  program =
      LoadShadersFromFile("VertexShaderLighting.glsl", "PhongOneLight.glsl",
                          "TessControl.glsl", "TessEval.glsl");
  axesprogram =
      LoadShadersFromFile("VertexShaderLighting.glsl", "PhongOneLight.glsl");

  if (!program) {
    std::cerr << "Could not load Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  if (!axesprogram) {
    std::cerr << "Could not load Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  // Turn on the shader & get location of transformation matrix.
  glUseProgram(program);
  PVMLoc = glGetUniformLocation(program, "PVM");
  ModelLoc = glGetUniformLocation(program, "Model");
  NormalLoc = glGetUniformLocation(program, "NormalMatrix");

  // Initialize some data.
  mode = GL_FILL;
  CameraNumber = 1;
  drawAxes = GL_TRUE;

  // Set position of spherical camera
  sphcamera.setPosition(30, 30, 20);

  glEnable(GL_DEPTH_TEST);
  verticalSync = true;
  setVerticalSync(verticalSync);

  mat = Materials::redPlastic;

  lt.setLight(true, 30.0, 30.0, 30.0, 1.0, -1.0, -1.0, -1.0, 0.0, 0.0, 0.0, 1.0,
              1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 10.0, 0.0, 1.0, 0.0, 0.0);

  loadLight(lt);
  loadMaterial(mat);

  glm::vec4 GlobalAmbient(0.2, 0.2, 0.2, 1);
  glUniform4fv(glGetUniformLocation(program, "GlobalAmbient"), 1,
               glm::value_ptr(GlobalAmbient));

  lightobj.createSphereOBJ(0.25, 7, 7);
  lightobj.LoadDataToGraphicsCard(0, 1, 2);
  lightobj.setColor(1, 1, 0);
  lightobj.setDrawBorder(GL_TRUE);

  plane.createTessellatedWallOBJ(3, 3, 2, 2);
  plane.LoadDataToGraphicsCard(0, 1, 2);

  obj.createSphereOBJ(1, 20, 20);
  //    obj.createPartialSphereOBJ(1, 30, 30, -PI, PI/2, -PI/4, PI/4);
  //    obj.createTorusOBJ(1, 2, 25, 25);
  //    obj.createPartialTorusOBJ(1, 2, 25, 25, 0, PI/2, 0, PI);
  //    obj.createTrefoilOBJ(0.5, 1.5, 2, 0.2, 1.0, 200, 20);
  //    obj.createUmbilicTorusOBJ(100, 20);
  //    obj.createBraidedTorusOBJ(0.5, 1.25, 2, 0.2, 1.0, 200, 20);
  //    obj.createExpHornOBJ(0.5, 1, 2, 20, 20);
  //    obj.createQuadHornOBJ(0.5, 1, 2, 20, 20);
  //    obj.createHelicalTorusOBJ(1.0, 2.0, 0.2, -2*PI, 2*PI, 50, 20);
  //    obj.createMobiusOBJ(-0.5, 0.5, 30, 30);
  //    obj.createTessellatedWallOBJ(2, 2, 1, 1);
  obj.LoadDataToGraphicsCard(0, 1, 2);

  LtPos.setTheta(45);
  LtPos.setPsi(45);
  LtPos.setR(15);

  model = glm::scale(glm::mat4(1.0), glm::vec3(6, 6, 6));

  //  Model matrix experiments
  //    model = glm::rotate(model, 60*degf, glm::vec3(1, 0, 0));
  //    model = glm::translate(model, glm::vec3(0.2, 0.5, 0.3));
  //    model = glm::rotate(model, 45*degf, glm::vec3(0, 1, 0));
  //    model = glm::translate(model, glm::vec3(1, 1, 1));

  // Load model matrix.
  glUniformMatrix4fv(ModelLoc, 1, GL_FALSE, glm::value_ptr(model));

  // Extract upper left 3 X 3 from model matrix.
  glm::mat3 nM(model);

  // Create the Normal Transformation matrix N = (M^(-1))^T, where M is the
  // upper left 3 X 3 from model matrix.
  glm::mat3 normalMatrix = glm::transpose(glm::inverse(nM));
  glUniformMatrix3fv(NormalLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));

  // Make it the active window for OpenGL calls, resize to set projection
  // matrix.
  setActive();
  resize();
  glClearColor(0, 0, 0, 1);

  // Tess added

  InnerDivisions = 5;
  OuterDivisions = 5;

  glUniform1i(glGetUniformLocation(program, "InnerTessVal"), InnerDivisions);
  glUniform1i(glGetUniformLocation(program, "OuterTessVal"), OuterDivisions);

  glGetIntegerv(GL_MAX_TESS_GEN_LEVEL, &maxDiv);

  // Setup axesprogram
  glUseProgram(axesprogram);
  AxesPVMLoc = glGetUniformLocation(axesprogram, "PVM");
}

/**
    \brief Destructor

    Currently empty, no allocated memory to clear.

*/

GraphicsEngine::~GraphicsEngine() {}

void GraphicsEngine::displayAxes() {
  glUseProgram(axesprogram);

  // Set view matrix via current camera.
  glm::mat4 view(1.0);
  if (CameraNumber == 1)
    view = sphcamera.lookAt();
  else if (CameraNumber == 2)
    view = yprcamera.lookAt();

  // turnLightOff();
  glUniform1i(glGetUniformLocation(axesprogram, "Lt.on"), 0);

  // Set axes scaling.
  glm::mat4 axesscale = glm::scale(glm::mat4(1.0), glm::vec3(10, 10, 10));

  // Load matrix product to shader.
  glUniformMatrix4fv(AxesPVMLoc, 1, GL_FALSE,
                     glm::value_ptr(projection * view * axesscale));

  coords.draw();
}

void GraphicsEngine::displayObjects() {
  glUseProgram(program);

  lt.setPosition(glm::vec4(LtPos.getPosition(), 1.0));
  lt.setSpotDirection(-LtPos.getPosition());

  lt.setSpotCutoff(120);
  lt.setSpotExponent(10);

  loadLight(lt);

  // Set view matrix via current camera.
  glm::mat4 view(1.0);
  if (CameraNumber == 1)
    view = sphcamera.lookAt();
  else if (CameraNumber == 2)
    view = yprcamera.lookAt();

  glm::vec3 eye;
  if (CameraNumber == 1)
    eye = sphcamera.getPosition();
  else if (CameraNumber == 2)
    eye = yprcamera.getPosition();

  glUniform3fv(glGetUniformLocation(program, "eye"), 1, glm::value_ptr(eye));
  glUniformMatrix4fv(PVMLoc, 1, GL_FALSE,
                     glm::value_ptr(projection * view * model));

  turnLightOn();

  // Draw objects

  // plane.draw();
  obj.draw();

  turnLightOff();
  glm::vec3 ltpos;
  ltpos.x = lt.getPosition().x;
  ltpos.y = lt.getPosition().y;
  ltpos.z = lt.getPosition().z;

  glUniformMatrix4fv(PVMLoc, 1, GL_FALSE,
                     glm::value_ptr(projection * view *
                                    (glm::translate(glm::mat4(1.0), ltpos))));
  lightobj.draw();
}

/**
    \brief The function responsible for drawing to the OpenGL frame buffer.

    This function clears the screen and calls the draw functions of the box and
   circle.

*/

void GraphicsEngine::display() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  if (drawAxes)
    displayAxes();

  displayObjects();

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

    Sets the viewport to the entire screen and recalculates the projection
   matrix.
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
}

/**
    \brief Returns a pointer to the spherical camera.

*/

SphericalCamera *GraphicsEngine::getSphericalCamera() { return &sphcamera; }

SphericalCamera *GraphicsEngine::getLtPos() { return &LtPos; }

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

    \return True if the spherical camera is currently in use and false
   otherwise.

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
    \brief Toggles the drawing the axes or not.

*/

void GraphicsEngine::toggleDrawAxes() { drawAxes = !drawAxes; }

/**
    \brief Turns the light on

*/

void GraphicsEngine::turnLightOn() {
  glUseProgram(program);
  glUniform1i(glGetUniformLocation(program, "Lt.on"), true);
}

/**
    \brief Turns the light off

*/

void GraphicsEngine::turnLightOff() {
  glUseProgram(program);
  glUniform1i(glGetUniformLocation(program, "Lt.on"), false);
}

/**
    \brief Loads the light structure to the shader light structure.

    \param Lt --- Light structure to load.

*/

void GraphicsEngine::loadLight(Light Lt) {
  glUseProgram(program);

  glUniform1i(glGetUniformLocation(program, "Lt.on"), Lt.getOn());
  glUniform4fv(glGetUniformLocation(program, "Lt.position"), 1,
               glm::value_ptr(Lt.getPosition()));
  glUniform4fv(glGetUniformLocation(program, "Lt.ambient"), 1,
               glm::value_ptr(Lt.getAmbient()));
  glUniform4fv(glGetUniformLocation(program, "Lt.diffuse"), 1,
               glm::value_ptr(Lt.getDiffuse()));
  glUniform4fv(glGetUniformLocation(program, "Lt.specular"), 1,
               glm::value_ptr(Lt.getSpecular()));
  glUniform3fv(glGetUniformLocation(program, "Lt.spotDirection"), 1,
               glm::value_ptr(Lt.getSpotDirection()));
  glUniform3fv(glGetUniformLocation(program, "Lt.attenuation"), 1,
               glm::value_ptr(Lt.getAttenuation()));
  glUniform1f(glGetUniformLocation(program, "Lt.spotCutoff"),
              Lt.getSpotCutoff());
  glUniform1f(glGetUniformLocation(program, "Lt.spotExponent"),
              Lt.getSpotExponent());
}

/**
    \brief Loads the material structure to the shader material structure.

    \param Mat --- Material structure to load.

*/

void GraphicsEngine::loadMaterial(Material Mat) {
  glUseProgram(program);

  glUniform4fv(glGetUniformLocation(program, "Mat.ambient"), 1,
               glm::value_ptr(Mat.getAmbient()));
  glUniform4fv(glGetUniformLocation(program, "Mat.diffuse"), 1,
               glm::value_ptr(Mat.getDiffuse()));
  glUniform4fv(glGetUniformLocation(program, "Mat.specular"), 1,
               glm::value_ptr(Mat.getSpecular()));
  glUniform4fv(glGetUniformLocation(program, "Mat.emission"), 1,
               glm::value_ptr(Mat.getEmission()));
  glUniform1f(glGetUniformLocation(program, "Mat.shininess"),
              Mat.getShininess());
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
