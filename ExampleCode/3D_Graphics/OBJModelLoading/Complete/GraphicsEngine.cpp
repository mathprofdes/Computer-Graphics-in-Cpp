#include "GraphicsEngine.h"

/**
\file GraphicsEngine.cpp
\brief Main graphics driver for the program.

This class extends sf::RenderWindow.

\author    Don Spickler
\version   1.3
\date      2/3/2018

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

  drawAxes = true;

  //  Load cubemap shaders and texture.

  CMprogram =
      LoadShadersFromFile("VertexShaderCubeMap.glsl", "FragmentCubeMap.glsl");

  if (!CMprogram) {
    std::cerr << "Could not load Cube Map Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  CMSphere.createSphereOBJ(100, 20, 20);
  CMSphere.LoadDataToGraphicsCard(0, 1, 2, 3);

  glUseProgram(CMprogram);

  //  Load in Cube Map
  glActiveTexture(GL_TEXTURE0);
  glUniform1i(glGetUniformLocation(CMprogram, "cmtex"), 0);

  // Generate a new cube map texture and bind to it
  glGenTextures(1, &CubeMapTexId);
  glBindTexture(GL_TEXTURE_CUBE_MAP, CubeMapTexId);

  // Setup some parameters for texture filters and mipmapping
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

  if (!texture.loadFromFile("Models/Starfield002.jpg"))
    std::cerr << "Could not load texture: Starfield002.jpg" << std::endl;

  glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());
  glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_X, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());
  glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_Y, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());
  glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());
  glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_Z, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());
  glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_Z, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());

  glGenerateMipmap(GL_TEXTURE_CUBE_MAP);

  //  Load Wavwfront models

  // objmodel.Load("Models/EnterpriseD/", "EntD.obj");
  // objmodel.Load("Models/Ywing/", "Ywing.obj");
  objmodel.Load("Models/Ywing/", "Ywing2.obj");
  // objmodel.Load("Models/Ywing/", "Ywing3.obj");
  // objmodel.Load("Models/VadShip/", "VadShip.obj");
  // objmodel.Load("Models/VadShip/", "VadShip2.obj");

  float objectScale = 2;
  objmodel.setTextureRatio(0.3);

  //  Load the shaders
  program = LoadShadersFromFile("VertexShaderLightingTexture.glsl",
                                "PhongMultipleLightsAndTexture.glsl");

  if (!program) {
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

  // Set position of spherical camera
  sphcamera.setPosition(30, 30, 20);

  glEnable(GL_DEPTH_TEST);
  verticalSync = true;
  setVerticalSync(verticalSync);

  for (int i = 0; i < 3; i++)
    lt[i].setLight(true, 30.0, 30.0, 30.0, 1.0, -1.0, -1.0, -1.0, 0.0, 0.0, 0.0,
                   1.0, 0.70, 0.70, 0.70, 1.0, 0.70, 0.70, 0.70, 1.0, 180.0,
                   0.0, 1.0, 0.0, 0.0);

  mat = Materials::redPlastic;
  // mat = Materials::bluePlastic;
  // mat = Materials::brass;

  glm::vec4 GlobalAmbient(0.2, 0.2, 0.2, 1);
  objmodel.setGlobalAmbient(GlobalAmbient);

  lightobj.createSphereOBJ(0.25, 7, 7);
  lightobj.LoadDataToGraphicsCard(0, 1, 2, 3);
  lightobj.setColor(1, 1, 0);
  lightobj.setDrawBorder(GL_TRUE);

  LtPos[0].setTheta(45);
  LtPos[0].setPsi(45);
  LtPos[0].setR(15);

  LtPos[1].setTheta(100);
  LtPos[1].setPsi(-45);
  LtPos[1].setR(20);

  LtPos[2].setTheta(-100);
  LtPos[2].setPsi(60);
  LtPos[2].setR(20);

  for (int i = 0; i < 3; i++) {
    lt[i].setPosition(glm::vec4(LtPos[i].getPosition(), 1.0));
    lt[i].setSpotDirection(-LtPos[i].getPosition());
  }

  objmodel.setNumberOfLights(3);
  for (int i = 0; i < 3; i++)
    objmodel.setLight(i, lt[i]);

  objmodel.setModelMatrix(glm::scale(
      glm::mat4(1.0), glm::vec3(objectScale, objectScale, objectScale)));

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

  glUseProgram(CMprogram);
  glUniformMatrix4fv(glGetUniformLocation(CMprogram, "PVM"), 1, GL_FALSE,
                     glm::value_ptr(projection * view));

  CMSphere.draw();

  glUseProgram(program);

  for (int i = 0; i < 3; i++) {
    lt[i].setPosition(glm::vec4(LtPos[i].getPosition(), 1.0));
    lt[i].setSpotDirection(-LtPos[i].getPosition());
  }
  LoadLights(lt, "Lt", 3);

  for (int i = 0; i < 3; i++)
    objmodel.setLight(i, lt[i]);

  glm::vec3 eye;
  if (CameraNumber == 1)
    eye = sphcamera.getPosition();
  else if (CameraNumber == 2)
    eye = yprcamera.getPosition();

  glUniform3fv(glGetUniformLocation(program, "eye"), 1, glm::value_ptr(eye));

  objmodel.setEye(eye);
  objmodel.setProjectionMatrix(projection);
  objmodel.setViewMatrix(view);
  objmodel.draw();

  turnLightsOff("Lt", 3);
  glm::mat4 axesscale = glm::scale(glm::mat4(1.0), glm::vec3(10, 10, 10));
  loadMatrices(projection, view, axesscale, PVMLoc, ModelLoc, NormalLoc);

  if (drawAxes)
    coords.draw();

  if (drawLights) {
    for (int i = 0; i < 3; i++) {
      glm::vec3 ltpos;
      ltpos.x = lt[i].getPosition().x;
      ltpos.y = lt[i].getPosition().y;
      ltpos.z = lt[i].getPosition().z;

      loadMatrices(projection, view, glm::translate(glm::mat4(1.0), ltpos),
                   PVMLoc, ModelLoc, NormalLoc);
      lightobj.draw();
    }
  }

  turnLightsOn("Lt", 3);

  sf::RenderWindow::display();
  printOpenGLErrors();
}

/**
\brief Loads the matrices to the shader.

\param projection --- The projection matrix for the scene.
\param view --- The view matrix for the scene.
\param model --- The model matrix for the object.
\param PVMLocation --- Unsigned integer for the location of the PVM matrix in
the shader. \param ModelLocation --- Unsigned integer for the location of the
model matrix in the shader. \param NormalLocation --- Unsigned integer for the
location of the normal matrix in the shader.

*/

void GraphicsEngine::loadMatrices(glm::mat4 projection, glm::mat4 view,
                                  glm::mat4 model, GLuint PVMLocation,
                                  GLuint ModelLocation, GLuint NormalLocation) {
  glUniformMatrix4fv(ModelLocation, 1, GL_FALSE, glm::value_ptr(model));
  glUniformMatrix4fv(PVMLocation, 1, GL_FALSE,
                     glm::value_ptr(projection * view * model));

  glm::mat3 nM(model);
  glm::mat3 normalMatrix = glm::transpose(glm::inverse(nM));
  glUniformMatrix3fv(NormalLocation, 1, GL_FALSE, glm::value_ptr(normalMatrix));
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
                                0.01f, 1000.0f);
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
\brief Returns a pointer to the spherical camera that represents the movable
light..

*/

SphericalCamera *GraphicsEngine::getLtPos() { return &LtPos[0]; }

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
\brief Loads a single light into a light array in the shader.

\param Lt --- Light to load.

\param name --- The name of the array in the shader.

\param i --- The index of the light to load.

*/

void GraphicsEngine::LoadLight(Light Lt, std::string name, int i) {
  glUseProgram(program);

  const char *arrayname = name.c_str(); // array name in the shader.
  char locID[100];
  sprintf(locID, "%s[%d].%s", arrayname, i, "on");
  glUniform1i(glGetUniformLocation(program, locID), Lt.getOn());

  sprintf(locID, "%s[%d].%s", arrayname, i, "position");
  glUniform4fv(glGetUniformLocation(program, locID), 1,
               glm::value_ptr(Lt.getPosition()));

  sprintf(locID, "%s[%d].%s", arrayname, i, "ambient");
  glUniform4fv(glGetUniformLocation(program, locID), 1,
               glm::value_ptr(Lt.getAmbient()));

  sprintf(locID, "%s[%d].%s", arrayname, i, "diffuse");
  glUniform4fv(glGetUniformLocation(program, locID), 1,
               glm::value_ptr(Lt.getDiffuse()));

  sprintf(locID, "%s[%d].%s", arrayname, i, "specular");
  glUniform4fv(glGetUniformLocation(program, locID), 1,
               glm::value_ptr(Lt.getSpecular()));

  sprintf(locID, "%s[%d].%s", arrayname, i, "spotDirection");
  glUniform3fv(glGetUniformLocation(program, locID), 1,
               glm::value_ptr(Lt.getSpotDirection()));

  sprintf(locID, "%s[%d].%s", arrayname, i, "attenuation");
  glUniform3fv(glGetUniformLocation(program, locID), 1,
               glm::value_ptr(Lt.getAttenuation()));

  sprintf(locID, "%s[%d].%s", arrayname, i, "spotCutoff");
  glUniform1f(glGetUniformLocation(program, locID), Lt.getSpotCutoff());

  sprintf(locID, "%s[%d].%s", arrayname, i, "spotExponent");
  glUniform1f(glGetUniformLocation(program, locID), Lt.getSpotExponent());
}

/**
\brief Loads the first num entries of a light array to the a light array in the
shader.

\param Lt --- Light array to load.

\param name --- The name of the array in the shader.

\param i --- The number of lights to load.

*/

void GraphicsEngine::LoadLights(Light Lt[], std::string name, int num) {
  for (int i = 0; i < num; i++)
    LoadLight(Lt[i], name.c_str(), i);
}

/**
\brief Turns the light at index i on.

\param name --- The name of the array in the shader.

\param i --- The index of the light to turn on.

*/

void GraphicsEngine::turnLightOn(std::string name, int i) {
  glUseProgram(program);

  const char *arrayname = name.c_str(); // array name in the shader.
  char locID[100];
  sprintf(locID, "%s[%d].%s", arrayname, i, "on");
  glUniform1i(glGetUniformLocation(program, locID), true);
}

/**
\brief Turns the light at index i off.

\param name --- The name of the array in the shader.

\param i --- The index of the light to turn off.

*/

void GraphicsEngine::turnLightOff(std::string name, int i) {
  glUseProgram(program);

  const char *arrayname = name.c_str(); // array name in the shader.
  char locID[100];
  sprintf(locID, "%s[%d].%s", arrayname, i, "on");
  glUniform1i(glGetUniformLocation(program, locID), false);
}

/**
\brief Turns the first num lights on.

\param name --- The name of the array in the shader.

\param num --- Number of lights to turn on.

*/

void GraphicsEngine::turnLightsOn(std::string name, int num) {
  for (int i = 0; i < num; i++)
    turnLightOn(name.c_str(), i);
}

/**
\brief Turns the first num lights off.

\param name --- The name of the array in the shader.

\param num --- Number of lights to turn off.

*/

void GraphicsEngine::turnLightsOff(std::string name, int num) {
  for (int i = 0; i < num; i++)
    turnLightOff(name.c_str(), i);
}

/**
\brief Toggles the drawing of the axes.

*/

void GraphicsEngine::toggleAxes() { drawAxes = !drawAxes; }

/**
\brief Toggles the drawing of the lights.

*/

void GraphicsEngine::toggleLights() { drawLights = !drawLights; }
