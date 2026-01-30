#include "GraphicsEngine.h"

/**
    \file GraphicsEngine.cpp
    \brief Main graphics driver for the program.

    This class extends sf::RenderWindow.

    \author    Don Spickler
    \version   1.4
    \date      11/17/2020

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

  // CMprogram = LoadShadersFromFile("VertexShaderCubeMap.glsl",
  // "FragmentCubeMap.glsl");
  CMprogram = LoadShadersFromMemory(Shaders::VertexShaderCubeMap,
                                    Shaders::FragmentCubeMap);

  if (!CMprogram) {
    std::cerr << "Could not load Cube Map Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  CMSphere.createSphereOBJ(200, 20, 20);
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

  //  Load the shaders
  // program = LoadShadersFromFile("VertexShaderLightingTexture.glsl",
  // "PhongMultipleLightsAndTexture.glsl");
  program = LoadShadersFromMemory(Shaders::VertexShaderLightingTexture,
                                  Shaders::PhongMultipleLightsAndTexture);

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

  lightobj.createSphereOBJ(0.25, 7, 7);
  lightobj.LoadDataToGraphicsCard(0, 1, 2, 3);
  lightobj.setColor(1, 1, 0);
  lightobj.setDrawBorder(GL_TRUE);

  LtPos[0].setTheta(45);
  LtPos[0].setPsi(45);
  LtPos[0].setR(15000);

  LtPos[1].setTheta(100);
  LtPos[1].setPsi(-45);
  LtPos[1].setR(20000);

  LtPos[2].setTheta(-100);
  LtPos[2].setPsi(60);
  LtPos[2].setR(20000);

  for (int i = 0; i < 3; i++) {
    lt[i].setPosition(glm::vec4(LtPos[i].getPosition(), 1.0));
    lt[i].setSpotDirection(-LtPos[i].getPosition());
  }

  vecscale = 0.4;
  drawNormals = false;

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
  else if (CameraNumber == 3) {
    glm::vec3 v = yprObjPos.getView();
    glm::vec3 u = yprObjPos.getUp();

    glm::vec3 sv =
        glm::vec3(modelCameraviewscale * v.x, modelCameraviewscale * v.y,
                  modelCameraviewscale * v.z);
    glm::vec3 su = glm::vec3(modelCameraupscale * u.x, modelCameraupscale * u.y,
                             modelCameraupscale * u.z);

    YPRCamera shipypr;
    shipypr.setPosition(yprObjPos.getPosition() - sv + su);

    if (modelCameraReverse)
      v *= -1;

    shipypr.setView(v);
    shipypr.setUp(u);
    view = shipypr.lookAt();
  }

  if (drawStarSphere) {
    glUseProgram(CMprogram);

    glm::mat4 t = glm::mat4(1.0);
    t = glm::translate(t, yprObjPos.getPosition());

    glUniformMatrix4fv(glGetUniformLocation(CMprogram, "PVM"), 1, GL_FALSE,
                       glm::value_ptr(projection * view * t));

    CMSphere.draw();
  }

  glUseProgram(program);

  for (int i = 0; i < 3; i++) {
    lt[i].setPosition(glm::vec4(LtPos[i].getPosition(), 1.0));
    lt[i].setSpotDirection(-LtPos[i].getPosition());
  }
  LoadLights(lt, "Lt", 3);

  glm::vec4 GlobalAmbient(0.2, 0.2, 0.2, 1);
  objmodel.setGlobalAmbient(GlobalAmbient);

  objmodel.setNumberOfLights(3);
  for (int i = 0; i < 3; i++)
    objmodel.setLight(i, lt[i]);

  glm::vec3 eye;
  if (CameraNumber == 1)
    eye = sphcamera.getPosition();
  else if (CameraNumber == 2)
    eye = yprcamera.getPosition();

  glUniform3fv(glGetUniformLocation(program, "eye"), 1, glm::value_ptr(eye));

  objmodel.setScaleFactor(modelScaleFactor);
  objmodel.setTextureRatio(modelTextureRatio);

  objmodel.setDrawNormals(drawNormals);
  objmodel.setNormalScale(vecscale);

  objmodel.setEye(eye);
  objmodel.setProjectionMatrix(projection);
  objmodel.setViewMatrix(view);
  objmodel.setModelMatrix(yprObjPos.getWorldTransform());
  objmodel.draw();

  turnLightsOff("Lt", 3);
  glm::mat4 axesscale = glm::scale(glm::mat4(1.0), glm::vec3(10, 10, 10));
  glUniformMatrix4fv(PVMLoc, 1, GL_FALSE,
                     glm::value_ptr(projection * view * axesscale));

  if (drawAxes)
    coords.draw();

  // Draws the light objects in for reference, with the radii of the current
  // lights so large these will not be seen unless a change to the program is
  // made.
  if (drawLights) {
    for (int i = 0; i < 3; i++) {
      glm::vec3 ltpos;
      ltpos.x = lt[i].getPosition().x;
      ltpos.y = lt[i].getPosition().y;
      ltpos.z = lt[i].getPosition().z;

      glUniformMatrix4fv(
          PVMLoc, 1, GL_FALSE,
          glm::value_ptr(projection * view *
                         (glm::translate(glm::mat4(1.0), ltpos))));
      lightobj.draw();
    }
  }

  turnLightsOn("Lt", 3);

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
    \brief Returns a pointer to the yaw-pitch-roll camera for the object.

*/

YPRCamera *GraphicsEngine::getYPRObjPos() { return &yprObjPos; }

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
    \brief Turns the Ship camera on.

*/

void GraphicsEngine::setShipCameraOn() { CameraNumber = 3; }

/**
    \brief Returns true if the Ship camera is currently in use.

    \return True if the Ship camera is currently in use and false otherwise.

*/

GLboolean GraphicsEngine::isShipCameraOn() { return CameraNumber == 3; }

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
    \brief Loads the first num entries of a light array to the a light array in
   the shader.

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

/**
    \brief Returns the current scaling factor for the model.

*/

float GraphicsEngine::getModelScaleFactor() { return modelScaleFactor; }

/**
    \brief Sets the current scaling factor for the model.

    \param sf --- the new scaling factor to use.

*/

void GraphicsEngine::setModelScaleFactor(float sf) { modelScaleFactor = sf; }

/**
    \brief Returns the current texture ratio for the model.

*/

float GraphicsEngine::getModelTextureRatio() { return modelTextureRatio; }

/**
    \brief Sets the current texture ratio for the model.

    \param sf --- the new texture ratio to use.

*/

void GraphicsEngine::setModelTextureRatio(float tr) { modelTextureRatio = tr; }

/**
    \brief Returns the current amount above the object origin the model camera
   will be placed.

*/

float GraphicsEngine::getModelCameraupscale() { return modelCameraupscale; }

/**
    \brief Returns the current amount forward from the object origin the model
   camera will be placed.

*/

float GraphicsEngine::getModelCameraviewscale() { return modelCameraviewscale; }

/**
    \brief Sets the current amount above the object origin the model camera will
   be placed.

    \param s --- the new scaling factor.
*/

void GraphicsEngine::setModelCameraupscale(float s) { modelCameraupscale = s; }

/**
    \brief Sets the current amount forward from the object origin the model
   camera will be placed.

    \param s --- the new scaling factor.
*/

void GraphicsEngine::setModelCameraviewscale(float s) {
  modelCameraviewscale = s;
}

/**
    \brief Returns the current state of the ship camera view vector reverse
   mode.

*/

bool GraphicsEngine::getModelCameraReverse() { return modelCameraReverse; }

/**
    \brief Returns the state of the ship camera view vector reverse mode.

    \param rev --- False to have the camera point forward and True for the
   camera to point backward.
*/

void GraphicsEngine::setModelCameraReverse(bool rev) {
  modelCameraReverse = rev;
}

/**
    \brief Sets the background color for the viewer.

    - 0: Starfield background.
    - 1: Black.
    - 2: White.
    - 3: Color selection dialog.

    \param mode --- mode selection code.

*/

void GraphicsEngine::setBackground(int mode) {
  if (mode == 0)
    drawStarSphere = true;

  if (mode == 1) {
    glClearColor(0, 0, 0, 1);
    drawStarSphere = false;
  }

  if (mode == 2) {
    glClearColor(1, 1, 1, 1);
    drawStarSphere = false;
  }

  if (mode == 3) {
    unsigned char ResultRGB[3];
    unsigned char DefaultRGB[3] = {0, 0, 0};

    char const *result = tinyfd_colorChooser("Choose Background Color",
                                             "#000000", DefaultRGB, ResultRGB);

    if (result != NULL) {
      double r = (int)ResultRGB[0];
      double g = (int)ResultRGB[1];
      double b = (int)ResultRGB[2];
      r /= 255;
      g /= 255;
      b /= 255;

      glClearColor(r, g, b, 1);
      drawStarSphere = false;
    }
  }
}

/**
    \brief Takes dialog input of an obj filename and loads the model.

*/

void GraphicsEngine::loadModel() {
  char const *lFilterPatterns[1] = {"*.obj"};
  char *retcharstr = tinyfd_openFileDialog("Input OBJ file...", NULL, 1,
                                           lFilterPatterns, "Obj Files", 0);

  if (retcharstr == NULL)
    return;

  std::string retstr(retcharstr);

  if (retstr == "")
    return;

  std::size_t found = retstr.find_last_of("/\\");
  modelPath = retstr.substr(0, found + 1);
  modelFile = retstr.substr(found + 1);

  objmodel.clearData();
  bool success = objmodel.Load(modelPath, modelFile);

  modelScaleFactor = 3;
  modelTextureRatio = 0.3;

  if (!success)
    tinyfd_messageBox("Model Load Error",
                      "There was an error in the loading of the model.", "ok",
                      "error", 1);
}

/**
    \brief Sets the drawing of the normal vectors.

    \param b --- boolean for drawing the normal vectors.

*/

void GraphicsEngine::setDrawNormals(bool b) { drawNormals = b; }

/**
    \brief Gets the state for the drawing of the normal vectors.

*/

bool GraphicsEngine::getDrawNormals() { return drawNormals; }

/**
    \brief Toggles the drawing of the normal vectors.

*/

void GraphicsEngine::toggleDrawNormals() { drawNormals = !drawNormals; }

/**
    \brief Sets the drawing scale of the normal vectors.

    \param s --- scale for drawing the normal vectors.

*/

void GraphicsEngine::setNormalScale(float s) {
  if (s < 0)
    s = 0;

  vecscale = s;
}

/**
    \brief Gets the scale of the normal vectors.

*/

float GraphicsEngine::getNormalScale() { return vecscale; }
