#include "GraphicsEngine.h"

/**
\file GraphicsEngine.cpp
\brief Main graphics driver for the program.

This class extends sf::RenderWindow.

\author    Don Spickler
\version   1.2
\date      3/3/2018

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
  glClearColor(1, 1, 1, 1);
  pot.scaleObj(6);
  pot.load(0, 2, 3);

  sphere.createSphereOBJ(1, 10, 10);
  sphere.load(0, 1, 2, 3);

  torus.createTorusOBJ(2, 4, 10, 10);
  graphictorus.createTorusOBJ(2, 4, 25, 25);
  graphictorus.load(0, 1, 2, 3);

  water.createTessellatedWallOBJ(2000, 2000, 500, 500);
  water.LoadDataToGraphicsCard(0, 1, 2, 3);

  blocklevels = 20;
  mode = GL_FILL;
  glEnable(GL_DEPTH_TEST);

  //    SphericalCameraYCenter = 0;

  CMSphere.createSphereOBJ(1000, 20, 20);
  CMSphere.load(0, 1, 2, 3);

  restitution = 0.5;
  InitPhysics();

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

  verticalSync = true;
  setVerticalSync(verticalSync);

  float inten = 0.4;
  for (int i = 0; i < 3; i++)
    lt[i].setLight(true, 30.0, 30.0, 30.0, 1.0, -1.0, -1.0, -1.0, 0.0, 0.0, 0.0,
                   1.0, inten, inten, inten, 1.0, inten, inten, inten, 1.0,
                   180.0, 0.0, 1.0, 0.0, 0.0);

  LoadLights(lt, "Lt", 3);
  loadMaterial(mat);
  glUniform1i(glGetUniformLocation(program, "numLights"), 3);

  glm::vec4 GlobalAmbient(0.2, 0.2, 0.2, 1);
  glUniform4fv(glGetUniformLocation(program, "GlobalAmbient"), 1,
               glm::value_ptr(GlobalAmbient));

  LtPos[0].setTheta(100);
  LtPos[0].setPsi(45);
  LtPos[0].setR(1500);

  LtPos[1].setTheta(200);
  LtPos[1].setPsi(45);
  LtPos[1].setR(2000);

  LtPos[2].setTheta(300);
  LtPos[2].setPsi(30);
  LtPos[2].setR(2000);

  for (int i = 0; i < 3; i++) {
    lt[i].setPosition(glm::vec4(LtPos[i].getPosition(), 1.0));
    lt[i].setSpotDirection(-LtPos[i].getPosition());
  }

  LoadLights(lt, "Lt", 3);
  turnLightsOn("Lt", 3);

  sf::Image texture;
  std::string filename;
  glGenTextures(10, texID);

  for (int i = 0; i < 5; i++) {
    if (i == 0)
      filename = "Textures/grass4.bmp";
    else if (i == 1)
      filename = "Textures/rock1.bmp";
    else if (i == 2)
      filename = "Textures/stonewall1.jpg";
    else if (i == 3)
      filename = "Textures/wood14.jpg";
    else if (i == 4)
      filename = "Textures/metal024.bmp";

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

  if (!texture.loadFromFile("Textures/skybox_right.jpg"))
    std::cerr << "Could not load texture: skybox_right.jpg" << std::endl;
  glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());

  if (!texture.loadFromFile("Textures/skybox_left.jpg"))
    std::cerr << "Could not load texture: skybox_left.jpg" << std::endl;
  glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_X, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());

  if (!texture.loadFromFile("Textures/skybox_bottom.jpg"))
    std::cerr << "Could not load texture: skybox_bottom.jpg" << std::endl;
  glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_Y, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());

  if (!texture.loadFromFile("Textures/skybox_top.jpg"))
    std::cerr << "Could not load texture: skybox_top.jpg" << std::endl;
  glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());

  if (!texture.loadFromFile("Textures/skybox_front.jpg"))
    std::cerr << "Could not load texture: skybox_front.jpg" << std::endl;
  glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_Z, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());

  if (!texture.loadFromFile("Textures/skybox_back.jpg"))
    std::cerr << "Could not load texture: skybox_back.jpg" << std::endl;
  glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_Z, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());

  glGenerateMipmap(GL_TEXTURE_CUBE_MAP);

  // Make it the active window for OpenGL calls, resize to set projection
  // matrix.
  setActive();
  resize();
}

/**
\brief Destructor

Call to ExitPhysics to clean up the object allocation.

*/

GraphicsEngine::~GraphicsEngine() { ExitPhysics(); }

/**
\brief The function responsible for drawing to the OpenGL frame buffer.

This function clears the screen, runs through the set of all Collision Objects,
extracts their transformation, applies the transformation, calculates and
applies the normal transformations, and calls the draw functions of the box and
sphere.

*/

void GraphicsEngine::display() {
  if (!dynamicsWorld)
    return;

  UpdateScene();

  //  Let YPR camera track fps.
  yprcamera->trackSpeed();

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glm::mat4 view = yprcamera->lookAt();
  glm::vec3 eye = yprcamera->getPosition();

  glUseProgram(CMprogram);
  glUniformMatrix4fv(glGetUniformLocation(CMprogram, "PVM"), 1, GL_FALSE,
                     glm::value_ptr(projection * view));

  CMSphere.draw();

  glUseProgram(program);

  glUniform3fv(glGetUniformLocation(program, "eye"), 1, glm::value_ptr(eye));

  // Calculate the PV matrix, eases the calculation per object.
  // glm::mat4 PV = projection*view;
  btScalar m[16];
  btTransform trans;

  turnTexturesOff("useTexture", 10);
  loadMaterial(Materials::bluePlastic);

  glm::mat4 watermodel = glm::mat4(1.0);
  watermodel = glm::translate(watermodel, glm::vec3(0, 1, 0));
  watermodel = glm::rotate(watermodel, -90 * degf, glm::vec3(1, 0, 0));

  loadMatrices(projection, view, watermodel, PVMLoc, ModelLoc, NormalLoc);

  // glUniformMatrix4fv(PVMLoc, 1, GL_FALSE, glm::value_ptr(PV*watermodel));
  // glUniformMatrix4fv(ModelLoc, 1, GL_FALSE, glm::value_ptr(watermodel));

  // Create the Normal Transformation matrix
  // glm::mat3 nM(watermodel);
  // glm::mat3 normalMatrix = glm::transpose(glm::inverse(nM));
  // glUniformMatrix3fv(NormalLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));
  water.draw();

  for (int i = 0; i < dynamicsWorld->getNumCollisionObjects(); i++) {
    // Get the object, its shape, and upcast it to a btRigidBody.
    btCollisionObject *obj = dynamicsWorld->getCollisionObjectArray()[i];
    btCollisionShape *bodyshape = obj->getCollisionShape();
    btRigidBody *body = btRigidBody::upcast(obj);

    // Do not process the camera object.
    if (yprcamera != body)
      if (body && body->getMotionState()) {
        // Get current transformation of the object.
        body->getMotionState()->getWorldTransform(trans);
        trans.getOpenGLMatrix(m);
        glm::mat4 objmodel = glm::make_mat4(m);

        std::string bodyname = ((TypedRigidBody *)body)->getName();

        if (bodyname == "Ground") {
          loadMaterial(Materials::greenPlastic);

          turnTexturesOff("useTexture", 10);
          turnTextureOn("useTexture", 1);

          loadMatrices(projection, view, glm::mat3(1.0), PVMLoc, ModelLoc,
                       NormalLoc);

          // glUniformMatrix4fv(PVMLoc, 1, GL_FALSE, glm::value_ptr(PV));
          textrans = glm::scale(glm::mat4(1.0), glm::vec3(5, 5, 5));
          glUniformMatrix4fv(texTransLoc, 1, GL_FALSE,
                             glm::value_ptr(textrans));
          // glUniformMatrix3fv(NormalLoc, 1, GL_FALSE,
          // glm::value_ptr(glm::mat3(1.0)));

          groundModel.draw();
        } else if (bodyname == "Base") {
          loadMaterial(Materials::pearl);
          turnTexturesOff("useTexture", 10);
          turnTextureOn("useTexture", 2);

          const btBoxShape *boxShape =
              static_cast<const btBoxShape *>(bodyshape);
          btVector3 halfExtent = boxShape->getHalfExtentsWithMargin();
          btScalar x = 2 * halfExtent[0];
          btScalar y = 2 * halfExtent[1];
          btScalar z = 2 * halfExtent[2];

          textrans = glm::scale(glm::mat4(1.0), glm::vec3(2, 4, 2));

          glm::mat4 scalemodel = glm::scale(objmodel, glm::vec3(x, y, z));
          loadMatrices(projection, view, scalemodel, PVMLoc, ModelLoc,
                       NormalLoc);

          // glUniformMatrix4fv(PVMLoc, 1, GL_FALSE,
          // glm::value_ptr(PV*scalemodel));

          // Create the Normal Transformation matrix
          // glm::mat3 nM(scalemodel);
          // glm::mat3 normalMatrix = glm::transpose(glm::inverse(nM));
          // glUniformMatrix3fv(NormalLoc, 1, GL_FALSE,
          // glm::value_ptr(normalMatrix));
          glUniformMatrix4fv(texTransLoc, 1, GL_FALSE,
                             glm::value_ptr(textrans));

          cube.draw();
        } else if (bodyname == "Stick") {
          loadMaterial(Materials::pearl);
          turnTexturesOff("useTexture", 10);
          turnTextureOn("useTexture", 3);

          const btBoxShape *boxShape =
              static_cast<const btBoxShape *>(bodyshape);
          btVector3 halfExtent = boxShape->getHalfExtentsWithMargin();
          btScalar x = 2 * halfExtent[0];
          btScalar y = 2 * halfExtent[1];
          btScalar z = 2 * halfExtent[2];

          textrans = glm::scale(glm::mat4(1.0), glm::vec3(1, 1, 1));

          glm::mat4 scalemodel = glm::scale(objmodel, glm::vec3(x, y, z));
          loadMatrices(projection, view, scalemodel, PVMLoc, ModelLoc,
                       NormalLoc);

          // glUniformMatrix4fv(PVMLoc, 1, GL_FALSE,
          // glm::value_ptr(PV*scalemodel));

          // Create the Normal Transformation matrix
          // glm::mat3 nM(scalemodel);
          // glm::mat3 normalMatrix = glm::transpose(glm::inverse(nM));
          // glUniformMatrix3fv(NormalLoc, 1, GL_FALSE,
          // glm::value_ptr(normalMatrix));
          glUniformMatrix4fv(texTransLoc, 1, GL_FALSE,
                             glm::value_ptr(textrans));

          cube.draw();
        } else if (bodyname == "Cube" || bodyname == "Box") {
          loadMaterial(Materials::pearl);
          turnTexturesOff("useTexture", 10);
          turnTextureOn("useTexture", 4);

          const btBoxShape *boxShape =
              static_cast<const btBoxShape *>(bodyshape);
          btVector3 halfExtent = boxShape->getHalfExtentsWithMargin();
          btScalar x = 2 * halfExtent[0];
          btScalar y = 2 * halfExtent[1];
          btScalar z = 2 * halfExtent[2];

          textrans = glm::scale(glm::mat4(1.0), glm::vec3(1, 1, 1));

          glm::mat4 scalemodel = glm::scale(objmodel, glm::vec3(x, y, z));
          loadMatrices(projection, view, scalemodel, PVMLoc, ModelLoc,
                       NormalLoc);

          // glUniformMatrix4fv(PVMLoc, 1, GL_FALSE,
          // glm::value_ptr(PV*scalemodel));

          // Create the Normal Transformation matrix
          // glm::mat3 nM(scalemodel);
          // glm::mat3 normalMatrix = glm::transpose(glm::inverse(nM));
          // glUniformMatrix3fv(NormalLoc, 1, GL_FALSE,
          // glm::value_ptr(normalMatrix));
          glUniformMatrix4fv(texTransLoc, 1, GL_FALSE,
                             glm::value_ptr(textrans));

          cube.draw();
        } else if (bodyname == "Sphere") {
          turnTexturesOff("useTexture", 10);
          loadMaterial(Materials::brass);

          const btSphereShape *sphereShape =
              static_cast<const btSphereShape *>(bodyshape);
          float radius =
              sphereShape->getMargin(); // radius doesn't include the margin, so
                                        // draw with margin

          glm::mat4 scalemodel =
              glm::scale(objmodel, glm::vec3(radius, radius, radius));
          loadMatrices(projection, view, scalemodel, PVMLoc, ModelLoc,
                       NormalLoc);

          // glUniformMatrix4fv(PVMLoc, 1, GL_FALSE,
          // glm::value_ptr(PV*scalemodel));

          // Create the Normal Transformation matrix
          // glm::mat3 nM(scalemodel);
          // glm::mat3 normalMatrix = glm::transpose(glm::inverse(nM));
          // glUniformMatrix3fv(NormalLoc, 1, GL_FALSE,
          // glm::value_ptr(normalMatrix));

          sphere.draw();
        } else {
          turnTexturesOff("useTexture", 10);
          loadMatrices(projection, view, objmodel, PVMLoc, ModelLoc, NormalLoc);

          // glUniformMatrix4fv(PVMLoc, 1, GL_FALSE,
          // glm::value_ptr(PV*objmodel));

          // Create the Normal Transformation matrix
          // glm::mat3 nM(objmodel);
          // glm::mat3 normalMatrix = glm::transpose(glm::inverse(nM));
          // glUniformMatrix3fv(NormalLoc, 1, GL_FALSE,
          // glm::value_ptr(normalMatrix));

          if (bodyname == "Torus") {
            loadMaterial(Materials::polishedBronze);
            graphictorus.draw();
          } else if (bodyname == "Teapot") {
            loadMaterial(Materials::copper);
            pot.draw();
          }
        }
      }
    //}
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
                                0.1f, 1500.0f);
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
\brief Returns a pointer to the yaw-pitch-roll camera.

*/

btYPRCamera *GraphicsEngine::getYPRCamera() { return yprcamera; }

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
\param num --- Number of lights to turn on.

*/

void GraphicsEngine::turnLightsOff(std::string name, int num) {
  for (int i = 0; i < num; i++)
    turnLightOff(name.c_str(), i);
}

/**
\brief Initializes the physics engine and loads in the basic objects.

*/

void GraphicsEngine::InitPhysics() {
  // Setup the engine.
  collisionConfiguration = new btDefaultCollisionConfiguration();
  dispatcher = new btCollisionDispatcher(collisionConfiguration);
  overlappingPairCache = new btDbvtBroadphase();
  solver = new btSequentialImpulseConstraintSolver;
  dynamicsWorld = new btDiscreteDynamicsWorld(dispatcher, overlappingPairCache,
                                              solver, collisionConfiguration);
  dynamicsWorld->setGravity(btVector3(0, -50, 0));

  groundModel.createMidpointDisplacementOBJ(64, -200, 200, -200, 200, 0, 50, 1,
                                            1.2);
  groundModel.reverseNormals();
  btTriangleMesh *data = new btTriangleMesh();
  groundModel.btLoadTriangleMesh(data);
  groundModel.load(0, 1, 2, 3);
  btBvhTriangleMeshShape *ground = new btBvhTriangleMeshShape(data, true, true);
  collisionShapes.push_back(ground);

  btTransform groundTransform;
  groundTransform.setIdentity();
  groundTransform.setOrigin(btVector3(0, 0, 0));
  btScalar mass(0.);
  btVector3 localInertia(0, 0, 0);

  btDefaultMotionState *myMotionState =
      new btDefaultMotionState(groundTransform);
  btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, myMotionState, ground,
                                                  localInertia);

  TypedRigidBody *body = new TypedRigidBody(rbInfo, "Ground");

  body->setRestitution(restitution);
  body->setFriction(0.5);
  body->setRollingFriction(0.5);

  dynamicsWorld->addRigidBody(body);
  groundObj = body;

  float midmax = groundModel.getMax(1, 28, 36, 28, 36); // 64 grid
  float midmin = groundModel.getMin(1);
  float blocksize = 8.0 * 200.0 / 64.0;
  if (midmax < 0)
    midmax = -midmax;
  if (midmin > 0)
    midmin = -midmin;
  addBox(0, midmax - (midmax - midmin) / 2 + 2, 0, blocksize,
         (midmax - midmin) / 2, blocksize, 0, "Base");

  for (int j = 0; j < blocklevels; j++) {
    for (int i = 0; i < 4; i++) {
      btCollisionShape *colShape;

      if (j % 2 == 0)
        colShape = new btBoxShape(btVector3(2, 2, 20));
      else
        colShape = new btBoxShape(btVector3(20, 2, 2));

      collisionShapes.push_back(colShape);
      btTransform startTransform;
      startTransform.setIdentity();

      btScalar mass(3.f);
      btVector3 localInertia(0, 0, 0);
      colShape->calculateLocalInertia(mass, localInertia);

      if (j % 2 == 0)
        startTransform.setOrigin(btVector3(10 * i - 15, midmax + 4 * j + 4, 0));
      else
        startTransform.setOrigin(btVector3(0, midmax + 4 * j + 4, 10 * i - 15));

      btDefaultMotionState *myMotionState =
          new btDefaultMotionState(startTransform);
      btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, myMotionState,
                                                      colShape, localInertia);
      TypedRigidBody *body = new TypedRigidBody(rbInfo, "Stick");

      body->setRestitution(0.3);
      body->setFriction(0.7);
      body->setRollingFriction(0.5);

      dynamicsWorld->addRigidBody(body);
    }
  }

  for (int i = 0; i < 5; i++) {
    btCollisionShape *colShape;
    colShape = new btBoxShape(btVector3(20 - 4 * i, 2, 20 - 4 * i));
    collisionShapes.push_back(colShape);
    btTransform startTransform;
    startTransform.setIdentity();
    btScalar mass(3.f);

    btVector3 localInertia(0, 0, 0);
    colShape->calculateLocalInertia(mass, localInertia);

    startTransform.setOrigin(
        btVector3(0, midmax + 4 * (blocklevels + 1) + 4 * i, 0));
    btDefaultMotionState *myMotionState =
        new btDefaultMotionState(startTransform);
    btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, myMotionState,
                                                    colShape, localInertia);

    TypedRigidBody *body = new TypedRigidBody(rbInfo, "Stick");

    body->setRestitution(0.0);
    body->setFriction(1.0);
    body->setRollingFriction(1.0);

    dynamicsWorld->addRigidBody(body);
  }

  //  Add the camera, the camera is a dynamic rigid body
  yprcamera = new btYPRCamera();
  collisionShapes.push_back(yprcamera->getCollisionShape());
  dynamicsWorld->addRigidBody(yprcamera);

  //  Adding to dynamicsWorld seems to reset the gravity of the rigidBody.
  yprcamera->setGravity(btVector3(0, 0, 0));
  yprcamera->setMass(1000000.0);
  ResetCamera();
}

/**
\brief Returns the number of objects in the set of Collision Objects.

*/

int GraphicsEngine::getNumObjects() {
  return dynamicsWorld->getNumCollisionObjects();
}

/**
\brief Removes all physics objects from memory.

*/

void GraphicsEngine::ExitPhysics() {
  // Remove the rigid bodies from the dynamics world and delete them
  for (int i = dynamicsWorld->getNumCollisionObjects() - 1; i >= 0; i--) {
    btCollisionObject *obj = dynamicsWorld->getCollisionObjectArray()[i];
    btRigidBody *body = btRigidBody::upcast(obj);
    if (body && body->getMotionState()) {
      delete body->getMotionState();
    }
    dynamicsWorld->removeCollisionObject(obj);
    delete obj;
  }

  // Delete collision shapes
  for (int j = 0; j < collisionShapes.size(); j++) {
    btCollisionShape *shape = collisionShapes[j];
    collisionShapes[j] = 0;
    delete shape;
  }

  // Delete dynamics world
  delete dynamicsWorld;

  // Delete solver
  delete solver;

  // Delete broadphase
  delete overlappingPairCache;

  // Delete dispatcher
  delete dispatcher;

  // Delete configuration
  delete collisionConfiguration;
}

/**
\brief Removes all physics objects from memory, then loads in the starting
configuration. Note that the camera position is not altered.

*/

void GraphicsEngine::ResetScene() {
  btVector3 campos = yprcamera->getbtPosition();
  btVector3 camview = yprcamera->getbtView();
  btVector3 camup = yprcamera->getbtUpVector();
  ExitPhysics();
  InitPhysics();
  yprcamera->setPosition(campos);
  yprcamera->setView(camview);
  yprcamera->setUp(camup);
}

/**
\brief Resets the position of the camera.

*/

void GraphicsEngine::ResetCamera() {
  float midmax = groundModel.getMax(1, 28, 36, 28, 36);
  yprcamera->PositionCamera(100, 100, 100, -100,
                            -100 + 2 * blocklevels + midmax + 2, -100, 0, 1, 0);
}

/**
\brief Adds in a single cube into the World.

*/

void GraphicsEngine::addCube() {
  btRigidBody *box = addBox(randfRange(-10, 10), randfRange(150, 200),
                            randfRange(-10, 10), 2, 2, 2, 1, "Cube");
  box->setAngularVelocity(
      btVector3(randfRange(-10, 10), randfRange(-10, 10), randfRange(-10, 10)));
}

/**
\brief Adds in a single torus into the World.

*/

void GraphicsEngine::addTorus() {
  btConvexHullShape *torusPts = new btConvexHullShape();
  torus.btLoadConvexHull(torusPts);
  collisionShapes.push_back(torusPts);

  btTransform startTransform;
  startTransform.setIdentity();
  btScalar mass(1.f);
  btVector3 localInertia(0, 0, 0);
  torusPts->calculateLocalInertia(mass, localInertia);

  startTransform.setOrigin(btVector3(randfRange(-10, 10), randfRange(150, 200),
                                     randfRange(-10, 10)));

  btDefaultMotionState *myMotionState =
      new btDefaultMotionState(startTransform);
  btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, myMotionState, torusPts,
                                                  localInertia);
  TypedRigidBody *body = new TypedRigidBody(rbInfo, "Torus");

  body->setRestitution(restitution);
  body->setFriction(0.7);
  body->setRollingFriction(0.7);
  body->setAngularVelocity(
      btVector3(randfRange(-10, 10), randfRange(-10, 10), randfRange(-10, 10)));

  dynamicsWorld->addRigidBody(body);
}

/**
\brief Adds in a single torus into the World.

*/

void GraphicsEngine::FireRandomTorus() {
  btConvexHullShape *torusPts = new btConvexHullShape();
  torus.btLoadConvexHull(torusPts);
  collisionShapes.push_back(torusPts);

  btTransform startTransform;
  startTransform.setIdentity();
  btScalar mass(1.f);
  btVector3 localInertia(0, 0, 0);
  torusPts->calculateLocalInertia(mass, localInertia);

  float ang = randfRange(0, 2 * PI);
  btScalar x = 300 * cos(ang);
  btScalar z = 300 * sin(ang);
  btScalar y = randfRange(25, 75);
  btScalar norm = sqrt(x * x + y * y + z * z);

  startTransform.setOrigin(btVector3(x, 25, z));

  btDefaultMotionState *myMotionState =
      new btDefaultMotionState(startTransform);
  btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, myMotionState, torusPts,
                                                  localInertia);
  TypedRigidBody *body = new TypedRigidBody(rbInfo, "Torus");

  body->setRestitution(restitution);
  body->setFriction(0.7);
  body->setRollingFriction(0.7);
  body->setAngularVelocity(
      btVector3(randfRange(-10, 10), randfRange(-10, 10), randfRange(-10, 10)));
  body->setLinearVelocity(300.0 / norm * btVector3(-x, y, -z));

  dynamicsWorld->addRigidBody(body);
}

/**
\brief Adds in a single teapot into the World.

*/

void GraphicsEngine::addTeapot() {
  btConvexHullShape *potmesh = new btConvexHullShape();
  pot.btLoadConvexHull(potmesh);
  collisionShapes.push_back(potmesh);

  btTransform startTransform;
  startTransform.setIdentity();
  btScalar mass(1.f);
  btVector3 localInertia(0, 0, 0);
  potmesh->calculateLocalInertia(mass, localInertia);

  startTransform.setOrigin(btVector3(randfRange(-10, 10), randfRange(150, 200),
                                     randfRange(-10, 10)));

  btDefaultMotionState *myMotionState =
      new btDefaultMotionState(startTransform);
  btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, myMotionState, potmesh,
                                                  localInertia);
  TypedRigidBody *body = new TypedRigidBody(rbInfo, "Teapot");

  body->setRestitution(restitution);
  body->setFriction(0.7);
  body->setRollingFriction(0.7);
  body->setAngularVelocity(
      btVector3(randfRange(-10, 10), randfRange(-10, 10), randfRange(-10, 10)));

  dynamicsWorld->addRigidBody(body);
}

/**
\brief Adds in a single teapot into the World.

*/

void GraphicsEngine::FireRandomTeapot() {
  btConvexHullShape *potmesh = new btConvexHullShape();
  pot.btLoadConvexHull(potmesh);
  collisionShapes.push_back(potmesh);

  btTransform startTransform;
  startTransform.setIdentity();
  btScalar mass(1.f);
  btVector3 localInertia(0, 0, 0);
  potmesh->calculateLocalInertia(mass, localInertia);

  float ang = randfRange(0, 2 * PI);
  btScalar x = 300 * cos(ang);
  btScalar z = 300 * sin(ang);
  btScalar y = randfRange(25, 75);
  btScalar norm = sqrt(x * x + y * y + z * z);

  startTransform.setOrigin(btVector3(x, 25, z));

  btDefaultMotionState *myMotionState =
      new btDefaultMotionState(startTransform);
  btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, myMotionState, potmesh,
                                                  localInertia);
  TypedRigidBody *body = new TypedRigidBody(rbInfo, "Teapot");

  body->setRestitution(restitution);
  body->setFriction(0.7);
  body->setRollingFriction(0.7);
  body->setAngularVelocity(
      btVector3(randfRange(-10, 10), randfRange(-10, 10), randfRange(-10, 10)));
  body->setLinearVelocity(300.0 / norm * btVector3(-x, y, -z));

  dynamicsWorld->addRigidBody(body);
}

/**
\brief Adds in a single sphere into the World.

*/

void GraphicsEngine::addSphere() {
  btRigidBody *sphere = addSphere(randfRange(-10, 10), randfRange(150, 200),
                                  randfRange(-10, 10), 2, 1, "Sphere");
  sphere->setAngularVelocity(
      btVector3(randfRange(-10, 10), randfRange(-10, 10), randfRange(-10, 10)));
}

/**
\brief Returns the elapsed time of the bt_clock.

*/

btScalar GraphicsEngine::getDeltaTimeMicroseconds() {
  btScalar dt = (btScalar)bt_clock.getTimeMicroseconds();
  bt_clock.reset();
  return dt;
}

/**
\brief Returns the elapsed time of the bt_clocktotal.

*/

btScalar GraphicsEngine::getTimeMicroseconds() {
  btScalar t = (btScalar)bt_clocktotal.getTimeMicroseconds();
  return t;
}

/**
\brief Adds a single box into the World.

\param cx --- X coordinate of the center of the box.
\param cy --- Y coordinate of the center of the box.
\param cz --- Z coordinate of the center of the box.
\param xhe --- Half extent in the x direction.
\param yhe --- Half extent in the y direction.
\param zhe --- Half extent in the z direction.
\param m --- Mass of the box.
\param name --- Name of the object.

*/

btRigidBody *GraphicsEngine::addBox(float cx, float cy, float cz, float xhe,
                                    float yhe, float zhe, float m,
                                    std::string name) {
  btCollisionShape *colShape = new btBoxShape(btVector3(xhe, yhe, zhe));
  collisionShapes.push_back(colShape);

  btTransform startTransform;
  startTransform.setIdentity();
  btScalar mass(m);

  btVector3 localInertia(0, 0, 0);
  if (m > 0)
    colShape->calculateLocalInertia(mass, localInertia);

  startTransform.setOrigin(btVector3(cx, cy, cz));

  btDefaultMotionState *myMotionState =
      new btDefaultMotionState(startTransform);
  btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, myMotionState, colShape,
                                                  localInertia);
  rbInfo.m_restitution = restitution;
  TypedRigidBody *body = new TypedRigidBody(rbInfo, name);

  body->setRestitution(restitution);
  body->setFriction(0.7);
  body->setRollingFriction(0.7);
  body->setActivationState(DISABLE_DEACTIVATION);

  dynamicsWorld->addRigidBody(body);
  return body;
}

/**
\brief Adds a single sphere into the World.

\param cx --- X coordinate of the center of the sphere.
\param cy --- Y coordinate of the center of the sphere.
\param cz --- Z coordinate of the center of the sphere.
\param rad --- radius of the sphere.
\param m --- Mass of the sphere.
\param name --- Name of the object.

*/

btRigidBody *GraphicsEngine::addSphere(float cx, float cy, float cz, float rad,
                                       float m, std::string name) {
  btCollisionShape *colShape = new btSphereShape(btScalar(rad));
  collisionShapes.push_back(colShape);

  btTransform startTransform;
  startTransform.setIdentity();
  btScalar mass(m);

  btVector3 localInertia(0, 0, 0);
  if (m > 0)
    colShape->calculateLocalInertia(mass, localInertia);

  startTransform.setOrigin(btVector3(cx, cy, cz));

  btDefaultMotionState *myMotionState =
      new btDefaultMotionState(startTransform);
  btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, myMotionState, colShape,
                                                  localInertia);
  rbInfo.m_restitution = restitution;
  TypedRigidBody *body = new TypedRigidBody(rbInfo, name);

  body->setRestitution(restitution);
  body->setFriction(0.5);
  body->setRollingFriction(.2);
  body->setActivationState(DISABLE_DEACTIVATION);

  dynamicsWorld->addRigidBody(body);
  return body;
}

/**
\brief Fires a single sphere from just below the camera.

*/

void GraphicsEngine::FireSphere() {
  btVector3 pos = yprcamera->getbtPosition();
  btVector3 view = 2 * yprcamera->getbtView();
  btRigidBody *sphere =
      addSphere(pos.getX() + view.getX(), pos.getY() - 4 + view.getY(),
                pos.getZ() + view.getZ(), 2, 1);
  sphere->setLinearVelocity(100 * view);
}

/**
\brief Fires a single sphere from a random point on a circle of radius 300.

*/

void GraphicsEngine::FireRandomSphere() {
  float ang = randfRange(0, 2 * PI);
  btScalar x = 300 * cos(ang);
  btScalar z = 300 * sin(ang);
  btScalar y = randfRange(25, 75);
  btRigidBody *sphere = addSphere(x, 25, z, 2, 1);
  btScalar norm = sqrt(x * x + y * y + z * z);
  sphere->setLinearVelocity(300.0 / norm * btVector3(-x, y, -z));
}

/**
\brief Fires a single box from just below the camera.

*/

void GraphicsEngine::FireBox() {
  btVector3 pos = yprcamera->getbtPosition();
  btVector3 view = 2 * yprcamera->getbtView();
  btRigidBody *box =
      addBox(pos.getX() + view.getX(), pos.getY() - 4 + view.getY(),
             pos.getZ() + view.getZ(), 2, 2, 2, 1);
  box->setLinearVelocity(100 * view);
  box->setAngularVelocity(
      btVector3(randfRange(-10, 10), randfRange(-10, 10), randfRange(-10, 10)));
}

/**
\brief Fires a single box from a random point on a circle of radius 300.

*/

void GraphicsEngine::FireRandomBox() {
  float ang = randfRange(0, 2 * PI);
  btScalar x = 300 * cos(ang);
  btScalar z = 300 * sin(ang);
  btScalar y = randfRange(25, 75);
  btRigidBody *box = addBox(x, 25, z, 2, 2, 2, 1);
  btScalar norm = sqrt(x * x + y * y + z * z);
  box->setLinearVelocity(300.0 / norm * btVector3(-x, y, -z));
  box->setAngularVelocity(
      btVector3(randfRange(-10, 10), randfRange(-10, 10), randfRange(-10, 10)));
}

/**
\brief Updates the physics object configuration.

*/

void GraphicsEngine::UpdateScene() {
  float ms = getDeltaTimeMicroseconds();

  // Step the simulation
  if (dynamicsWorld) {
    dynamicsWorld->stepSimulation(ms / 1000000.f);

    //  Prune the objects that will never return to the scene.
    for (int i = 0; i < dynamicsWorld->getNumCollisionObjects(); i++) {
      btCollisionObject *obj = dynamicsWorld->getCollisionObjectArray()[i];
      btRigidBody *body = btRigidBody::upcast(obj);

      if (body && body->getMotionState()) {
        btVector3 pos = body->getCenterOfMassPosition();
        if (pos[1] < -1000) {
          delete body->getMotionState();
          dynamicsWorld->removeCollisionObject(obj);
          delete obj;
        }
      }
    }
  }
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
