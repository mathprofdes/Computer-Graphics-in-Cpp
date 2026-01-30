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
  setSeed();
  glClearColor(1, 1, 1, 1);
  restitution = 0.75; // Bounce factor on all objects
  InitPhysics();
  sphcamera.setPosition(400, 30, 20);

  //  Load the shaders
  program = LoadShadersFromFile("VertexShaderLighting.glsl",
                                "PhongMultipleLights.glsl");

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
  glEnable(GL_DEPTH_TEST);

  wall.setDrawBorder(true);
  wall.setDrawFaces(false);

  verticalSync = true;
  setVerticalSync(verticalSync);

  mat = Materials::redPlastic;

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

  //  Create a single sphere.
  sphere.createSphereOBJ(1, 10, 10);
  sphere.load(0, 1, 2, 3);

  turnLightsOff("Lt", 10);

  LtPos[0].setTheta(45);
  LtPos[0].setPsi(45);
  LtPos[0].setR(1500);

  LtPos[1].setTheta(100);
  LtPos[1].setPsi(-45);
  LtPos[1].setR(2000);

  LtPos[2].setTheta(-100);
  LtPos[2].setPsi(60);
  LtPos[2].setR(2000);

  for (int i = 0; i < 3; i++) {
    lt[i].setPosition(glm::vec4(LtPos[i].getPosition(), 1.0));
    lt[i].setSpotDirection(-LtPos[i].getPosition());
  }

  LoadLights(lt, "Lt", 3);
  turnLightsOn("Lt", 3);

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
  getCollisions();

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glUseProgram(program);

  // Set view matrix via current camera.
  glm::mat4 view = sphcamera.lookAt();
  glm::vec3 eye = sphcamera.getPosition();
  glUniform3fv(glGetUniformLocation(program, "eye"), 1, glm::value_ptr(eye));

  btScalar m[16];
  btTransform trans;

  for (int i = 0; i < dynamicsWorld->getNumCollisionObjects(); i++) {
    // Get the object, its shape, and upcast it to a btRigidBody.
    btCollisionObject *obj = dynamicsWorld->getCollisionObjectArray()[i];
    btCollisionShape *bodyshape = obj->getCollisionShape();
    btRigidBody *body = btRigidBody::upcast(obj);

    if (body && body->getMotionState()) {
      // Get current transformation of the object.
      body->getMotionState()->getWorldTransform(trans);
      trans.getOpenGLMatrix(m);
      glm::mat4 objmodel = glm::make_mat4(m);

      std::string bodyname = ((TypedRigidBody *)body)->getName();

      if (bodyname == "Cube")
        loadMaterial(Materials::redPlastic);
      else if (bodyname == "Sphere")
        loadMaterial(Materials::bluePlastic);

      for (int k = 0; k < targetHits.size(); k++)
        if (targetHits[k] == obj)
          loadMaterial(Materials::gold);

      if (bodyname == "Wall" || bodyname == "Cube") {
        const btBoxShape *boxShape = static_cast<const btBoxShape *>(bodyshape);
        btVector3 halfExtent = boxShape->getHalfExtentsWithMargin();
        btScalar x = 2 * halfExtent[0];
        btScalar y = 2 * halfExtent[1];
        btScalar z = 2 * halfExtent[2];

        glm::mat4 scalemodel = glm::scale(objmodel, glm::vec3(x, y, z));
        loadMatrices(projection, view, scalemodel, PVMLoc, ModelLoc, NormalLoc);

        if (bodyname == "Wall") {
          turnLightsOff("Lt", 3);
          wall.draw();
          turnLightsOn("Lt", 3);
        } else if (bodyname == "Cube")
          cube.draw();

      } else if (bodyname == "Sphere") {
        const btSphereShape *sphereShape =
            static_cast<const btSphereShape *>(bodyshape);
        float radius = sphereShape->getMargin(); // radius doesn't include the
                                                 // margin, so draw with margin

        glm::mat4 scalemodel =
            glm::scale(objmodel, glm::vec3(radius, radius, radius));
        loadMatrices(projection, view, scalemodel, PVMLoc, ModelLoc, NormalLoc);
        sphere.draw();
      }
    }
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
                                0.01f, 1500.0f);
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
\brief Adds a random box to the Bullet world.

*/

void GraphicsEngine::addRandomCube() {
  btCollisionShape *colShape = new btBoxShape(
      btVector3(randfRange(5, 10), randfRange(5, 10), randfRange(5, 10)));
  collisionShapes.push_back(colShape);

  btTransform startTransform;
  startTransform.setIdentity();
  btScalar mass(randfRange(1, 5));

  // rigidbody is dynamic if and only if mass is non zero, otherwise static
  btVector3 localInertia(0, 0, 0);
  colShape->calculateLocalInertia(mass, localInertia);

  startTransform.setOrigin(btVector3(
      randfRange(-100, 100), randfRange(-100, 100), randfRange(-100, 100)));

  btDefaultMotionState *myMotionState =
      new btDefaultMotionState(startTransform);
  btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, myMotionState, colShape,
                                                  localInertia);
  rbInfo.m_restitution = restitution;
  TypedRigidBody *body = new TypedRigidBody(rbInfo, "Cube");

  body->setRestitution(restitution);
  body->setActivationState(DISABLE_DEACTIVATION);
  float lvb = 200;
  body->setLinearVelocity(btVector3(
      randfRange(-lvb, lvb), randfRange(-lvb, lvb), randfRange(-lvb, lvb)));
  body->setAngularVelocity(
      btVector3(randfRange(-1, 1), randfRange(-1, 1), randfRange(-1, 1)));

  dynamicsWorld->addRigidBody(body);
}

/**
\brief Adds a random sphere to the Bullet world.

*/

void GraphicsEngine::addRandomSphere() {
  btCollisionShape *colShape = new btSphereShape(btScalar(randfRange(5, 10)));
  collisionShapes.push_back(colShape);

  btTransform startTransform;
  startTransform.setIdentity();
  btScalar mass(randfRange(1, 5));

  // rigidbody is dynamic if and only if mass is non zero, otherwise static
  btVector3 localInertia(0, 0, 0);
  colShape->calculateLocalInertia(mass, localInertia);

  startTransform.setOrigin(btVector3(
      randfRange(-100, 100), randfRange(-100, 100), randfRange(-100, 100)));

  btDefaultMotionState *myMotionState =
      new btDefaultMotionState(startTransform);
  btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, myMotionState, colShape,
                                                  localInertia);
  rbInfo.m_restitution = restitution;
  TypedRigidBody *body = new TypedRigidBody(rbInfo, "Sphere");

  body->setRestitution(restitution);
  body->setActivationState(DISABLE_DEACTIVATION);
  float lvb = 100;
  body->setLinearVelocity(btVector3(
      randfRange(-lvb, lvb), randfRange(-lvb, lvb), randfRange(-lvb, lvb)));
  body->setAngularVelocity(
      btVector3(randfRange(-1, 1), randfRange(-1, 1), randfRange(-1, 1)));

  dynamicsWorld->addRigidBody(body);
}

/**
\brief Initializes the physics engine and loads in the basic objects.

*/

void GraphicsEngine::InitPhysics() {
  collisionConfiguration = new btDefaultCollisionConfiguration();
  dispatcher = new btCollisionDispatcher(collisionConfiguration);
  overlappingPairCache = new btDbvtBroadphase();
  solver = new btSequentialImpulseConstraintSolver;
  dynamicsWorld = new btDiscreteDynamicsWorld(dispatcher, overlappingPairCache,
                                              solver, collisionConfiguration);
  dynamicsWorld->setGravity(btVector3(0, -1, 0));

  btScalar mass(0.);
  btVector3 localInertia(0, 0, 0);
  btTransform boundBoxTransform;
  TypedRigidBody *body;
  btCollisionShape *boundBox;

  //  Define the walls

  boundBox =
      new btBoxShape(btVector3(btScalar(150.), btScalar(0.1), btScalar(150.)));
  collisionShapes.push_back(boundBox);
  boundBoxTransform.setIdentity();
  boundBoxTransform.setOrigin(btVector3(0, -150, 0));
  btDefaultMotionState *myMotionState =
      new btDefaultMotionState(boundBoxTransform);
  body = new TypedRigidBody(btRigidBody::btRigidBodyConstructionInfo(
                                mass, myMotionState, boundBox, localInertia),
                            "Wall");
  body->setRestitution(restitution);
  dynamicsWorld->addRigidBody(body);

  boundBox =
      new btBoxShape(btVector3(btScalar(150.), btScalar(0.1), btScalar(150.)));
  collisionShapes.push_back(boundBox);
  boundBoxTransform.setIdentity();
  boundBoxTransform.setOrigin(btVector3(0, 150, 0));
  myMotionState = new btDefaultMotionState(boundBoxTransform);
  body = new TypedRigidBody(btRigidBody::btRigidBodyConstructionInfo(
                                mass, myMotionState, boundBox, localInertia),
                            "Wall");
  body->setRestitution(restitution);
  dynamicsWorld->addRigidBody(body);

  boundBox =
      new btBoxShape(btVector3(btScalar(0.1), btScalar(150.), btScalar(150.)));
  collisionShapes.push_back(boundBox);
  boundBoxTransform.setIdentity();
  boundBoxTransform.setOrigin(btVector3(150, 0, 0));
  myMotionState = new btDefaultMotionState(boundBoxTransform);
  body = new TypedRigidBody(btRigidBody::btRigidBodyConstructionInfo(
                                mass, myMotionState, boundBox, localInertia),
                            "Wall");
  body->setRestitution(restitution);
  dynamicsWorld->addRigidBody(body);

  boundBox =
      new btBoxShape(btVector3(btScalar(0.1), btScalar(150.), btScalar(150.)));
  collisionShapes.push_back(boundBox);
  boundBoxTransform.setIdentity();
  boundBoxTransform.setOrigin(btVector3(-150, 0, 0));
  myMotionState = new btDefaultMotionState(boundBoxTransform);
  body = new TypedRigidBody(btRigidBody::btRigidBodyConstructionInfo(
                                mass, myMotionState, boundBox, localInertia),
                            "Wall");
  body->setRestitution(restitution);
  dynamicsWorld->addRigidBody(body);

  boundBox =
      new btBoxShape(btVector3(btScalar(150.), btScalar(150.), btScalar(0.1)));
  collisionShapes.push_back(boundBox);
  boundBoxTransform.setIdentity();
  boundBoxTransform.setOrigin(btVector3(0, 0, 150));
  myMotionState = new btDefaultMotionState(boundBoxTransform);
  body = new TypedRigidBody(btRigidBody::btRigidBodyConstructionInfo(
                                mass, myMotionState, boundBox, localInertia),
                            "Wall");
  body->setRestitution(restitution);
  dynamicsWorld->addRigidBody(body);

  boundBox =
      new btBoxShape(btVector3(btScalar(150.), btScalar(150.), btScalar(0.1)));
  collisionShapes.push_back(boundBox);
  boundBoxTransform.setIdentity();
  boundBoxTransform.setOrigin(btVector3(0, 0, -150));
  myMotionState = new btDefaultMotionState(boundBoxTransform);
  body = new TypedRigidBody(btRigidBody::btRigidBodyConstructionInfo(
                                mass, myMotionState, boundBox, localInertia),
                            "Wall");
  body->setRestitution(restitution);
  dynamicsWorld->addRigidBody(body);

  for (int j = 0; j < 100; j++)
    addRandomCube();

  for (int j = 0; j < 200; j++)
    addRandomSphere();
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
configuration.

*/

void GraphicsEngine::ResetScene() {
  ExitPhysics();
  InitPhysics();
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
\brief Updates the physics object configuration.

*/

void GraphicsEngine::UpdateScene() {
  //  Get the elapsed and total time of the simulation.
  float ms = getDeltaTimeMicroseconds();

  // Step the simulation
  if (dynamicsWorld)
    dynamicsWorld->stepSimulation(ms / 1000000.f);
}

/**
\brief Finds all of the objects that are in contact with the target object.

All of the objects that are in contact with the target object are loaded
into the targetHits array.

\param targetObj --- The target object.

*/

void GraphicsEngine::getCollisions(btCollisionObject *targetObj) {
  targetHits.resize(0);

  int numManifolds = dynamicsWorld->getDispatcher()->getNumManifolds();
  for (int i = 0; i < numManifolds; i++) {
    btPersistentManifold *contactManifold =
        dynamicsWorld->getDispatcher()->getManifoldByIndexInternal(i);
    const btCollisionObject *obA =
        static_cast<const btCollisionObject *>(contactManifold->getBody0());
    const btCollisionObject *obB =
        static_cast<const btCollisionObject *>(contactManifold->getBody1());

    if ((obA == targetObj) || (obB == targetObj)) {
      int numContacts = contactManifold->getNumContacts();
      for (int j = 0; j < numContacts; j++) {
        btManifoldPoint &pt = contactManifold->getContactPoint(j);
        if (pt.getDistance() < 0.f) {
          if (obA == targetObj)
            targetHits.push_back(obB);
          else
            targetHits.push_back(obA);
        }
      }
    }
  }
}

/**
\brief Finds all of the objects that are in contact with another object.

All of the objects that are in contact with another object are loaded
into the targetHits array.

*/

void GraphicsEngine::getCollisions() {
  targetHits.resize(0);

  int numManifolds = dynamicsWorld->getDispatcher()->getNumManifolds();
  for (int i = 0; i < numManifolds; i++) {
    btPersistentManifold *contactManifold =
        dynamicsWorld->getDispatcher()->getManifoldByIndexInternal(i);
    const btCollisionObject *obA =
        static_cast<const btCollisionObject *>(contactManifold->getBody0());
    const btCollisionObject *obB =
        static_cast<const btCollisionObject *>(contactManifold->getBody1());

    int numContacts = contactManifold->getNumContacts();
    for (int j = 0; j < numContacts; j++) {
      btManifoldPoint &pt = contactManifold->getContactPoint(j);
      if (pt.getDistance() < 0.f) {
        targetHits.push_back(obA);
        targetHits.push_back(obB);
      }
    }
  }
}
