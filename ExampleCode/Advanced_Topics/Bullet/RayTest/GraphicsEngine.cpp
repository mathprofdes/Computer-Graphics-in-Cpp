#include "GraphicsEngine.h"

/**
\file GraphicsEngine.cpp
\brief Main graphics driver for the program.

This class extends sf::RenderWindow.

\author    Don Spickler
\version   1.2
\date      2/27/2018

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

  torus.createTorusOBJ(2, 4, 10, 10);
  graphictorus.createTorusOBJ(2, 4, 25, 25);
  graphictorus.load(0, 1, 2, 3);

  restitution = 0.5; // Bounce factor on all objects
  InitPhysics();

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
  doRayTest();

  //  Let YPR camera track fps.
  yprcamera->trackSpeed();

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glUseProgram(program);

  // Set view matrix via current camera.
  glm::mat4 view = yprcamera->lookAt();
  glm::vec3 eye = yprcamera->getPosition();
  glUniform3fv(glGetUniformLocation(program, "eye"), 1, glm::value_ptr(eye));

  btScalar m[16];
  btTransform trans;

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

        if (bodyname == "Ground")
          loadMaterial(Materials::greenPlastic);
        else if (bodyname == "Cube")
          loadMaterial(Materials::redPlastic);
        else if (bodyname == "Sphere")
          loadMaterial(Materials::silver);
        else if (bodyname == "Torus")
          loadMaterial(Materials::polishedBronze);
        else if (bodyname == "Teapot")
          loadMaterial(Materials::copper);

        for (int k = 0; k < hitBoxes.size(); k++)
          if (obj == hitBoxes[k])
            loadMaterial(Materials::turquoise);

        if (obj == closeHitBox)
          loadMaterial(Materials::gold);

        if (bodyname == "Ground" || bodyname == "Cube") {
          const btBoxShape *boxShape =
              static_cast<const btBoxShape *>(bodyshape);
          btVector3 halfExtent = boxShape->getHalfExtentsWithMargin();
          btScalar x = 2 * halfExtent[0];
          btScalar y = 2 * halfExtent[1];
          btScalar z = 2 * halfExtent[2];

          glm::mat4 scalemodel = glm::scale(objmodel, glm::vec3(x, y, z));
          loadMatrices(projection, view, scalemodel, PVMLoc, ModelLoc,
                       NormalLoc);
          cube.draw();
        } else if (bodyname == "Sphere") {
          const btSphereShape *sphereShape =
              static_cast<const btSphereShape *>(bodyshape);
          float radius =
              sphereShape->getMargin(); // radius doesn't include the margin, so
                                        // draw with margin

          glm::mat4 scalemodel =
              glm::scale(objmodel, glm::vec3(radius, radius, radius));
          loadMatrices(projection, view, scalemodel, PVMLoc, ModelLoc,
                       NormalLoc);
          sphere.draw();
        } else {
          loadMatrices(projection, view, objmodel, PVMLoc, ModelLoc, NormalLoc);

          if (bodyname == "Torus")
            graphictorus.draw();
          else if (bodyname == "Teapot")
            pot.draw();
        }
      }
  }

  turnLightsOff("Lt", 3);

  glUniformMatrix4fv(PVMLoc, 1, GL_FALSE, glm::value_ptr(projection * view));
  glUniformMatrix3fv(NormalLoc, 1, GL_FALSE, glm::value_ptr(glm::mat3(1.0)));
  glUniformMatrix4fv(ModelLoc, 1, GL_FALSE, glm::value_ptr(glm::mat4(1.0)));

  ray.setFrom(yprcamera->getPosition() - 0.01f * yprcamera->getUpVector());
  ray.setTo(yprcamera->getPosition() + 1000.0f * yprcamera->getView());
  ray.setColor(0, 0, 1);
  ray.draw();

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
  collisionConfiguration = new btDefaultCollisionConfiguration();
  dispatcher = new btCollisionDispatcher(collisionConfiguration);
  overlappingPairCache = new btDbvtBroadphase();
  solver = new btSequentialImpulseConstraintSolver;
  dynamicsWorld = new btDiscreteDynamicsWorld(dispatcher, overlappingPairCache,
                                              solver, collisionConfiguration);
  dynamicsWorld->setGravity(btVector3(0, -50, 0));

  btCollisionShape *ground =
      new btBoxShape(btVector3(btScalar(200.), btScalar(2.), btScalar(200.)));
  collisionShapes.push_back(ground);

  btTransform groundTransform;
  groundTransform.setIdentity();
  groundTransform.setOrigin(btVector3(0, 0, 0));

  btScalar mass(0.);
  btVector3 localInertia(0, 0, 0); //  Mass zero objects have no local inertia

  btDefaultMotionState *myMotionState =
      new btDefaultMotionState(groundTransform);
  btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, myMotionState, ground,
                                                  localInertia);
  // btRigidBody* body = new btRigidBody(rbInfo);
  TypedRigidBody *body = new TypedRigidBody(rbInfo, "Ground");

  body->setRestitution(restitution);
  body->setFriction(0.5);
  body->setRollingFriction(0.5);

  // add the body to the dynamics world
  dynamicsWorld->addRigidBody(body);
  groundObj = body;

  //  Add the cubes
  for (int k = 0; k <= 3; k++)
    for (int i = 0; i <= 10; i++)
      for (int j = 0; j <= 10; j++)
        addCube(-150 + i * 30, 10 + k * 20, -150 + j * 30, 10, 10, 10, 1, 0.7,
                0.7, 0.5, "Cube");

  // Add Large boxes
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++)
      addCube(-120 + i * 80, 90, -120 + j * 80, 30, 10, 20, 1, 0.7, 0.7, 0.5,
              "Cube");

  //  Add the camera, the camera is a dynamic rigid body
  yprcamera = new btYPRCamera();
  collisionShapes.push_back(yprcamera->getCollisionShape());
  dynamicsWorld->addRigidBody(yprcamera);

  //  Adding to dynamicsWorld seems to reset the gravity of the rigidBody.
  yprcamera->setGravity(btVector3(0, 0, 0));
  yprcamera->setMass(1000000.0);
  // yprcamera->setMass(0.000001);
  // yprcamera->setMass(0);  // Be Careful

  //  Reset camera position
  yprcamera->PositionCamera(300, 150, 300, -300, -150, -300, 0, 1, 0);
}

/**
\brief Adds a cube to the Bullet world.

\param cx --- X coordinate to the center.
\param cy --- Y coordinate to the center.
\param cz --- Z coordinate to the center.

\param xhe --- Half extent in the x direction.
\param yhe --- Half extent in the y direction.
\param zhe --- Half extent in the z direction.

\param m --- Mass
\param f --- Friction coefficient.
\param rf --- Rolling friction coefficient.
\param res --- Restitution, bounce factor.
\param name --- Name of the object.

*/

void GraphicsEngine::addCube(float cx, float cy, float cz, float xhe, float yhe,
                             float zhe, float m, float f, float rf, float res,
                             std::string name) {
  btCollisionShape *colShape = new btBoxShape(btVector3(xhe, yhe, zhe));
  collisionShapes.push_back(colShape);

  btTransform startTransform;
  startTransform.setIdentity();
  btScalar mass(m);

  // rigidbody is dynamic if and only if mass is non zero, otherwise static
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

  body->setRestitution(res);
  body->setFriction(f);
  body->setRollingFriction(rf);
  body->setActivationState(DISABLE_DEACTIVATION);

  dynamicsWorld->addRigidBody(body);
}

/**
\brief Adds a sphere to the Bullet world.

\param cx --- X coordinate to the center.
\param cy --- Y coordinate to the center.
\param cz --- Z coordinate to the center.

\param rad --- Radius of the sphere.

\param m --- Mass
\param f --- Friction coefficient.
\param rf --- Rolling friction coefficient.
\param res --- Restitution, bounce factor.
\param name --- Name of the object.

*/

void GraphicsEngine::addSphere(float cx, float cy, float cz, float rad, float m,
                               float f, float rf, float res, std::string name) {
  btCollisionShape *colShape = new btSphereShape(btScalar(rad));
  collisionShapes.push_back(colShape);

  btTransform startTransform;
  startTransform.setIdentity();
  btScalar mass(m);

  // rigidbody is dynamic if and only if mass is non zero, otherwise static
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

  body->setRestitution(res);
  body->setFriction(f);
  body->setRollingFriction(rf);
  body->setActivationState(DISABLE_DEACTIVATION);

  dynamicsWorld->addRigidBody(body);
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
  yprcamera->PositionCamera(100, 100, 100, -100, -100, -100, 0, 1, 0);
}

/**
\brief Adds in a single cube into the World.

*/

void GraphicsEngine::addRandomCube() {
  addCube(20.0 * rand() / RAND_MAX - 10, 100 + 100.0 * rand() / RAND_MAX,
          20.0 * rand() / RAND_MAX - 10, 2, 2, 2, 1, 0.7, 0.7, 0.5, "Cube");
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

  startTransform.setOrigin(btVector3(20.0 * rand() / RAND_MAX - 10,
                                     100 + 100.0 * rand() / RAND_MAX,
                                     20.0 * rand() / RAND_MAX - 10));

  btDefaultMotionState *myMotionState =
      new btDefaultMotionState(startTransform);
  btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, myMotionState, torusPts,
                                                  localInertia);
  TypedRigidBody *body = new TypedRigidBody(rbInfo, "Torus");

  body->setRestitution(restitution);
  body->setFriction(0.7);
  body->setRollingFriction(0.7);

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

  startTransform.setOrigin(btVector3(20.0 * rand() / RAND_MAX - 10,
                                     100 + 100.0 * rand() / RAND_MAX,
                                     20.0 * rand() / RAND_MAX - 10));

  btDefaultMotionState *myMotionState =
      new btDefaultMotionState(startTransform);
  btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, myMotionState, potmesh,
                                                  localInertia);
  TypedRigidBody *body = new TypedRigidBody(rbInfo, "Teapot");

  body->setRestitution(restitution);
  body->setFriction(0.7);
  body->setRollingFriction(0.7);

  dynamicsWorld->addRigidBody(body);
}

/**
\brief Adds in a single sphere into the World.

*/

void GraphicsEngine::addRandomSphere() {
  addSphere(20.0 * rand() / RAND_MAX - 10, 100 + 100.0 * rand() / RAND_MAX,
            20.0 * rand() / RAND_MAX - 10, 2.0, 1.0, 0.7, 0.3, 0.5, "Sphere");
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
\brief Fires a ray into the Bullet world, determines the closest object, and
deletes either the closest object or all objects hit by the ray.

\param killAll --- Removes only the closest object if set to 0 and removes all
hit objects otherwise.

*/

void GraphicsEngine::doRayTestFire(int killAll) {
  btVector3 From = yprcamera->getbtPosition();
  From.setY(From.getY() - yprcamera->getCollisionShape()->getMargin());
  btVector3 To = From + 1000 * yprcamera->getbtView();
  btCollisionWorld::AllHitsRayResultCallback ray(From, To);
  dynamicsWorld->rayTest(From, To, ray);

  int minindex = -1;
  btScalar min = 1000000000.0;
  for (int i = 0; i < ray.m_hitPointWorld.size(); i++) {
    btVector3 hitpoint = ray.m_hitPointWorld[i];
    if (From.distance(hitpoint) < min) {
      min = From.distance(hitpoint);
      minindex = i;
    }
  }

  if (killAll) {
    for (int i = 0; i < dynamicsWorld->getNumCollisionObjects(); i++) {
      btCollisionObject *obj = dynamicsWorld->getCollisionObjectArray()[i];
      btRigidBody *body = btRigidBody::upcast(obj);

      if (!obj->isStaticOrKinematicObject()) {
        for (int k = 0; k < ray.m_collisionObjects.size(); k++) {
          if (obj == ray.m_collisionObjects[k]) {
            if (body && body->getMotionState())
              delete body->getMotionState();
            dynamicsWorld->removeCollisionObject(obj);
            delete obj;
          }
        }
      }
    }
  } else {
    if (minindex >= 0) {
      const btCollisionObject *closest = ray.m_collisionObjects[minindex];

      for (int i = 0; i < dynamicsWorld->getNumCollisionObjects(); i++) {
        btCollisionObject *obj = dynamicsWorld->getCollisionObjectArray()[i];
        btRigidBody *body = btRigidBody::upcast(obj);

        if (obj == closest) {
          if (!obj->isStaticOrKinematicObject()) {
            if (body && body->getMotionState())
              delete body->getMotionState();
            dynamicsWorld->removeCollisionObject(obj);
            delete obj;
          }
        }
      }
    }
  }
}

/**
\brief Fires a ray into the Bullet world, determines the closest object and the
set of all hit objects.

*/

void GraphicsEngine::doRayTest() {
  btVector3 From = yprcamera->getbtPosition();
  From.setY(From.getY() - yprcamera->getCollisionShape()->getMargin());
  btVector3 To = From + 1000 * yprcamera->getbtView();
  btCollisionWorld::AllHitsRayResultCallback ray(From, To);
  dynamicsWorld->rayTest(From, To, ray);

  hitBoxes = ray.m_collisionObjects;

  int minindex = -1;
  btScalar min = 1000000000.0;
  for (int i = 0; i < ray.m_hitPointWorld.size(); i++) {
    btVector3 hitpoint = ray.m_hitPointWorld[i];
    if (From.distance(hitpoint) < min) {
      min = From.distance(hitpoint);
      minindex = i;
    }
  }

  if (minindex >= 0)
    closeHitBox = ray.m_collisionObjects[minindex];
  else
    closeHitBox = NULL;
}

/**
\brief Fires a ray into the Bullet world, determines the closest object and the
set of all hit objects.  Finally it prints a list of hit objects with type
information to the console screen.

*/

void GraphicsEngine::doRayTestPrint() {
  btVector3 From = yprcamera->getbtPosition();
  From.setY(From.getY() - yprcamera->getCollisionShape()->getMargin());
  btVector3 To = From + 1000 * yprcamera->getbtView();

  btCollisionWorld::AllHitsRayResultCallback ray(From, To);
  dynamicsWorld->rayTest(From, To, ray);

  if (!ray.hasHit()) {
    std::cout << "No Hits" << std::endl << std::endl;
  } else {
    std::cout << "Hit Information" << std::endl;
    std::cout << "---------------" << std::endl;
    std::cout << "Number of ray hits: " << ray.m_collisionObjects.size()
              << std::endl;

    int staticObjectCount = 0;
    int kinematicObjectCount = 0;

    for (int i = 0; i < ray.m_collisionObjects.size(); i++) {
      const btCollisionObject *obj = ray.m_collisionObjects[i];
      btVector3 hitpoint = ray.m_hitPointWorld[i];

      if (obj->isStaticObject())
        staticObjectCount++;
      if (obj->isKinematicObject())
        kinematicObjectCount++;

      int worldIndex = -1;
      for (int i = dynamicsWorld->getNumCollisionObjects() - 1; i >= 0; i--) {
        btCollisionObject *obj2 = dynamicsWorld->getCollisionObjectArray()[i];
        if (obj == obj2)
          worldIndex = i;
      }
      std::cout << "Object Number: " << worldIndex << "\t hit at ("
                << hitpoint.getX() << ", " << hitpoint.getY() << ", "
                << hitpoint.getZ() << ")" << std::endl;
    }
    std::cout << "Number of Static Objects: " << staticObjectCount << std::endl;
    std::cout << "Number of Kinematic Objects: " << kinematicObjectCount
              << std::endl;
    std::cout << "Number of Other Objects: "
              << ray.m_collisionObjects.size() - kinematicObjectCount -
                     staticObjectCount
              << std::endl;

    int minindex = -1;
    btScalar min = 1000000000.0;
    for (int i = 0; i < ray.m_hitPointWorld.size(); i++) {
      btVector3 hitpoint = ray.m_hitPointWorld[i];
      if (From.distance(hitpoint) < min) {
        min = From.distance(hitpoint);
        minindex = i;
      }
    }

    if (minindex >= 0) {
      std::cout << "MinIndex = " << minindex << "    ";
      for (int i = dynamicsWorld->getNumCollisionObjects() - 1; i >= 0; i--) {
        const btCollisionObject *obj = ray.m_collisionObjects[minindex];
        btCollisionObject *obj2 = dynamicsWorld->getCollisionObjectArray()[i];
        if (obj == obj2)
          std::cout << "Object at MinIndex = " << i << std::endl;
      }
    }
    std::cout << std::endl;
  }
}
