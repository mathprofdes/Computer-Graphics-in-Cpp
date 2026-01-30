#include "GraphicsEngine.h"

/**
\file GraphicsEngine.cpp
\brief Main graphics driver for the program.

This class extends sf::RenderWindow.

\author    Don Spickler
\version   1.3
\date      2/1/2018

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
  pot.LoadDataToGraphicsCard(0, 2, 3);
  sphere.resetArraySize(20, 20);

  //  Load the shaders
  program = LoadShadersFromFile("VertexShaderLightingTexture.glsl",
                                "PhongMultipleLightsAndTexture.glsl");

  if (!program) {
    std::cerr << "Could not load Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  CMprogram =
      LoadShadersFromFile("VertexShaderCubeMap.glsl", "FragmentCubeMap.glsl");

  if (!CMprogram) {
    std::cerr << "Could not load Cube Map Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  // Turn on the shader & get location of transformation matrix.
  glUseProgram(program);
  PVMLoc = glGetUniformLocation(program, "PVM");
  ModelLoc = glGetUniformLocation(program, "Model");
  NormalLoc = glGetUniformLocation(program, "NormalMatrix");
  texTransLoc = glGetUniformLocation(program, "textrans");

  // Initialize some data.
  mode = GL_FILL;
  CameraNumber = 1;
  drawAxes = GL_TRUE;
  drawLights = GL_TRUE;
  drawCubeMap = GL_TRUE;
  drawCubeFirst = GL_TRUE;

  // Set position of spherical camera
  sphcamera.setPosition(50, 30, 20);

  glEnable(GL_DEPTH_TEST);

  verticalSync = true;
  setVerticalSync(verticalSync);

  // mat = Materials::redPlastic;
  mat = Materials::bluePlastic;
  // mat = Materials::whitePlastic;

  for (int i = 0; i < 3; i++)
    lt[i].setLight(true, 30.0, 30.0, 30.0, 1.0, -1.0, -1.0, -1.0, 0.0, 0.0, 0.0,
                   1.0, 0.70, 0.70, 0.70, 1.0, 0.70, 0.70, 0.70, 1.0, 180.0,
                   0.0, 1.0, 0.0, 0.0);

  LoadLights(lt, "Lt", 3);
  loadMaterial(mat);
  glUniform1i(glGetUniformLocation(program, "numLights"), 3);

  glm::vec4 GlobalAmbient(0.2, 0.2, 0.2, 1);
  glUniform4fv(glGetUniformLocation(program, "GlobalAmbient"), 1,
               glm::value_ptr(GlobalAmbient));

  lightobj.createSphereOBJ(0.25, 7, 7);
  lightobj.LoadDataToGraphicsCard(0, 1, 2, 3);
  lightobj.setColor(1, 1, 0);
  lightobj.setDrawBorder(GL_TRUE);

  CMSphere.createSphereOBJ(400, 20, 20);
  CMSphere.LoadDataToGraphicsCard(0, 1, 2, 3);

  //    obj.createSphereOBJ(1, 20, 20);
  //    obj.createPartialSphereOBJ(1, 30, 30, -PI, PI/2, -PI/4, PI/4);
  obj.createTorusOBJ(1, 2, 25, 25);
  //    obj.createPartialTorusOBJ(1, 2, 25, 25, 0, PI/2, 0, PI);
  //    obj.createTrefoilOBJ(0.5, 1.5, 2, 0.2, 1.0, 200, 20);
  //    obj.createUmbilicTorusOBJ(100, 20);
  //    obj.createBraidedTorusOBJ(0.5, 1.25, 2, 0.2, 1.0, 200, 20);
  //    obj.createExpHornOBJ(0.5, 1, 2, 20, 20);
  //    obj.createQuadHornOBJ(0.5, 1, 2, 20, 20);
  //    obj.createHelicalTorusOBJ(1.0, 2.0, 0.2, -2*PI, 2*PI, 50, 20);
  //    obj.createMobiusOBJ(-0.5, 0.5, 30, 30);
  //    obj.createTessellatedWallOBJ(2, 2, 1, 1);
  obj.LoadDataToGraphicsCard(0, 1, 2, 3);

  LtPos[0].setTheta(145);
  LtPos[0].setPsi(45);
  LtPos[0].setR(35);

  LtPos[1].setTheta(100);
  LtPos[1].setPsi(-45);
  LtPos[1].setR(40);

  LtPos[2].setTheta(-100);
  LtPos[2].setPsi(60);
  LtPos[2].setR(40);

  model = glm::mat4(1.0);

  //  Texture transformation matrix experiments
  textrans = glm::mat4(1.0);
  //    textrans = glm::rotate(textrans, 45*degf, glm::vec3(0, 0, 1));
  //    textrans = glm::translate(textrans, glm::vec3(0.5, 0.25, 0));
  textrans = glm::scale(textrans, glm::vec3(2, 2, 1));

  sf::Image texture;
  std::string filename;

  glGenTextures(6, texID);

  for (int i = 0; i < 6; i++) {
    if (i == 0)
      filename = "Textures/metal024.bmp";
    else if (i == 1)
      filename = "Textures/Repeat-brick.jpg";
    else if (i == 2)
      filename = "Textures/amazaque.bmp";
    else if (i == 3)
      filename = "Textures/misc152.bmp";
    else if (i == 4)
      filename = "Textures/Starfield001.jpg";
    else if (i == 5)
      filename = "Textures/Starfield002.jpg";

    if (!texture.loadFromFile(filename))
      std::cerr << "Could not load texture: " << filename << std::endl;

    char arrayname[10];
    sprintf(arrayname, "tex[%d]", i);

    //  Link the texture to the shader.
    GLuint tex1_uniform_loc = glGetUniformLocation(program, arrayname);
    glUniform1i(tex1_uniform_loc, i);

    //  Load the texture into texture memory.
    glActiveTexture(GL_TEXTURE0 + i);
    glBindTexture(GL_TEXTURE_2D, texID[i]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texture.getSize().x,
                 texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                 texture.getPixelsPtr());
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                    GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  }

  glUseProgram(CMprogram);

  //  Load in Cube Map
  glActiveTexture(GL_TEXTURE0 + 10);
  glUniform1i(glGetUniformLocation(CMprogram, "cmtex"), 10);

  // Generate a new cube map texture and bind to it
  glGenTextures(1, &CubeMapTexId);
  glBindTexture(GL_TEXTURE_CUBE_MAP, CubeMapTexId);

  // Setup some parameters for texture filters and mipmapping
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

  //*
  if (!texture.loadFromFile("Textures/nvlobby_posx.bmp"))
    std::cerr << "Could not load texture: nvlobby_posx.bmp" << std::endl;
  glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());

  if (!texture.loadFromFile("Textures/nvlobby_negx.bmp"))
    std::cerr << "Could not load texture: nvlobby_negx.bmp" << std::endl;
  glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_X, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());

  if (!texture.loadFromFile("Textures/nvlobby_posy.bmp"))
    std::cerr << "Could not load texture: nvlobby_posy.bmp" << std::endl;
  glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_Y, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());

  if (!texture.loadFromFile("Textures/nvlobby_negy.bmp"))
    std::cerr << "Could not load texture: nvlobby_negy.bmp" << std::endl;
  glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());

  if (!texture.loadFromFile("Textures/nvlobby_posz.bmp"))
    std::cerr << "Could not load texture: nvlobby_posz.bmp" << std::endl;
  glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_Z, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());

  if (!texture.loadFromFile("Textures/nvlobby_negz.bmp"))
    std::cerr << "Could not load texture: nvlobby_negz.bmp" << std::endl;
  glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_Z, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());
  //*/

  /*
  if (!texture.loadFromFile("Textures/Starfield002.jpg"))
      std::cerr << "Could not load texture: Starfield002.jpg" << std::endl;

  glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X, 0, GL_RGBA, texture.getSize().x,
  texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE, texture.getPixelsPtr());
  glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_X, 0, GL_RGBA, texture.getSize().x,
  texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE, texture.getPixelsPtr());
  glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_Y, 0, GL_RGBA, texture.getSize().x,
  texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE, texture.getPixelsPtr());
  glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, 0, GL_RGBA, texture.getSize().x,
  texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE, texture.getPixelsPtr());
  glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_Z, 0, GL_RGBA, texture.getSize().x,
  texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE, texture.getPixelsPtr());
  glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_Z, 0, GL_RGBA, texture.getSize().x,
  texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE, texture.getPixelsPtr());
  //*/

  glGenerateMipmap(GL_TEXTURE_CUBE_MAP);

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

  if (drawCubeMap && drawCubeFirst) {
    glUseProgram(CMprogram);
    glUniformMatrix4fv(glGetUniformLocation(CMprogram, "PVM"), 1, GL_FALSE,
                       glm::value_ptr(projection * view));
    CMSphere.draw();
  }

  glUseProgram(program);

  for (int i = 0; i < 3; i++) {
    lt[i].setPosition(glm::vec4(LtPos[i].getPosition(), 1.0));
    lt[i].setSpotDirection(-LtPos[i].getPosition());
  }
  LoadLights(lt, "Lt", 3);

  glm::vec3 eye;
  if (CameraNumber == 1)
    eye = sphcamera.getPosition();
  else if (CameraNumber == 2)
    eye = yprcamera.getPosition();

  glUniform3fv(glGetUniformLocation(program, "eye"), 1, glm::value_ptr(eye));

  turnLightsOff("Lt", 3);
  turnTexturesOff("useTexture", 6);

  // Set axes scaling.
  glm::mat4 axesscale = glm::scale(glm::mat4(1.0), glm::vec3(10, 10, 10));
  loadMatrices(projection, view, axesscale, PVMLoc, ModelLoc, NormalLoc);

  if (drawAxes)
    coords.draw();

  loadMatrices(projection, view, model, PVMLoc, ModelLoc, NormalLoc);
  glUniformMatrix4fv(texTransLoc, 1, GL_FALSE, glm::value_ptr(textrans));

  /*
  glBlendFunc modes

  GL_ZERO
  GL_ONE
  GL_SRC_COLOR
  GL_ONE_MINUS_SRC_COLOR
  GL_DST_COLOR
  GL_ONE_MINUS_DST_COLOR
  GL_SRC_ALPHA
  GL_ONE_MINUS_SRC_ALPHA
  GL_DST_ALPHA
  GL_ONE_MINUS_DST_ALPHA
  GL_CONSTANT_COLOR
  GL_ONE_MINUS_CONSTANT_COLOR
  GL_CONSTANT_ALPHA
  GL_ONE_MINUS_CONSTANT_ALPHA
  GL_SRC_ALPHA_SATURATE
  */

  /*
  glBlendEquation Modes

  GL_FUNC_ADD (the default)
  GL_FUNC_SUBTRACT
  GL_FUNC_REVERSE_SUBTRACT
  GL_MIN
  GL_MAX
  */

  // glBlendColor(1,0,0,1);

  glEnable(GL_BLEND);
  glBlendEquation(GL_FUNC_ADD);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  // Set the global alpha value for blending in the shader.
  glUniform1i(glGetUniformLocation(program, "useGlobalAlpha"), true);
  glUniform1f(glGetUniformLocation(program, "alpha"), 0.5);

  turnLightsOn("Lt", 3);

  model = glm::scale(glm::mat4(1.0), glm::vec3(10, 10, 10));
  loadMatrices(projection, view, model, PVMLoc, ModelLoc, NormalLoc);

  loadMaterial(Materials::redPlastic);
  // turnTextureOn("useTexture", 1);
  // turnTextureOn("useTexture", 2);

  // pot.draw();
  // obj.draw();
  plane.draw();

  glDisable(GL_BLEND);
  glm::mat4 sphmodel = glm::translate(glm::mat4(1.0), glm::vec3(0, 0, 3));
  sphmodel = glm::scale(sphmodel, glm::vec3(2, 2, 2));
  loadMatrices(projection, view, sphmodel, PVMLoc, ModelLoc, NormalLoc);
  loadMaterial(Materials::brass);
  sphere.draw();
  glEnable(GL_BLEND);

  loadMaterial(Materials::bluePlastic);
  glm::mat4 model2 = glm::translate(glm::mat4(1.0), glm::vec3(0, 0, 6));
  loadMatrices(projection, view, model2 * model, PVMLoc, ModelLoc, NormalLoc);
  plane.draw();

  loadMaterial(Materials::greenPlastic);
  model2 = glm::translate(glm::mat4(1.0), glm::vec3(0, 0, 12));
  loadMatrices(projection, view, model2 * model, PVMLoc, ModelLoc, NormalLoc);
  plane.draw();

  loadMaterial(Materials::polishedGold);
  model2 = glm::translate(glm::mat4(1.0), glm::vec3(0, 0, -6));
  loadMatrices(projection, view, model2 * model, PVMLoc, ModelLoc, NormalLoc);
  plane.draw();

  glDisable(GL_BLEND);

  turnLightsOff("Lt", 3);
  turnTexturesOff("useTexture", 6);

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

  if (drawCubeMap && !drawCubeFirst) {
    glUseProgram(CMprogram);
    glUniformMatrix4fv(glGetUniformLocation(CMprogram, "PVM"), 1, GL_FALSE,
                       glm::value_ptr(projection * view));
    CMSphere.draw();
  }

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
\brief Sets the boolean to draw the axes or not.

\param b --- Draws the axes if true and not if false.

*/

void GraphicsEngine::setDrawAxes(GLboolean b) { drawAxes = b; }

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
\brief Toggles the boolean to draw the axes or not.

*/

void GraphicsEngine::toggleDrawAxes() { drawAxes = !drawAxes; }

/**
\brief Toggles the boolean to draw the lights or not.

*/

void GraphicsEngine::toggleDrawLights() { drawLights = !drawLights; }

/**
\brief Toggles the boolean to draw the cube map or not.

*/

void GraphicsEngine::toggleDrawCubeMap() { drawCubeMap = !drawCubeMap; }

/**
\brief Toggles the boolean to draw the cube map before the other objects.

*/

void GraphicsEngine::toggleDrawCubeMapFirst() {
  drawCubeFirst = !drawCubeFirst;
}

/**
\brief Turns the first num textures off.

\param name --- The name of the boolean texture array in the shader.

\param num --- Number of textures to turn off.

*/

void GraphicsEngine::turnTexturesOff(std::string name, int num) {
  for (int i = 0; i < num; i++)
    turnTextureOff(name.c_str(), i);
}

/**
\brief Turns the ith texture off.

\param name --- The name of the boolean texture array in the shader.

\param i --- Number of the texture to turn off.

*/

void GraphicsEngine::turnTextureOff(std::string name, int i) {
  glUseProgram(program);

  const char *arrayname = name.c_str(); // array name in the shader.
  char locID[100];
  sprintf(locID, "%s[%d]", arrayname, i);
  glUniform1i(glGetUniformLocation(program, locID), false);
}

/**
\brief Turns the first num textures on.

\param name --- The name of the boolean texture array in the shader.

\param num --- Number of textures to turn on.

*/

void GraphicsEngine::turnTexturesOn(std::string name, int num) {
  for (int i = 0; i < num; i++)
    turnTextureOn(name.c_str(), i);
}

/**
\brief Turns the ith texture on.

\param name --- The name of the boolean texture array in the shader.

\param i --- Number of the texture to turn on.

*/

void GraphicsEngine::turnTextureOn(std::string name, int i) {
  glUseProgram(program);

  const char *arrayname = name.c_str(); // array name in the shader.
  char locID[100];
  sprintf(locID, "%s[%d]", arrayname, i);
  glUniform1i(glGetUniformLocation(program, locID), true);
}
