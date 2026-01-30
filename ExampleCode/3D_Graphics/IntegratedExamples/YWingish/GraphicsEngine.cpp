#include "GraphicsEngine.h"

/**
\file GraphicsEngine.cpp
\brief Main graphics driver and game engine for the program.

This class extends sf::RenderWindow.

\author    Don Spickler
\version   1.1
\date      6/18/2018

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
  //  Define each of the shaders.

  fragShader =
      "#version 330 core\n"
      "struct Light\n"
      "{\n"
      "    bool on;             \n"
      "    vec4 position;       \n"
      "    vec3 spotDirection;  \n"
      "    vec4 ambient;        \n"
      "    vec4 diffuse;        \n"
      "    vec4 specular;       \n"
      "    float spotCutoff;    \n"
      "    float spotExponent;  \n"
      "    vec3 attenuation;    \n"
      "};\n"
      "struct Material\n"
      "{\n"
      "    vec4 ambient;     \n"
      "    vec4 diffuse;     \n"
      "    vec4 specular;    \n"
      "    vec4 emission;    \n"
      "    float shininess;  \n"
      "};\n"
      "in vec4 position;\n"
      "in vec4 color;\n"
      "in vec3 normal;\n"
      "in vec2 tex_coord;\n"
      "uniform Light Lt[10];\n"
      "uniform Material Mat;\n"
      "uniform vec3 eye;\n"
      "uniform vec4 GlobalAmbient;\n"
      "uniform int numLights;\n"
      "out vec4 fColor;\n"
      "void main()\n"
      "{\n"
      "    float deg = 0.017453292519943296;\n"
      "    vec4 cc = vec4(0.0);\n"
      "    bool usingLights = false;\n"
      "    vec4 globalAmbientPortion = Mat.ambient*GlobalAmbient;\n"
      "    for (int i = 0; i < numLights; i++)\n"
      "    {\n"
      "        if (Lt[i].on)\n"
      "        {\n"
      "            usingLights = true;\n"
      "            vec3 n = normalize(normal);\n"
      "            vec3 l = normalize(vec3(Lt[i].position)-vec3(position));\n"
      "            vec3 r = normalize(2.0*dot(l,n)*n - l);\n"
      "            vec3 v = normalize(eye-vec3(position));\n"
      "            float lightDistance "
      "=length(vec3(Lt[i].position)-vec3(position));\n"
      "            float dfang = max(0.0, dot(l, n));\n"
      "            float specang = max(0.0, dot(r, v));\n"
      "            if (dfang == 0)\n"
      "                specang = 0;\n"
      "            float attenuation = 1.0 / (Lt[i].attenuation[0] +\n"
      "                                       Lt[i].attenuation[1] * "
      "lightDistance +\n"
      "                                       Lt[i].attenuation[2] * "
      "lightDistance * lightDistance);\n"
      "            float spotCos = dot(l, -normalize(Lt[i].spotDirection));\n"
      "            float SpotCosCutoff = cos(Lt[i].spotCutoff*deg);  \n"
      "            float spotFactor = 1.0;\n"
      "            if (spotCos < SpotCosCutoff && Lt[i].spotCutoff < 179.9)  \n"
      "            {\n"
      "                float range = 1 + SpotCosCutoff;\n"
      "                spotFactor = pow(1 - (SpotCosCutoff - spotCos)/range, "
      "Lt[i].spotExponent);\n"
      "            }\n"
      "            vec4 ambientPortion = Mat.ambient*Lt[i].ambient;\n"
      "            vec4 diffusePortion = "
      "Mat.diffuse*Lt[i].diffuse*dfang*attenuation*spotFactor;\n"
      "            vec4 specularPortion = "
      "Mat.specular*Lt[i].specular*pow(specang, "
      "Mat.shininess)*attenuation*spotFactor;\n"
      "            vec4 c = ambientPortion + diffusePortion + "
      "specularPortion;\n"
      "            cc += min(c, vec4(1.0));\n"
      "        }\n"
      "    }\n"
      "    cc = min(cc + globalAmbientPortion + Mat.emission, vec4(1.0));\n"
      "    if (usingLights)\n"
      "        fColor = cc;\n"
      "    else\n"
      "        fColor = color;\n"
      "    fColor = min(fColor, vec4(1.0));\n"
      "}\n";

  vertShader = "#version 330 core\n"
               "layout(location = 0) in vec4 vposition;\n"
               "layout(location = 1) in vec4 vcolor;\n"
               "layout(location = 2) in vec3 vnormal;\n"
               "layout(location = 3) in vec2 in_tex_coord;\n"
               "uniform mat4 PVM;\n"
               "uniform mat4 Model;\n"
               "uniform mat3 NormalMatrix;\n"
               "out vec4 color;\n"
               "out vec4 position;\n"
               "out vec3 normal;\n"
               "out vec2 tex_coord;\n"
               "void main()\n"
               "{\n"
               "    tex_coord = in_tex_coord;\n"
               "    color = vcolor;\n"
               "    normal = normalize(NormalMatrix * vnormal);\n"
               "    position = Model * vposition;\n"
               "    gl_Position = PVM * vposition;\n"
               "}\n";

  fragShader2DPass = "#version 330 core\n"
                     "in  vec4 color;\n"
                     "out vec4 fColor;\n"
                     "void main()\n"
                     "{\n"
                     "    fColor = color;\n"
                     "}\n";

  vertShader2DPass = "#version 330 core\n"
                     "layout(location = 0) in vec4 position;\n"
                     "layout(location = 1) in vec4 icolor;\n"
                     "out vec4 color;\n"
                     "void main()\n"
                     "{\n"
                     "    color = icolor;\n"
                     "    gl_Position = position;\n"
                     "}\n";

  fragShaderCube = "#version 330 core\n"
                   "in vec3 tex_coord;\n"
                   "uniform samplerCube cmtex;\n"
                   "out vec4 fColor;\n"
                   "void main()\n"
                   "{\n"
                   "    fColor = texture(cmtex, tex_coord);\n"
                   "}\n";

  vertShaderCube = "#version 330 core\n"
                   "layout(location = 0) in vec4 vposition;\n"
                   "uniform mat4 PVM;\n"
                   "out vec3 tex_coord;\n"
                   "void main()\n"
                   "{\n"
                   "    tex_coord = vec3(vposition);\n"
                   "    gl_Position = PVM * vposition;\n"
                   "}\n";

  LaserFragShader = "#version 330 core\n"
                    "uniform vec4 color;\n"
                    "out vec4 fColor;\n"
                    "void main()\n"
                    "{\n"
                    "    fColor = color;\n"
                    "}\n";

  LaserVertShader = "#version 330 core\n"
                    "layout(location = 0) in vec4 position;\n"
                    "uniform mat4 PVM;\n"
                    "void main()\n"
                    "{\n"
                    "    gl_Position = PVM * position;\n"
                    "}\n";

  ExplosionFragShader =
      "#version 330 core\n"
      "in vec2 tex_coord;\n"
      "uniform sampler2D tex1;\n"
      "uniform float fade;\n"
      "out vec4 fColor;\n"
      "void main()\n"
      "{\n"
      "    fColor = min(fade*texture(tex1, tex_coord), vec4(1.0));\n"
      "}\n";

  ExplosionVertShader = "#version 330 core\n"
                        "layout(location = 0) in vec4 vposition;\n"
                        "layout(location = 3) in vec2 in_tex_coord;\n"
                        "uniform mat4 PVM;\n"
                        "out vec2 tex_coord;\n"
                        "void main()\n"
                        "{\n"
                        "    tex_coord = in_tex_coord;\n"
                        "    gl_Position = PVM * vposition;\n"
                        "}\n";

  ShipPlansFragShader =
      "#version 330 core\n"
      "in vec2 tex_coord;\n"
      "uniform sampler2D tex1;\n"
      "out vec4 fColor;\n"
      "void main()\n"
      "{\n"
      "    fColor = min(texture(tex1, tex_coord), vec4(1.0));\n"
      "}\n";

  ShipPlansVertShader = "#version 330 core\n"
                        "layout(location = 0) in vec4 vposition;\n"
                        "layout(location = 3) in vec2 in_tex_coord;\n"
                        "uniform mat4 PVM;\n"
                        "out vec2 tex_coord;\n"
                        "void main()\n"
                        "{\n"
                        "    tex_coord = in_tex_coord;\n"
                        "    gl_Position = PVM * vposition;\n"
                        "}\n";

  ywingMaxVel = 30;
  GameState = 0;
  TieTargetSphereRadius = 5;
  ProbeTargetSphereRadius = 5;
  VaderTargetSphereRadius = 5;
  Random(0, 1);

  SetVS = true;
  muteSound = false;
  axisSelectionNumber = 0;

  ResetGamepadMaxMin();
  updateJoystickAxes = false;

  jaxes[0] = sf::Joystick::U;
  jaxes[1] = sf::Joystick::V;
  jaxes[2] = sf::Joystick::X;
  jaxes[3] = sf::Joystick::Y;

  //  Load the explosion shaders.
  explosionProgram =
      LoadShadersFromMemory(ExplosionVertShader, ExplosionFragShader);

  if (!explosionProgram) {
    std::cerr << "Could not load Explosion Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  //  Load in explosion texture.
  glUseProgram(explosionProgram);

  sf::Image texture;
  bool texloaded = texture.loadFromFile("Textures/explosion.png");

  if (!texloaded) {
    std::cerr << "Could not load explosion texture." << std::endl;
    exit(EXIT_FAILURE);
  }

  GLuint texID;
  glGenTextures(1, &texID);

  //  Link the texture to the shader.
  GLuint tex1_uniform_loc = glGetUniformLocation(explosionProgram, "tex1");
  glUniform1i(tex1_uniform_loc, 20);

  //  Load the texture into texture memory.
  glActiveTexture(GL_TEXTURE0 + 20);
  glBindTexture(GL_TEXTURE_2D, texID);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());
  glGenerateMipmap(GL_TEXTURE_2D);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                  GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  //  Load Ywing plans program for intro.
  YwingPlansProgram =
      LoadShadersFromMemory(ShipPlansVertShader, ShipPlansFragShader);

  if (!YwingPlansProgram) {
    std::cerr << "Could not load Plans Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  // Load plans texture for YWing.
  glUseProgram(YwingPlansProgram);
  texloaded = texture.loadFromFile("Textures/Ywing_egvv_N.jpg");
  if (!texloaded) {
    std::cerr << "Could not load Y-Wing Plans texture." << std::endl;
    exit(EXIT_FAILURE);
  }

  texture.flipVertically();
  glGenTextures(1, &texID);

  //  Link the texture to the shader.
  glUniform1i(glGetUniformLocation(YwingPlansProgram, "tex1"), 30);

  //  Load the texture into texture memory.
  glActiveTexture(GL_TEXTURE0 + 30);
  glBindTexture(GL_TEXTURE_2D, texID);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());
  glGenerateMipmap(GL_TEXTURE_2D);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                  GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  YwingPlansAspectRatio = (float)texture.getSize().x / texture.getSize().y;

  //  Load Tie Fighter plans program for intro.
  TiePlansProgram =
      LoadShadersFromMemory(ShipPlansVertShader, ShipPlansFragShader);
  if (!TiePlansProgram) {
    std::cerr << "Could not load Plans Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  // Load plans texture.
  glUseProgram(TiePlansProgram);
  texloaded = texture.loadFromFile("Textures/tief_N.jpg");
  if (!texloaded) {
    std::cerr << "Could not load Y-Wing Plans texture." << std::endl;
    exit(EXIT_FAILURE);
  }

  texture.flipVertically();
  glGenTextures(1, &texID);

  //  Link the texture to the shader.
  glUniform1i(glGetUniformLocation(TiePlansProgram, "tex1"), 31);

  //  Load the texture into texture memory.
  glActiveTexture(GL_TEXTURE0 + 31);
  glBindTexture(GL_TEXTURE_2D, texID);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());
  glGenerateMipmap(GL_TEXTURE_2D);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                  GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  TiePlansAspectRatio = (float)texture.getSize().x / texture.getSize().y;

  //  Load Vader's Tie Fighter plans program for intro.
  VaderPlansProgram =
      LoadShadersFromMemory(ShipPlansVertShader, ShipPlansFragShader);
  if (!VaderPlansProgram) {
    std::cerr << "Could not load Plans Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  glUseProgram(VaderPlansProgram);
  texloaded = texture.loadFromFile("Textures/TIEx1_egvv_N.jpg");
  if (!texloaded) {
    std::cerr << "Could not load Y-Wing Plans texture." << std::endl;
    exit(EXIT_FAILURE);
  }

  texture.flipVertically();
  glGenTextures(1, &texID);

  //  Link the texture to the shader.
  glUniform1i(glGetUniformLocation(VaderPlansProgram, "tex1"), 32);

  //  Load the texture into texture memory.
  glActiveTexture(GL_TEXTURE0 + 32);
  glBindTexture(GL_TEXTURE_2D, texID);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texture.getSize().x,
               texture.getSize().y, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               texture.getPixelsPtr());
  glGenerateMipmap(GL_TEXTURE_2D);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                  GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  VaderPlansAspectRatio = (float)texture.getSize().x / texture.getSize().y;

  PlansPlane.createTessellatedWallOBJ(1, 1, 2, 2);
  PlansPlane.LoadDataToGraphicsCard(0, 1, 2, 3);

  //  Load cubemap shaders and texture.

  CMprogram = LoadShadersFromMemory(vertShaderCube, fragShaderCube);

  if (!CMprogram) {
    std::cerr << "Could not load Cube Map Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  CMSphere.createSphereOBJ(500, 20, 20);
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

  if (!texture.loadFromFile("Textures/Starfield002.jpg"))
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
  ywingShip.Load("Models/Ywing/", "Ywing.obj");
  probe.Load("Models/satellite/", "satellite_obj.obj");
  vaderShip.Load("Models/VadShip/", "VadShip.obj");
  tieShip.Load("Models/tie_fighter/", "tie001.obj");
  ywingShipFront.Load("Models/YwingFront/", "YwingFront.obj");

  // Set model attributes.
  ywingShip.setTextureRatio(0.5);
  ywingShip.setTranslation(glm::vec3(0.025, -0.5, -2));

  ywingShipFront.setTextureRatio(0.5);
  ywingShipFront.setTranslation(glm::vec3(0.025, -0.5, -2));

  vaderShip.setScaleFactor(3);

  tieShip.setScaleFactor(0.4);
  tieShip.setTranslation(glm::vec3(0.19, 0, -0.5));

  probe.setTextureRatio(0);
  probe.setScaleFactor(0.5);
  probe.setRotation(glm::vec3(0, 1, 0), -90 * degf);

  ywingInfo.setNumLasers(2);
  ywingInfo.setLaserStartOffset(0, glm::vec3(0.325, -0.5, -2));
  ywingInfo.setLaserStartOffset(1, glm::vec3(-0.325, -0.5, -2));

  vaderInfo.setNumLasers(2);
  vaderInfo.setLaserStartOffset(0, glm::vec3(0.42, -1.1, 0));
  vaderInfo.setLaserStartOffset(1, glm::vec3(-0.42, -1.1, 0));

  displayYWingInfo.setNumLasers(2);
  displayYWingInfo.setLaserStartOffset(0, glm::vec3(0.325, -0.5, -2));
  displayYWingInfo.setLaserStartOffset(1, glm::vec3(-0.325, -0.5, -2));

  displayVaderInfo.setNumLasers(2);
  displayVaderInfo.setLaserStartOffset(0, glm::vec3(0.42, -1.1, 0));
  displayVaderInfo.setLaserStartOffset(1, glm::vec3(-0.42, -1.1, 0));

  displayProbeInfo.setNumLasers(1);
  displayProbeInfo.setLaserStartOffset(0, glm::vec3(0, 0, 0));

  displayTieInfo.setNumLasers(2);
  displayTieInfo.setLaserStartOffset(0, glm::vec3(0.31, -0.83, 0));
  displayTieInfo.setLaserStartOffset(1, glm::vec3(-0.31, -0.83, 0));

  //  Load general shader
  program = LoadShadersFromMemory(vertShader, fragShader);
  if (!program) {
    std::cerr << "Could not load Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  //  Load 2D pass-through shader
  program2DPass = LoadShadersFromMemory(vertShader2DPass, fragShader2DPass);
  if (!program2DPass) {
    std::cerr << "Could not load Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  //  Load laser shader
  LaserProgram = LoadShadersFromMemory(LaserVertShader, LaserFragShader);
  if (!LaserProgram) {
    std::cerr << "Could not load Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  // Initialize some data.
  sscount = 1;
  CameraNumber = 4;

  // Set position of spherical camera
  sphcamera.setPosition(15, 240, 20);

  // Setup lights
  for (int i = 0; i < 3; i++)
    lt[i].setLight(true, 30.0, 30.0, 30.0, 1.0, -1.0, -1.0, -1.0, 0.0, 0.0, 0.0,
                   1.0, 0.70, 0.70, 0.70, 1.0, 0.70, 0.70, 0.70, 1.0, 180.0,
                   0.0, 1.0, 0.0, 0.0);

  // Set and load model ambients
  glm::vec4 GlobalAmbient(0.2, 0.2, 0.2, 1);
  ywingShip.setGlobalAmbient(GlobalAmbient);
  ywingShipFront.setGlobalAmbient(GlobalAmbient);
  vaderShip.setGlobalAmbient(GlobalAmbient);
  tieShip.setGlobalAmbient(GlobalAmbient);
  probe.setGlobalAmbient(GlobalAmbient);

  // Position lights
  LtPos[0].setTheta(45);
  LtPos[0].setPsi(45);
  LtPos[0].setR(200000);

  LtPos[1].setTheta(100);
  LtPos[1].setPsi(-45);
  LtPos[1].setR(200000);

  LtPos[2].setTheta(-100);
  LtPos[2].setPsi(60);
  LtPos[2].setR(200000);

  for (int i = 0; i < 3; i++) {
    lt[i].setPosition(glm::vec4(LtPos[i].getPosition(), 1.0));
    lt[i].setSpotDirection(-LtPos[i].getPosition());
  }

  //  Send light information to models, shaders in each model.
  ywingShip.setNumberOfLights(3);
  for (int i = 0; i < 3; i++)
    ywingShip.setLight(i, lt[i]);

  ywingShipFront.setNumberOfLights(3);
  for (int i = 0; i < 3; i++)
    ywingShipFront.setLight(i, lt[i]);

  vaderShip.setNumberOfLights(3);
  for (int i = 0; i < 3; i++)
    vaderShip.setLight(i, lt[i]);

  tieShip.setNumberOfLights(3);
  for (int i = 0; i < 3; i++)
    tieShip.setLight(i, lt[i]);

  probe.setNumberOfLights(3);
  for (int i = 0; i < 3; i++)
    probe.setLight(i, lt[i]);

  //  Create line objects for panel divisions.
  topLine.setLine(-1, -1, 1, -1, 1, 1, 1);
  bottomLine.setLine(-1, 1, 1, 1, 1, 1, 1);
  horizonLine.setLine(-1, 0, 1, 0, 0.5, 0.5, 0.5);
  viewLine.setLine(0, 1, 0, -1, 0.5, 0.5, 0.5);
  crossVertLine.setLine(-0.25, 0, 0.25, 0, 0, 0, 1);
  crossHorzLine.setLine(0, -0.25, 0, 0.25, 0, 0, 1);

  bottomLine.setLineWidth(2);
  topLine.setLineWidth(2);
  horizonLine.setLineWidth(1);

  //  Setup borders for sensor displays.
  borderBox.setHeight(2);
  borderBox.setWidth(2);
  borderBox.setDrawLine();
  borderBox.setColor(1, 1, 1);

  circle.setSides(100);
  circle.setDrawLine();
  circle.setColor(0.5, 0.5, 0);

  proxcircle.setRadius(0.5);
  proxcircle.setSides(100);
  proxcircle.setDrawLine();
  proxcircle.setColor(0.5, 0, 0);

  proxcirclecomplete.setRadius(0.2);
  proxcirclecomplete.setSides(100);
  proxcirclecomplete.setDrawLine();
  proxcirclecomplete.setColor(0.5, 0.5, 0);

  //  Setup fonts.
  text.loadFont("fonts/arial.ttf");
  text.setFontSize(24);
  text.setColor(1, 1, 1, 1);
  text.setScreenSize(getSize().x, getSize().y);

  //  Setup targeting spheres.
  ProbeTargetSphere.createSphereOBJ(ProbeTargetSphereRadius, 6, 6);
  ProbeTargetSphere.setColor(0, 1, 0);
  ProbeTargetSphere.setBorderColor(0, 1, 0);
  ProbeTargetSphere.setDrawFaces(false);
  ProbeTargetSphere.setDrawBorder(true);

  VaderTargetSphere.createSphereOBJ(VaderTargetSphereRadius, 6, 6);
  VaderTargetSphere.setColor(1, 0, 0);
  VaderTargetSphere.setBorderColor(1, 0, 0);
  VaderTargetSphere.setDrawFaces(false);
  VaderTargetSphere.setDrawBorder(true);

  TieTargetSphere.createSphereOBJ(TieTargetSphereRadius, 6, 6);
  TieTargetSphere.setColor(1, 1, 0);
  TieTargetSphere.setBorderColor(1, 1, 0);
  TieTargetSphere.setDrawFaces(false);
  TieTargetSphere.setDrawBorder(true);

  // Load in sounds.
  if (!YWingLaserSoundBuffer.loadFromFile("Sounds/YWingLaser.wav"))
    std::cout << "YWing Laser sound not loaded." << std::endl;
  else
    YWingLaserSound.setBuffer(YWingLaserSoundBuffer);

  if (!TieLaserSoundBuffer.loadFromFile("Sounds/TIEFire.wav"))
    std::cout << "Tie Laser sound not loaded." << std::endl;
  else
    TieLaserSound.setBuffer(TieLaserSoundBuffer);

  if (!ExplosionSoundBuffer.loadFromFile("Sounds/Boom.wav"))
    std::cout << "Explosion sound not loaded." << std::endl;
  else
    ExplosionSound.setBuffer(ExplosionSoundBuffer);

  if (!WarningSoundBuffer.loadFromFile("Sounds/warning.wav"))
    std::cout << "Warning sound not loaded." << std::endl;
  else
    WarningSound.setBuffer(WarningSoundBuffer);

  setActive();
  setVerticalSync();
  glClearColor(0, 0, 0, 1);
  resize();

  probeInfo.clear();
  tieInfo.clear();
  lasers.clear();
  enemylasers.clear();
  explosions.clear();

  // Set program to display introduction screen.
  StartDisplay();
}

/**
\brief Destructor

Clear allocated memory.

*/

GraphicsEngine::~GraphicsEngine() {
  probeInfo.clear();
  tieInfo.clear();
  lasers.clear();
  enemylasers.clear();
  explosions.clear();
}

/**
\brief Sets the vertical synchronization mode.

*/

void GraphicsEngine::setVerticalSync() {
  if (SetVS) {
    setVerticalSyncEnabled(true);
    setFramerateLimit(60);
  } else {
    setVerticalSyncEnabled(false);
    setFramerateLimit(0);
  }
}

/**
\brief Toggles the vertical synchronization mode.

*/

void GraphicsEngine::toggleVerticalSync() {
  SetVS = !SetVS;
  setVerticalSync();
}

/**
\brief Toggles the information display in the introductory screen.

*/

void GraphicsEngine::toggleDisplayInformation() {
  displayInfoOn = !displayInfoOn;
}

/**
\brief The function responsible for drawing to the OpenGL frame buffer.

This function calls the respective draw functions for the different states of
the game.

*/

void GraphicsEngine::display() {
  if (GameState == 0)
    displayIntro();
  else if (GameState == 1)
    displayGamePLay();
  else if (GameState == 2)
    displayGameOver();
  else if (GameState == 3)
    displayGamepadSetup();

  sf::RenderWindow::display();
  printOpenGLErrors();
}

/**
\brief Displays the introductory screen for the game where the user can see each
ship with information about the ship.

*/

void GraphicsEngine::displayIntro() {
  UpdateDisplay();
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  // Draw game-play area.
  int starty = getSize().y / 20;
  int heighty = getSize().y - 2 * starty;
  glViewport(0, starty, getSize().x, heighty);
  glm::mat4 projection = glm::perspective(
      50.0f * degf, (float)getSize().x / heighty, 0.01f, 1000.0f);

  //  Position the spherical camera.
  glm::vec3 eye = sphcamera.getPosition();
  glm::mat4 view = sphcamera.lookAt();

  //  Draw the cube map space
  glUseProgram(CMprogram);
  glUniformMatrix4fv(glGetUniformLocation(CMprogram, "PVM"), 1, GL_FALSE,
                     glm::value_ptr(projection * view));
  CMSphere.draw();

  //  Draw the currently selected ship.
  if (drawShipDisplay == 0) {
    ywingShip.setEye(eye);
    ywingShip.setProjectionMatrix(projection);
    ywingShip.setViewMatrix(view);
    ywingShip.setModelMatrix(displayYWingInfo.ypr.getWorldTransform());
    ywingShip.draw();
  }

  if (drawShipDisplay == 1) {
    vaderShip.setEye(eye);
    vaderShip.setProjectionMatrix(projection);
    vaderShip.setViewMatrix(view);
    vaderShip.setModelMatrix(displayVaderInfo.ypr.getWorldTransform());
    vaderShip.draw();
  }

  if (drawShipDisplay == 2) {
    tieShip.setEye(eye);
    tieShip.setProjectionMatrix(projection);
    tieShip.setViewMatrix(view);
    tieShip.setModelMatrix(displayTieInfo.ypr.getWorldTransform());
    tieShip.draw();
  }

  if (drawShipDisplay == 3) {
    probe.setEye(eye);
    probe.setProjectionMatrix(projection);
    probe.setViewMatrix(view);
    probe.setModelMatrix(displayProbeInfo.ypr.getWorldTransform());
    probe.draw();
  }

  //  Draw lasers.
  glUseProgram(LaserProgram);
  glUniformMatrix4fv(glGetUniformLocation(LaserProgram, "PVM"), 1, GL_FALSE,
                     glm::value_ptr(projection * view));

  for (unsigned int i = 0; i < lasers.size(); i++) {
    glUniform4fv(glGetUniformLocation(LaserProgram, "color"), 1,
                 glm::value_ptr(lasers[i].getColor()));
    laser.setup(lasers[i].getStart(), lasers[i].getDirection(),
                lasers[i].getLength(), lasers[i].getColor());
    laser.draw();
  }

  if (displayInfoOn) {
    //  Draw Plans
    if (drawShipDisplay != 3) {
      GLfloat aspratio = (GLfloat)getSize().x / heighty;
      glm::mat4 ScreenAspectRatio =
          glm::ortho(-aspratio, aspratio, -1.0f, 1.0f);

      glm::mat4 inv = glm::inverse(ScreenAspectRatio);
      glm::vec4 preImage = inv * glm::vec4(-1, 0, 0, 1);
      float LeftBound = preImage.x;

      GLuint plansprogram = 0;
      float asprat = 1;
      if (drawShipDisplay == 0) {
        plansprogram = YwingPlansProgram;
        asprat = YwingPlansAspectRatio;
      } else if (drawShipDisplay == 1) {
        plansprogram = VaderPlansProgram;
        asprat = VaderPlansAspectRatio;
      } else if (drawShipDisplay == 2) {
        plansprogram = TiePlansProgram;
        asprat = TiePlansAspectRatio;
      }

      float translatex = LeftBound + 0.75 * asprat;
      float translatey = 0.25 * asprat;

      glUseProgram(plansprogram);
      glm::mat4 plansScaleMatrix =
          glm::scale(glm::mat4(1.0), glm::vec3(1.5 * asprat, 1.5, 1));
      glm::mat4 plansTransMatrix =
          glm::translate(glm::mat4(1.0), glm::vec3(translatex, translatey, 0));
      glUniformMatrix4fv(glGetUniformLocation(plansprogram, "PVM"), 1, GL_FALSE,
                         glm::value_ptr(ScreenAspectRatio * plansTransMatrix *
                                        plansScaleMatrix));

      glEnable(GL_BLEND);
      glBlendFunc(GL_SRC_COLOR, GL_ONE_MINUS_SRC_COLOR);
      glDisable(GL_DEPTH_TEST);

      PlansPlane.draw();

      glDisable(GL_BLEND);
      glEnable(GL_DEPTH_TEST);
    }

    text.setScreenSize(getSize().x, heighty);
    text.setColor(1, 1, 1, 0.75);
    int fontsize = 18;
    int baseskip = (int)(1.5 * fontsize);
    int ystart = heighty - 2 * fontsize;
    int rtmr = 15;
    text.setFontSize(fontsize);

    //  Display specifications list.
    if (drawShipDisplay == 0) {
      std::string str = "Y-Wing Starfighter";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr, ystart);
      str = "Length: 23.4 Meters";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - baseskip);
      str = "Single-Pilot";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 2 * baseskip);
      str = "Fighter and Bomber";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 3 * baseskip);
      str = "2 - Taim & Bak IX4 Laser Cannons";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 4 * baseskip);
      str = "2 - Koensayr Ion Jet Engines";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 5 * baseskip);
      str = "Chempat Deflector Shield Generator";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 6 * baseskip);
      str = "Thiodyne 03-R Cryogenic Power Cells";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 7 * baseskip);
      str = "2 - Fabritech ANx-y Sensor Arrays";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 8 * baseskip);
    } else if (drawShipDisplay == 1) {
      std::string str = "Darth Vader's Tie Fighter (Experimental Design)";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr, ystart);
      str = "Length: 9.2 Meters";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - baseskip);
      str = "Single-Pilot";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 2 * baseskip);
      str = "Fighter";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 3 * baseskip);
      str = "2 - Sienar Fleet Systems (SFS) L-s1 Laser Cannons";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 4 * baseskip);
      str = "4 - SFS P-s4 Ion Jet Engines";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 5 * baseskip);
      str = "2 - 10 Segment Solar Array Wings";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 6 * baseskip);
      str = "SFS I-c Solar Ionization Reactor";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 7 * baseskip);
      str = "2 - Fabritech Sensor Arrays";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 8 * baseskip);
    } else if (drawShipDisplay == 2) {
      std::string str = "Tie Fighter";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr, ystart);
      str = "Length: 8.9 Meters";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - baseskip);
      str = "Single-Pilot";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 2 * baseskip);
      str = "Fighter";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 3 * baseskip);
      str = "2 - Sienar Fleet Systems (SFS) L-s1 Laser Cannons";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 4 * baseskip);
      str = "2 - SFS P-s4 Ion Jet Engines";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 5 * baseskip);
      str = "2 - Solar Array Wings";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 6 * baseskip);
      str = "SFS I-a2b Solar Ionization Reactor";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 7 * baseskip);
      str = "2 - Fabritech Sensor Arrays";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 8 * baseskip);
    } else if (drawShipDisplay == 3) {
      std::string str = "Imperial Drone";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr, ystart);

      str = "Length: 4.7 Meters";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - baseskip);
      str = "Unmanned";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 2 * baseskip);
      str = "Communications and Light Defense";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 3 * baseskip);
      str = "1 - Sienar Fleet Systems (SFS) L-a3 Laser Cannon";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 4 * baseskip);
      str = "Light Speed Displacement System";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 5 * baseskip);
      str = "4 - Solar Arrays";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 6 * baseskip);
      str = "SFS I-a Solar Ionization Reactor";
      text.draw(str, getSize().x - text.textWidth(str) - rtmr,
                ystart - 7 * baseskip);
    }
  }

  //  Draw the ship name at the bottom of the screen.
  glDisable(GL_DEPTH_TEST);
  glUseProgram(program2DPass);
  glViewport(0, 0, getSize().x, starty);
  bottomLine.draw();

  text.setScreenSize(getSize().x, starty);
  text.setColor(1, 1, 1, 1);
  text.setFontSize((int)(0.7 * starty));

  std::string ShipString = "Ship";
  if (drawShipDisplay == 0)
    ShipString = "Y-Wing Starfighter";
  else if (drawShipDisplay == 1)
    ShipString = "Darth Vader's Tie Fighter";
  else if (drawShipDisplay == 2)
    ShipString = "Tie Fighter";
  else if (drawShipDisplay == 3)
    ShipString = "Imperial Drone";

  text.draw(ShipString, (getSize().x - text.textWidth(ShipString)) / 2,
            (int)(0.25 * starty));

  // Draw the selection menu at the top of the screen.
  glUseProgram(program2DPass);
  glViewport(0, getSize().y - starty, getSize().x, getSize().y);
  topLine.draw();
  text.setFontSize((int)(0.5 * starty));

  text.setScreenSize(getSize().x, getSize().y);
  text.draw("Start Game: S", 10, (int)(0.3 * starty));

  std::string ShipInfoString = "Ship Views: Y T V D : X = Laser : I = Info.";
  text.draw(ShipInfoString, (getSize().x - text.textWidth(ShipInfoString)) / 2,
            (int)(0.3 * starty));

  int numJoysticks = 0;
  for (int i = 0; i < sf::Joystick::Count; i++)
    if (sf::Joystick::isConnected(i))
      numJoysticks++;

  if (numJoysticks > 0) {
    std::string gampadsetup = "G to Setup Gamepad";
    text.draw(gampadsetup, getSize().x - text.textWidth(gampadsetup) - 10,
              (int)(0.3 * starty));
  }

  glEnable(GL_DEPTH_TEST);
}

/**
\brief Stores the selected axis during the gamepad setup.

*/

void GraphicsEngine::SelectAxis() {
  selectedAxes[axisSelectionNumber] = AxisLetter;
  axisSelectionNumber++;
  ResetGamepadMaxMin();
}

/**
\brief Display of instructions during the gamepad setup.

*/

void GraphicsEngine::displayGamepadSetup() {
  UpdateGamepadSetup();

  glUseProgram(program2DPass);
  glViewport(0, 0, getSize().x, getSize().y);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  text.setScreenSize(getSize().x, getSize().y);
  text.setFontSize(20);
  std::string infodisplay = "";
  int x = 50;

  if (axisSelectionNumber == 0) {
    infodisplay = "Move Yaw axis, left and right ship movement.";
    text.draw(infodisplay, x, getSize().y - 50);
    infodisplay = "Usually horizontal movement with right hand stalk.";
    text.draw(infodisplay, x, getSize().y - 80);
  } else if (axisSelectionNumber == 1) {
    infodisplay = "Move Pitch axis, up and down ship movement.";
    text.draw(infodisplay, x, getSize().y - 50);
    infodisplay = "Usually vertical movement with right hand stalk.";
    text.draw(infodisplay, x, getSize().y - 80);
  } else if (axisSelectionNumber == 2) {
    infodisplay =
        "Move Roll axis, circular ship rotation around its direction.";
    text.draw(infodisplay, x, getSize().y - 50);
    infodisplay = "Usually horizontal movement with left hand stalk.";
    text.draw(infodisplay, x, getSize().y - 80);
  } else if (axisSelectionNumber == 3) {
    infodisplay =
        "Move Speed axis, increase and decrease the speed of the ship.";
    text.draw(infodisplay, x, getSize().y - 50);
    infodisplay = "Usually vertical movement with left hand stalk.";
    text.draw(infodisplay, x, getSize().y - 80);
  } else if (axisSelectionNumber == 4) {
    //  Load to UI and return to viewer.
    for (int i = 0; i < 4; i++) {
      if (strcmp(selectedAxes[i].c_str(), "R") == 0)
        jaxes[i] = sf::Joystick::R;
      else if (strcmp(selectedAxes[i].c_str(), "U") == 0)
        jaxes[i] = sf::Joystick::U;
      else if (strcmp(selectedAxes[i].c_str(), "V") == 0)
        jaxes[i] = sf::Joystick::V;
      else if (strcmp(selectedAxes[i].c_str(), "X") == 0)
        jaxes[i] = sf::Joystick::X;
      else if (strcmp(selectedAxes[i].c_str(), "Y") == 0)
        jaxes[i] = sf::Joystick::Y;
      else if (strcmp(selectedAxes[i].c_str(), "Z") == 0)
        jaxes[i] = sf::Joystick::Z;
    }

    updateJoystickAxes = true;
    StartDisplay();
    axisSelectionNumber = 0;
    return;
  }

  infodisplay = "R - Resets the selection process for current axis.";
  text.draw(infodisplay, x, 80);
  infodisplay = "ENTER - Selects axis.";
  text.draw(infodisplay, x, 50);

  AxisLetter = "R";

  if (selectedJoystick == 0)
    AxisLetter = "R";
  else if (selectedJoystick == 1)
    AxisLetter = "U";
  else if (selectedJoystick == 2)
    AxisLetter = "V";
  else if (selectedJoystick == 3)
    AxisLetter = "X";
  else if (selectedJoystick == 4)
    AxisLetter = "Y";
  else if (selectedJoystick == 5)
    AxisLetter = "Z";

  text.setFontSize(getSize().y - 200);
  text.draw(AxisLetter, (getSize().x - text.textWidth(AxisLetter)) / 2,
            200 - (getSize().y - 1.3 * text.getFontSize()) / 2);
}

/**
\brief Display of the Game Over screen, instructions, and scores.

*/

void GraphicsEngine::displayGameOver() {
  glUseProgram(program2DPass);
  glViewport(0, 0, getSize().x, getSize().y);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  text.setScreenSize(getSize().x, getSize().y);

  int ftsz = 200;
  text.setColor(1, 1, 1, 1);
  text.setFontSize(ftsz);

  while (text.textWidth("Game Over") > getSize().x * 0.9)
    text.setFontSize(--ftsz);

  int x = (getSize().x - text.textWidth("Game Over")) / 2;
  int y = (getSize().y) / 2;

  if (x < 1)
    x = 1;
  if (y < 1)
    y = 1;

  text.draw("Game Over", x, y);

  text.setFontSize(24);
  text.setColor(1, 1, 1, 1);

  std::string infodisplay = "Press S to Start a New Game";
  x = (getSize().x - text.textWidth(infodisplay)) / 2;

  if (x < 1)
    x = 1;

  text.draw(infodisplay, x, 70);

  infodisplay = "Press V to go to Ship View Screen";
  x = (getSize().x - text.textWidth(infodisplay)) / 2;

  if (x < 1)
    x = 1;

  text.draw(infodisplay, x, 40);

  infodisplay = "Press Escape to Quit";
  x = (getSize().x - text.textWidth(infodisplay)) / 2;

  if (x < 1)
    x = 1;

  text.draw(infodisplay, x, 10);

  char scoretext[100];
  sprintf(scoretext, "Final Score: %d", score);
  text.setFontSize(36);

  x = (getSize().x - text.textWidth(scoretext)) / 2;
  y = getSize().y - 40;

  if (x < 1)
    x = 1;
  if (y < 1)
    y = 1;

  text.draw(scoretext, x, y);

  if (newHighScore)
    sprintf(scoretext, "New High Score: %d  Congratulations!", HighScore);
  else
    sprintf(scoretext, "High Score: %d", HighScore);

  text.setFontSize(36);

  x = (getSize().x - text.textWidth(scoretext)) / 2;
  y = getSize().y - 80;

  if (x < 1)
    x = 1;
  if (y < 1)
    y = 1;

  text.draw(scoretext, x, y);
}

/**
\brief Display of the game during play.

*/

void GraphicsEngine::displayGamePLay() {
  float now = GameClock.getElapsedTime().asSeconds();
  UpdateGame();

  //  Sensors:  Determine and store positions and distances to each ship.
  EnemyShipRelativeLocation probesLocation[probeInfo.size()];
  EnemyShipRelativeLocation tiesLocation[tieInfo.size()];
  EnemyShipRelativeLocation vaderLocation;

  glm::mat4 invYwingTrans = glm::inverse(ywingInfo.ypr.getWorldTransform());

  for (unsigned int i = 0; i < probeInfo.size(); i++) {
    glm::vec4 probeTransPos =
        invYwingTrans * glm::vec4(probeInfo[i].ypr.getPosition(), 1);
    probeTransPos = glm::normalize(probeTransPos);
    probesLocation[i].position = probeTransPos;
    probesLocation[i].distance = glm::distance(probeInfo[i].ypr.getPosition(),
                                               ywingInfo.ypr.getPosition());
  }

  for (unsigned int i = 0; i < tieInfo.size(); i++) {
    glm::vec4 tieTransPos =
        invYwingTrans * glm::vec4(tieInfo[i].ypr.getPosition(), 1);
    tieTransPos = glm::normalize(tieTransPos);
    tiesLocation[i].position = tieTransPos;
    tiesLocation[i].distance = glm::distance(tieInfo[i].ypr.getPosition(),
                                             ywingInfo.ypr.getPosition());
  }

  if (showVaderShip) {
    glm::vec4 vadervectorTransPos =
        invYwingTrans * glm::vec4(vaderInfo.ypr.getPosition(), 1);
    vadervectorTransPos = glm::normalize(vadervectorTransPos);
    vaderLocation.position = vadervectorTransPos;
    vaderLocation.distance =
        glm::distance(vaderInfo.ypr.getPosition(), ywingInfo.ypr.getPosition());
  }

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  // Draw game-play area.
  int starty = getSize().y / 20;
  int heighty = getSize().y - 2 * starty;
  glViewport(0, starty, getSize().x, heighty);
  glm::mat4 projection = glm::perspective(
      50.0f * degf, (float)getSize().x / heighty, 0.01f, 600.0f);
  glm::vec3 eye(0, 0, 0);
  glm::mat4 view(1.0);

  if (CameraNumber == 3 || CameraNumber == 5) // Outside cameras.
  {
    float upscale = 2;
    float viewscale = 10;

    if (CameraNumber == 5) {
      upscale = 4;
      viewscale = 20;
    }

    glm::vec3 v = ywingInfo.ypr.getView();
    glm::vec3 u = ywingInfo.ypr.getUp();

    glm::vec3 sv = glm::vec3(viewscale * v.x, viewscale * v.y, viewscale * v.z);
    glm::vec3 su = glm::vec3(upscale * u.x, upscale * u.y, upscale * u.z);

    YPRCamera shipypr;
    shipypr.setPosition(ywingInfo.ypr.getPosition() - sv + su);
    shipypr.setView(v);
    shipypr.setUp(u);
    view = shipypr.lookAt();
    eye = ywingInfo.ypr.getPosition();
  } else if (CameraNumber == 4) // cockpit camera
  {
    view = ywingInfo.ypr.lookAt();
    eye = ywingInfo.ypr.getPosition();
  } else if (CameraNumber == 6) // cockpit camera with ship.
  {
    float upscale = 0.04;
    float viewscale = -0.87;

    glm::vec3 v = ywingInfo.ypr.getView();
    glm::vec3 u = ywingInfo.ypr.getUp();

    glm::vec3 sv = glm::vec3(viewscale * v.x, viewscale * v.y, viewscale * v.z);
    glm::vec3 su = glm::vec3(upscale * u.x, upscale * u.y, upscale * u.z);

    YPRCamera shipypr;
    shipypr.setPosition(ywingInfo.ypr.getPosition() - sv + su);
    shipypr.setView(v);
    shipypr.setUp(u);
    view = shipypr.lookAt();
    eye = ywingInfo.ypr.getPosition();
  }

  //  Draw the cube map space
  glUseProgram(CMprogram);
  glUniformMatrix4fv(
      glGetUniformLocation(CMprogram, "PVM"), 1, GL_FALSE,
      glm::value_ptr(
          projection * view *
          glm::translate(glm::mat4(1.0), ywingInfo.ypr.getPosition())));
  CMSphere.draw();

  //  Draw ships
  bool drawYwing = true;
  bool drawYwingFront = false;

  if (CameraNumber == 4) {
    drawYwing = false;
    drawYwingFront = false;
  } else if (CameraNumber == 6) {
    drawYwing = false;
    drawYwingFront = true;
  }

  if (drawYwing) {
    ywingShip.setEye(eye);
    ywingShip.setProjectionMatrix(projection);
    ywingShip.setViewMatrix(view);
    ywingShip.setModelMatrix(ywingInfo.ypr.getWorldTransform());
    ywingShip.draw();
  }

  if (drawYwingFront) {
    ywingShipFront.setEye(eye);
    ywingShipFront.setProjectionMatrix(projection);
    ywingShipFront.setViewMatrix(view);
    ywingShipFront.setModelMatrix(ywingInfo.ypr.getWorldTransform());
    ywingShipFront.draw();
  }

  if (showVaderShip) {
    if (vaderLocation.position.z > -20) {
      vaderShip.setEye(eye);
      vaderShip.setProjectionMatrix(projection);
      vaderShip.setViewMatrix(view);
      vaderShip.setModelMatrix(vaderInfo.ypr.getWorldTransform());
      vaderShip.draw();
    }
  }

  probe.setEye(eye);
  probe.setProjectionMatrix(projection);
  probe.setViewMatrix(view);

  tieShip.setEye(eye);
  tieShip.setProjectionMatrix(projection);
  tieShip.setViewMatrix(view);

  for (unsigned int i = 0; i < tieInfo.size(); i++) {
    if (tiesLocation[i].position.z > -20) {
      tieShip.setModelMatrix(tieInfo[i].ypr.getWorldTransform());
      tieShip.draw();
    }
  }

  for (unsigned int i = 0; i < probeInfo.size(); i++) {
    if (probesLocation[i].position.z > -20) {
      probe.setModelMatrix(probeInfo[i].ypr.getWorldTransform());
      probe.draw();
    }
  }

  //  Draw targeting spheres.
  if (TargetingSpheresOn) {
    glUseProgram(program);
    turnLightsOff("Lt", 3);
    glLineWidth(1);
    for (unsigned int i = 0; i < probeInfo.size(); i++) {
      if (probesLocation[i].position.z > -20) {
        glUniformMatrix4fv(
            glGetUniformLocation(program, "PVM"), 1, GL_FALSE,
            glm::value_ptr(projection * view *
                           glm::translate(glm::mat4(1.0),
                                          probeInfo[i].ypr.getPosition())));
        ProbeTargetSphere.draw();
      }
    }

    for (unsigned int i = 0; i < tieInfo.size(); i++) {
      if (tiesLocation[i].position.z > -20) {
        glUniformMatrix4fv(
            glGetUniformLocation(program, "PVM"), 1, GL_FALSE,
            glm::value_ptr(
                projection * view *
                glm::translate(glm::mat4(1.0), tieInfo[i].ypr.getPosition())));
        TieTargetSphere.draw();
      }
    }

    if (showVaderShip) {
      if (vaderLocation.position.z > -20) {
        glUniformMatrix4fv(
            glGetUniformLocation(program, "PVM"), 1, GL_FALSE,
            glm::value_ptr(
                projection * view *
                glm::translate(glm::mat4(1.0), vaderInfo.ypr.getPosition())));
        VaderTargetSphere.draw();
      }
    }

    turnLightsOn("Lt", 3);
  }

  //  Draw lasers.
  glUseProgram(LaserProgram);
  glUniformMatrix4fv(glGetUniformLocation(LaserProgram, "PVM"), 1, GL_FALSE,
                     glm::value_ptr(projection * view));

  for (unsigned int i = 0; i < lasers.size(); i++) {
    glUniform4fv(glGetUniformLocation(LaserProgram, "color"), 1,
                 glm::value_ptr(lasers[i].getColor()));
    laser.setup(lasers[i].getStart(), lasers[i].getDirection(),
                lasers[i].getLength(), lasers[i].getColor());
    laser.draw();
  }

  for (unsigned int i = 0; i < enemylasers.size(); i++) {
    glUniform4fv(glGetUniformLocation(LaserProgram, "color"), 1,
                 glm::value_ptr(enemylasers[i].getColor()));
    laser.setup(enemylasers[i].getStart(), enemylasers[i].getDirection(),
                enemylasers[i].getLength(), enemylasers[i].getColor());
    laser.draw();
  }

  // Draw explosions
  glUseProgram(explosionProgram);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_COLOR, GL_ONE_MINUS_SRC_COLOR);

  if (CameraNumber == 4)
    glDisable(GL_DEPTH_TEST);

  for (unsigned int i = 0; i < explosions.size(); i++) {
    glm::mat4 blastTranslate =
        glm::translate(glm::mat4(1.0), explosions[i].getCenter());
    glm::mat4 blastScale =
        glm::scale(glm::mat4(1.0),
                   glm::vec3(explosions[i].getScale(), explosions[i].getScale(),
                             explosions[i].getScale()));
    glm::mat4 blastRotate =
        glm::rotate(glm::mat4(1.0), explosions[i].getRotationAngle(),
                    explosions[i].getRotationVector());

    glUniformMatrix4fv(glGetUniformLocation(explosionProgram, "PVM"), 1,
                       GL_FALSE,
                       glm::value_ptr(projection * view * blastTranslate *
                                      blastScale * blastRotate));

    glUniform1f(glGetUniformLocation(explosionProgram, "fade"),
                explosions[i].getFade());
    explosion.draw();
  }

  if (CameraNumber == 4)
    glEnable(GL_DEPTH_TEST);

  glDisable(GL_BLEND);

  //  Draw cross-hairs
  if (CrossHairsOn) {
    glDisable(GL_DEPTH_TEST);
    float ratio = 1.0 * getSize().x / getSize().y;

    glUseProgram(program2DPass);

    float ycenter = 0;
    float size = 0.20;

    if (CameraNumber == 3)
      ycenter = -0.05;
    else if (CameraNumber == 5)
      ycenter = -0.06;

    if (OnTarget) {
      crossHorzLine.setLine(-size, ycenter, size, ycenter, 1, 0, 0);
      crossVertLine.setLine(0, -size * ratio + ycenter, 0,
                            size * ratio + ycenter, 1, 0, 0);
    } else {
      crossHorzLine.setLine(-size, ycenter, size, ycenter, 0, 0, 1);
      crossVertLine.setLine(0, -size * ratio + ycenter, 0,
                            size * ratio + ycenter, 0, 0, 1);
    }

    crossVertLine.draw();
    crossHorzLine.draw();
    glEnable(GL_DEPTH_TEST);
  }

  //  Draw enemy map on both sides of screen.  Left is long range and right is
  //  short range.
  glDisable(GL_DEPTH_TEST);

  float boxheight = 0.05;
  float boxwidth = 0.05;
  float xpos = 0;
  float ypos = 0;
  float zpos = 0;

  Box b;
  b.setHeight(boxheight);
  b.setWidth(boxwidth);
  b.setDrawFill();

  glUseProgram(program2DPass);
  glViewport(0, starty, getSize().y / 3, getSize().y / 3);

  circle.draw();
  proxcirclecomplete.draw();
  viewLine.draw();
  horizonLine.draw();
  borderBox.draw();

  for (unsigned int i = 0; i < probeInfo.size(); i++) {
    glm::vec4 probeTransPos = probesLocation[i].position;

    xpos = -probeTransPos.x;
    ypos = probeTransPos.y;
    zpos = probeTransPos.z;
    float rad = probesLocation[i].distance / 500;

    glm::vec2 xz = glm::vec2(xpos, zpos);
    xz = glm::normalize(xz);
    b.setCenter(xz.x * rad, xz.y * rad);

    b.setColor(1, 1, 1);

    if (probesLocation[i].distance < 50)
      b.setColor(1, 0.5, 0);

    b.draw();
  }

  for (unsigned int i = 0; i < tieInfo.size(); i++) {
    glm::vec4 tieTransPos = tiesLocation[i].position;

    xpos = -tieTransPos.x;
    ypos = tieTransPos.y;
    zpos = tieTransPos.z;
    float rad = tiesLocation[i].distance / 500;

    glm::vec2 xz = glm::vec2(xpos, zpos);
    xz = glm::normalize(xz);
    b.setCenter(xz.x * rad, xz.y * rad);

    b.setColor(1, 1, 0);

    if (tiesLocation[i].distance < 50)
      b.setColor(1, 0.5, 0);

    b.draw();
  }

  if (showVaderShip) {
    glm::vec4 vadervectorTransPos = vaderLocation.position;

    xpos = -vadervectorTransPos.x;
    ypos = vadervectorTransPos.y;
    zpos = vadervectorTransPos.z;
    float rad = vaderLocation.distance / 500;

    glm::vec2 xz = glm::vec2(xpos, zpos);
    xz = glm::normalize(xz);
    b.setCenter(xz.x * rad, xz.y * rad);

    b.setColor(1, 0, 0);

    if (vaderLocation.distance < 50)
      b.setColor(1, 0.5, 0);

    b.draw();
  }

  glViewport(getSize().x - getSize().y / 3, starty, getSize().y / 3,
             getSize().y / 3);
  circle.draw();
  proxcircle.draw();
  viewLine.draw();
  horizonLine.draw();
  borderBox.draw();

  for (unsigned int i = 0; i < probeInfo.size(); i++) {
    if (probesLocation[i].distance < 100) {
      glm::vec4 probeTransPos = probesLocation[i].position;

      xpos = -probeTransPos.x;
      ypos = probeTransPos.y;
      zpos = probeTransPos.z;
      float rad = probesLocation[i].distance / 100;

      glm::vec2 xz = glm::vec2(xpos, zpos);
      xz = glm::normalize(xz);

      b.setCenter(xz.x * rad, xz.y * rad);
      b.setColor(1, 1, 1);

      if (probesLocation[i].distance < 50)
        b.setColor(1, 0.5, 0);

      b.draw();
    }
  }

  for (unsigned int i = 0; i < tieInfo.size(); i++) {
    if (tiesLocation[i].distance < 100) {
      glm::vec4 tieTransPos = tiesLocation[i].position;

      xpos = -tieTransPos.x;
      ypos = tieTransPos.y;
      zpos = tieTransPos.z;
      float rad = tiesLocation[i].distance / 100;

      glm::vec2 xz = glm::vec2(xpos, zpos);
      xz = glm::normalize(xz);

      b.setCenter(xz.x * rad, xz.y * rad);
      b.setColor(1, 1, 0);

      if (tiesLocation[i].distance < 50)
        b.setColor(1, 0.5, 0);

      b.draw();
    }
  }

  if (showVaderShip) {
    if (vaderLocation.distance < 100) {
      glm::vec4 vadervectorTransPos = vaderLocation.position;

      xpos = -vadervectorTransPos.x;
      ypos = vadervectorTransPos.y;
      zpos = vadervectorTransPos.z;
      float rad = vaderLocation.distance / 100;

      glm::vec2 xz = glm::vec2(xpos, zpos);
      xz = glm::normalize(xz);

      b.setCenter(xz.x * rad, xz.y * rad);
      b.setColor(1, 0, 0);

      if (vaderLocation.distance < 50)
        b.setColor(1, 0.5, 0);

      b.draw();
    }
  }

  glEnable(GL_DEPTH_TEST);

  // Draw enemy map at bottom.
  glDisable(GL_DEPTH_TEST);
  glUseProgram(program2DPass);
  glViewport(0, 0, getSize().x, starty);
  viewLine.draw();
  bottomLine.draw();
  horizonLine.draw();

  boxheight = 0.5;
  boxwidth = 0.5 * (float)starty / getSize().x;
  b.setHeight(boxheight);
  b.setWidth(boxwidth);

  for (unsigned int i = 0; i < probeInfo.size(); i++) {
    glm::vec4 probeTransPos = probesLocation[i].position;

    xpos = -probeTransPos.x;
    ypos = probeTransPos.y;

    if (probeTransPos.z < 0) {
      b.setCenter(xpos, -0.5 - ypos / 2);
      b.setColor(0.5, 0.5, 0.5);
    } else {
      b.setCenter(xpos, 0.5 + ypos / 2);
      b.setColor(1, 1, 1);
    }

    if (probesLocation[i].distance < 50)
      b.setColor(1, 0.5, 0);

    b.draw();
  }

  for (unsigned int i = 0; i < tieInfo.size(); i++) {
    glm::vec4 tieTransPos = tiesLocation[i].position;

    xpos = -tieTransPos.x;
    ypos = tieTransPos.y;

    if (tieTransPos.z < 0) {
      b.setCenter(xpos, -0.5 - ypos / 2);
      b.setColor(0.5, 0.5, 0);
    } else {
      b.setCenter(xpos, 0.5 + ypos / 2);
      b.setColor(1, 1, 0);
    }

    if (tiesLocation[i].distance < 50)
      b.setColor(1, 0.5, 0);

    b.draw();
  }

  if (showVaderShip) {
    glm::vec4 vadervectorTransPos = vaderLocation.position;

    xpos = -vadervectorTransPos.x;
    ypos = vadervectorTransPos.y;

    if (vadervectorTransPos.z < 0) {
      b.setCenter(xpos, -0.5 - ypos / 2);
      b.setColor(0.5, 0, 0);
    } else {
      b.setCenter(xpos, 0.5 + ypos / 2);
      b.setColor(1, 0, 0);
    }

    if (vaderLocation.distance < 50)
      b.setColor(1, 0.5, 0);

    b.draw();
  }

  bottomLine.draw();
  glEnable(GL_DEPTH_TEST);

  // Draw time, score, speed, alarms, and power at top.
  glUseProgram(program2DPass);
  glViewport(0, getSize().y - starty, getSize().x, getSize().y);

  topLine.draw();
  viewLine.draw();

  //  draw proximity alarm.
  if (proxalarm && ((int)(now * 5) % 2 == 0)) {
    b.setColor(1, 0.5, 0);
    b.setHeight(0.08);
    b.setWidth(3 * (float)starty / getSize().x);
    b.setCenter(-11.25 * (float)starty / getSize().x, -0.95);
    b.draw();
  }

  //  draw collision alarm.
  if (collision)
    collisionTime = now;

  if ((now - collisionTime < 3) && ((int)(now * 5) % 2 == 0)) {
    b.setColor(1, 0, 0);
    b.setHeight(0.02);
    b.setWidth(9.35 * (float)starty / getSize().x);
    b.setCenter(-4.8 * (float)starty / getSize().x, -0.98);
    b.draw();
  }

  //  Laser hit indicator
  if (laserHit)
    laserHitTime = now;

  if ((now - laserHitTime < 1) && ((int)(now * 15) % 2 == 0)) {
    b.setColor(1, 1, 0);
    b.setHeight(0.02);
    b.setWidth(9.35 * (float)starty / getSize().x);
    b.setCenter(-4.8 * (float)starty / getSize().x, -0.92);
    b.draw();
  }

  //  Display Power
  boxheight = 0.05;
  boxwidth = 0.3 * (float)starty / getSize().x;

  b.setHeight(boxheight);
  b.setWidth(boxwidth);

  for (float i = 0; i <= PowerLevel + 0.0001; i += 2.5) {
    b.setCenter(1.5 * boxwidth * (i / 2.5) + boxwidth, -0.95);
    if (i <= 25)
      b.setColor(1, 0, 0);
    else if (i <= 50)
      b.setColor(1, 1, 0);
    else
      b.setColor(0, 1, 0);

    b.draw();
  }

  //  Display Velocity

  boxheight = 0.025;
  boxwidth = 0.3 * (float)starty / getSize().x;

  b.setHeight(boxheight);
  b.setWidth(boxwidth);

  for (float i = 0.1; i <= YWingVelocity + 0.1; i += 5) {
    b.setCenter(-1.5 * boxwidth * (i / 5) - boxwidth, -0.95);
    if (i >= 90)
      b.setColor(1, 0, 0);
    else if (i >= 70)
      b.setColor(1, 1, 0);
    else
      b.setColor(0, 1, 0);

    b.draw();
  }

  //  Display Text
  text.setScreenSize(getSize().x, getSize().y);
  text.setColor(1, 1, 1, 1);
  text.setFontSize((int)(0.4 * starty));

  char timetext[100];
  sprintf(timetext, "Time: %.1f", TimeLeft());
  text.draw(timetext, 10, (int)(0.6 * starty));

  char leveltext[100];
  sprintf(leveltext, "Level: %d", GameLevel);
  text.draw(leveltext, 10, (int)(0.2 * starty));

  char scoretext[100];
  sprintf(scoretext, "Score: %d", score);
  int textwidth = text.textWidth(scoretext);
  text.draw(scoretext, getSize().x - textwidth - 10, (int)(0.2 * starty));

  char killtext[100];
  sprintf(killtext, "Tie Kills: %d", tiekills);
  textwidth = text.textWidth(killtext);
  text.draw(killtext, getSize().x - textwidth - 10, (int)(0.6 * starty));
}

/**
\brief Returns the time left for each level.  Used for the count-down timer and
final scoring.

*/

float GraphicsEngine::TimeLeft() {
  // Level Times: 4, 5, 6 minutes.
  return levelStartTime + (GameLevel + 3) * 60 -
         GameClock.getElapsedTime().asSeconds();
}

/**
\brief Starts a new game by resetting all of the game parameters.

*/

void GraphicsEngine::StartGame() {
  TargetingSpheresOn = false;
  CrossHairsOn = true;
  OnTarget = false;
  showVaderShip = false;
  proxalarm = false;
  collision = false;
  laserHit = false;
  EnteringLevel3 = true;
  EnteringLevel2 = true;

  score = 0;
  extraTime = 0;
  PowerLevel = 100;
  YWingVelocity = 0;

  GameLevel = 1;

  levelStartTime = 0;
  collisionTime = -100;
  laserHitTime = -100;
  GameClock.restart();
  tiekills = 0;

  probeInfo.clear();
  tieInfo.clear();
  lasers.clear();
  enemylasers.clear();
  explosions.clear();

  ywingInfo.ypr.PositionCamera(0, 0, 0, 0, 0, -1, 0, 1, 0);
  ywingInfo.LaserFired(0);

  for (int i = 0; i < 10; i++)
    addProbe();

  for (int i = 0; i < 10; i++)
    addTie();

  GameState = 1;
}

/**
\brief Starts the introduction display mode.

*/

void GraphicsEngine::StartDisplay() {
  drawShipDisplay = 0;
  displayInfoOn = true;
  ywingInfo.LaserFired(0);
  displayProbeInfo.LaserFired(0);
  displayTieInfo.LaserFired(0);
  displayVaderInfo.LaserFired(0);
  GameClock.restart();
  ywingInfo.ypr.PositionCamera(0, 0, 0, 0, 0, -1, 0, 1, 0);

  GameState = 0;
}

/**
\brief Starts the gamepad setup mode.

*/

void GraphicsEngine::StartGamepadSetup() {
  bool JoysticksConnected = false;
  for (int i = 0; i < sf::Joystick::Count; i++)
    if (sf::Joystick::isConnected(i))
      JoysticksConnected = true;

  if (JoysticksConnected)
    GameState = 3;
}

/**
\brief Returns the current game state.

- 0 = Introduction screen,
- 1 = Game in progress.
- 2 = Game over.
- 3 = Gamepad setup.

*/

int GraphicsEngine::getGameState() { return GameState; }

/**
\brief Sets the current game state.

- 0 = Introduction screen,
- 1 = Game in progress.
- 2 = Game over.
- 3 = Gamepad setup.

\param gs --- New gamestate value.

*/

void GraphicsEngine::setGameState(int gs) { GameState = gs; }

/**
\brief Sets the current ship number to display in the introductory screen.

- 0 = Ywing
- 1 = Tie Fighter
- 2 = Vader's Tie Fighter
- 3 = Imperial Drone

\param sd --- Ship number to display.

*/

void GraphicsEngine::setShipDisplay(int sd) { drawShipDisplay = sd; }

/**
\brief Sets the current ship number being displayed in the introductory screen.

- 0 = Ywing
- 1 = Tie Fighter
- 2 = Vader's Tie Fighter
- 3 = Imperial Drone

*/

int GraphicsEngine::getShipDisplay() { return drawShipDisplay; }

/**
\brief Initiates a light speed jump of the YWing if there is enough power.

*/

void GraphicsEngine::LightSpeedJump() {
  if (PowerLevel > 10) {
    ywingInfo.ypr.moveForward(1000);
    PowerLevel -= 10;
  }
}

/**
\brief Resets the minimum and maximum arrays used in axis selection during
gamepad setup.

*/

void GraphicsEngine::ResetGamepadMaxMin() {
  for (int i = 0; i < 6; i++) {
    maxAxesValues[i] = -1000;
    minAxesValues[i] = 1000;
  }
}

/**
\brief Allows the user to select the function of the gamepad axes.

*/

void GraphicsEngine::UpdateGamepadSetup() {
  for (int i = 0; i < sf::Joystick::Count; i++)
    if (sf::Joystick::isConnected(i)) {
      float values[6];
      values[0] = sf::Joystick::getAxisPosition(i, sf::Joystick::R);
      values[1] = sf::Joystick::getAxisPosition(i, sf::Joystick::U);
      values[2] = sf::Joystick::getAxisPosition(i, sf::Joystick::V);
      values[3] = sf::Joystick::getAxisPosition(i, sf::Joystick::X);
      values[4] = sf::Joystick::getAxisPosition(i, sf::Joystick::Y);
      values[5] = sf::Joystick::getAxisPosition(i, sf::Joystick::Z);

      for (int j = 0; j < 6; j++) {
        if (values[j] > maxAxesValues[j])
          maxAxesValues[j] = values[j];

        if (values[j] < minAxesValues[j])
          minAxesValues[j] = values[j];
      }
    }

  int maxpos = 0;
  float maxrange = maxAxesValues[0] - minAxesValues[0];

  for (int j = 0; j < 6; j++)
    if (maxAxesValues[j] - minAxesValues[j] > maxrange) {
      maxpos = j;
      maxrange = maxAxesValues[j] - minAxesValues[j];
    }

  selectedJoystick = maxpos;
}

/**
\brief Update function while in the introduction screen.

*/

void GraphicsEngine::UpdateDisplay() {
  float now = GameClock.getElapsedTime().asSeconds();

  for (unsigned int i = 0; i < lasers.size(); i++)
    lasers[i].update(now, 20);

  for (unsigned int i = 0; i < lasers.size(); i++) {
    if (glm::length(ywingInfo.ypr.getPosition() - lasers[i].getStart()) > 1000)
      lasers.erase(lasers.begin() + i);
  }
}

/**
\brief Update function during game play.

*/

void GraphicsEngine::UpdateGame() {
  PowerLevel += 1 / 300.0; // +1% every 5 seconds, regeneration.
  if (PowerLevel > 100)
    PowerLevel = 100;

  OnTarget = false;

  float now = GameClock.getElapsedTime().asSeconds();
  static float lasttime = now;

  //  Update laser positions.
  for (unsigned int i = 0; i < lasers.size(); i++)
    lasers[i].update(now, 20);

  //  Remove lasers outside the game play.
  for (unsigned int i = 0; i < lasers.size(); i++)
    if (glm::length(ywingInfo.ypr.getPosition() - lasers[i].getStart()) > 1000)
      lasers.erase(lasers.begin() + i);

  //  Update enemy laser positions.
  for (unsigned int i = 0; i < enemylasers.size(); i++)
    enemylasers[i].update(now, 20);

  //  Remove lasers outside the game play.
  for (unsigned int i = 0; i < enemylasers.size(); i++)
    if (glm::length(ywingInfo.ypr.getPosition() - enemylasers[i].getStart()) >
        1000)
      enemylasers.erase(enemylasers.begin() + i);

  //  Determine ship hits, remove ships and lasers hit.
  int tieHits[tieInfo.size()];
  int probeHits[probeInfo.size()];
  int laserHits[lasers.size()];
  int enemyLaserHits[enemylasers.size()];
  int vaderHit = 0;

  for (unsigned int i = 0; i < tieInfo.size(); i++)
    tieHits[i] = 0;

  for (unsigned int i = 0; i < probeInfo.size(); i++)
    probeHits[i] = 0;

  for (unsigned int i = 0; i < lasers.size(); i++)
    laserHits[i] = 0;

  for (unsigned int i = 0; i < enemylasers.size(); i++)
    enemyLaserHits[i] = 0;

  for (unsigned int i = 0; i < lasers.size(); i++) {
    for (unsigned int j = 0; j < tieInfo.size(); j++)
      if (lasers[i].intersectSphere(tieInfo[j].ypr.getPosition(),
                                    TieTargetSphereRadius)) {
        tieHits[j] = 1;
        laserHits[i] = 1;
      }

    for (unsigned int j = 0; j < probeInfo.size(); j++)
      if (lasers[i].intersectSphere(probeInfo[j].ypr.getPosition(),
                                    ProbeTargetSphereRadius)) {
        probeHits[j] = 1;
        laserHits[i] = 1;
      }

    if (lasers[i].intersectSphere(vaderInfo.ypr.getPosition(),
                                  VaderTargetSphereRadius) &&
        showVaderShip) {
      vaderHit = 1;
      laserHits[i] = 1;
    }
  }

  proxalarm = false;
  collision = false;
  laserHit = false;

  for (unsigned int i = 0; i < enemylasers.size(); i++) {
    if (enemylasers[i].intersectSphere(ywingInfo.ypr.getPosition(),
                                       VaderTargetSphereRadius)) {
      laserHit = true;
      enemyLaserHits[i] = 1;
    }
  }

  for (unsigned int i = 0; i < probeInfo.size(); i++)
    if (glm::distance(probeInfo[i].ypr.getPosition(),
                      ywingInfo.ypr.getPosition()) < 50) {
      proxalarm = true;

      if (glm::distance(probeInfo[i].ypr.getPosition(),
                        ywingInfo.ypr.getPosition()) <
          ProbeTargetSphereRadius) {
        collision = true;
        probeHits[i] = 1;
      }
    }

  for (unsigned int i = 0; i < tieInfo.size(); i++)
    if (glm::distance(tieInfo[i].ypr.getPosition(),
                      ywingInfo.ypr.getPosition()) < 50) {
      proxalarm = true;

      if (glm::distance(tieInfo[i].ypr.getPosition(),
                        ywingInfo.ypr.getPosition()) < TieTargetSphereRadius) {
        collision = true;
        tieHits[i] = 1;
      }
    }

  if (showVaderShip)
    if (glm::distance(vaderInfo.ypr.getPosition(),
                      ywingInfo.ypr.getPosition()) < 50) {
      proxalarm = true;

      if (glm::distance(vaderInfo.ypr.getPosition(),
                        ywingInfo.ypr.getPosition()) <
          VaderTargetSphereRadius) {
        collision = true;
        vaderHit = 1;
      }
    }

  if (collision)
    PowerLevel -= 25;

  for (unsigned int i = 0; i < tieInfo.size(); i++)
    if (tieHits[i] == 1) {
      score += 250;
      score += glm::distance(tieInfo[i].ypr.getPosition(),
                             ywingInfo.ypr.getPosition());
      tiekills++;
    }

  for (unsigned int i = 0; i < probeInfo.size(); i++)
    if (probeHits[i] == 1) {
      score += 100;
      score += glm::distance(probeInfo[i].ypr.getPosition(),
                             ywingInfo.ypr.getPosition());
    }

  for (unsigned int i = 0; i < enemylasers.size(); i++) {
    if (enemyLaserHits[i] == 1)
      PowerLevel -= 5;
  }

  for (unsigned int i = 0; i < tieInfo.size(); i++)
    if (tieHits[i] == 1)
      addExplosion(tieInfo[i].ypr.getPosition(), 0.1, 50, 1, now);

  for (unsigned int i = 0; i < probeInfo.size(); i++)
    if (probeHits[i] == 1)
      addExplosion(probeInfo[i].ypr.getPosition(), 0.1, 50, 1, now);

  if (vaderHit == 1)
    addExplosion(vaderInfo.ypr.getPosition(), 0.1, 50, 1, now);

  int explosionEnds[explosions.size()];

  for (unsigned int i = 0; i < explosions.size(); i++)
    explosionEnds[i] = 0;

  for (unsigned int i = 0; i < explosions.size(); i++)
    if (explosions[i].explosionEnded(now))
      explosionEnds[i] = 1;

  std::vector<ShipNavInfo> newProbeInfo;
  std::vector<ShipNavInfo> newTieInfo;
  std::vector<LaserInfo> newLasers;
  std::vector<LaserInfo> newEnemyLasers;
  std::vector<ExplosionInfo> newExplotions;

  newProbeInfo.clear();
  newTieInfo.clear();
  newLasers.clear();
  newEnemyLasers.clear();
  newExplotions.clear();

  for (unsigned int i = 0; i < tieInfo.size(); i++)
    if (tieHits[i] == 0)
      newTieInfo.push_back(tieInfo[i]);

  for (unsigned int i = 0; i < probeInfo.size(); i++)
    if (probeHits[i] == 0)
      newProbeInfo.push_back(probeInfo[i]);

  for (unsigned int i = 0; i < lasers.size(); i++)
    if (laserHits[i] == 0)
      newLasers.push_back(lasers[i]);

  for (unsigned int i = 0; i < enemylasers.size(); i++)
    if (enemyLaserHits[i] == 0)
      newEnemyLasers.push_back(enemylasers[i]);

  for (unsigned int i = 0; i < explosions.size(); i++)
    if (explosionEnds[i] == 0)
      newExplotions.push_back(explosions[i]);

  tieInfo.clear();
  probeInfo.clear();
  lasers.clear();
  enemylasers.clear();
  explosions.clear();

  for (unsigned int i = 0; i < newTieInfo.size(); i++)
    tieInfo.push_back(newTieInfo[i]);

  for (unsigned int i = 0; i < newProbeInfo.size(); i++)
    probeInfo.push_back(newProbeInfo[i]);

  if (vaderHit == 1 && showVaderShip) {
    showVaderShip = false;
    score += 500;
    score +=
        glm::distance(vaderInfo.ypr.getPosition(), ywingInfo.ypr.getPosition());
  }

  for (unsigned int i = 0; i < newLasers.size(); i++)
    lasers.push_back(newLasers[i]);

  for (unsigned int i = 0; i < newEnemyLasers.size(); i++)
    enemylasers.push_back(newEnemyLasers[i]);

  for (unsigned int i = 0; i < newExplotions.size(); i++)
    explosions.push_back(newExplotions[i]);

  // Determine if ships are in line of sight of YWing.
  LaserInfo laserinf(glm::vec3(ywingInfo.ypr.getWorldTransform() *
                               glm::vec4(ywingInfo.getLaserStartOffset(0), 1)),
                     ywingInfo.ypr.getView(), 1000);
  LaserInfo laserinf2(glm::vec3(ywingInfo.ypr.getWorldTransform() *
                                glm::vec4(ywingInfo.getLaserStartOffset(1), 1)),
                      ywingInfo.ypr.getView(), 1000);

  for (unsigned int j = 0; j < tieInfo.size(); j++) {
    if (laserinf.intersectSphere(tieInfo[j].ypr.getPosition(),
                                 TieTargetSphereRadius))
      OnTarget = true;
    if (laserinf2.intersectSphere(tieInfo[j].ypr.getPosition(),
                                  TieTargetSphereRadius))
      OnTarget = true;
  }

  for (unsigned int j = 0; j < probeInfo.size(); j++) {
    if (laserinf.intersectSphere(probeInfo[j].ypr.getPosition(),
                                 ProbeTargetSphereRadius))
      OnTarget = true;
    if (laserinf2.intersectSphere(probeInfo[j].ypr.getPosition(),
                                  ProbeTargetSphereRadius))
      OnTarget = true;
  }

  if (showVaderShip) {
    if (laserinf.intersectSphere(vaderInfo.ypr.getPosition(),
                                 VaderTargetSphereRadius))
      OnTarget = true;
    if (laserinf2.intersectSphere(vaderInfo.ypr.getPosition(),
                                  VaderTargetSphereRadius))
      OnTarget = true;
  }

  //  Update explosions.
  for (unsigned int i = 0; i < explosions.size(); i++)
    explosions[i].update(now);

  //  Update ship positions.
  ywingInfo.ypr.moveForward(YWingVelocity / 100 * ywingMaxVel *
                            (now - lasttime));

  for (unsigned int j = 0; j < tieInfo.size(); j++)
    tieInfo[j].update(now, ywingInfo);

  for (unsigned int j = 0; j < probeInfo.size(); j++)
    probeInfo[j].update(now, ywingInfo);

  if (GameLevel == 3 && showVaderShip)
    vaderInfo.update(now, ywingInfo);

  for (unsigned int j = 0; j < tieInfo.size(); j++)
    if (glm::distance(tieInfo[j].ypr.getPosition(),
                      ywingInfo.ypr.getPosition()) > 500)
      resetShipPosition(tieInfo[j]);

  for (unsigned int j = 0; j < probeInfo.size(); j++)
    if (glm::distance(probeInfo[j].ypr.getPosition(),
                      ywingInfo.ypr.getPosition()) > 500)
      resetShipPosition(probeInfo[j]);

  if (glm::distance(vaderInfo.ypr.getPosition(), ywingInfo.ypr.getPosition()) >
      500)
    resetShipPosition(vaderInfo);

  // Fire lasers from enemy ships.
  for (unsigned int j = 0; j < tieInfo.size(); j++)
    if (tieInfo[j].shouldFireLaser())
      addEnemyLaser(tieInfo[j]);

  for (unsigned int j = 0; j < probeInfo.size(); j++)
    if (probeInfo[j].shouldFireLaser())
      addEnemyLaser(probeInfo[j]);

  if (vaderInfo.shouldFireLaser())
    addEnemyLaser(vaderInfo);

  // Add in ships when needed.
  unsigned int NumberOfEnemyShips = 0;

  if (GameLevel == 1)
    NumberOfEnemyShips = 10;
  else if (GameLevel == 2)
    NumberOfEnemyShips = 15;
  else if (GameLevel == 3 && showVaderShip)
    NumberOfEnemyShips = 20;

  while (tieInfo.size() < NumberOfEnemyShips)
    addTie();

  while (probeInfo.size() < NumberOfEnemyShips)
    addProbe();

  //  Sound alarm.
  if (proxalarm || collision || laserHit)
    if (WarningSound.getStatus() != sf::Sound::Playing && !muteSound)
      WarningSound.play();

  lasttime = now;

  //  Update Game level.
  if (tiekills >= 50 && EnteringLevel3) {
    GameLevel = 3;
    EnteringLevel3 = false;
    showVaderShip = true;
    resetShipPosition(vaderInfo);
    vaderInfo.setShipType(2);
    vaderInfo.setSpeed(Random(0.6, 0.9) * ywingMaxVel);
    vaderInfo.setLastUpdateTime(now);
    extraTime += TimeLeft();
    levelStartTime = now;
  } else if (tiekills >= 25 && EnteringLevel2) {
    GameLevel = 2;
    EnteringLevel2 = false;
    extraTime += TimeLeft();
    levelStartTime = now;
  }

  //  Check and process game ending.
  if (PowerLevel <= 0 || (probeInfo.size() == 0 && tieInfo.size() == 0) ||
      TimeLeft() < 0) {
    //  Game over
    //  Add in power Level compensation for score.
    if (PowerLevel > 0)
      score += (int)(PowerLevel * 10);

    //  Add in extra time to score.
    score += (int)(extraTime * 10);

    //  Add in 5000 for game win.
    if (probeInfo.size() == 0 && tieInfo.size() == 0)
      score += 5000;

    //  Check score with high score and reset high score if current is greater.
    GameState = 2;
    HighScore = 0;
    newHighScore = false;

    std::string scorefilename = "HighScore.ywg";

    std::ifstream scorefile(scorefilename.c_str());
    if (scorefile)
      scorefile >> HighScore;

    scorefile.close();

    if (score > HighScore) {
      HighScore = score;
      newHighScore = true;

      std::ofstream newscorefile(scorefilename.c_str());
      if (newscorefile)
        newscorefile << HighScore;

      scorefile.close();
    }
  }
}

/**
\brief Returns a random float between min and max.

\param min --- Smallest number in desired range.
\param max --- Largest number in desired range.

*/

float GraphicsEngine::Random(float min, float max) {
  float randf = ((float)rand()) / RAND_MAX;
  return min + randf * (max - min);
}

/**
\brief Resets the position of a ship to a position that is 100 to 500 units from
the YWing fighter.

\param ship --- Reference to the ship navigational information.

*/

void GraphicsEngine::resetShipPosition(ShipNavInfo &ship) {
  float x;
  float y;
  float z;

  do {
    x = Random(-200, 200);
    y = Random(-200, 200);
    z = Random(-200, 200);
  } while (sqrt(x * x + y * y + z * z) < 100);

  glm::vec3 shippos(x, y, z);
  ship.ypr.setPosition(shippos + ywingInfo.ypr.getPosition());
  ship.ypr.addYaw(Random(0, 360));
  ship.ypr.addPitch(Random(0, 360));
  ship.ypr.addRoll(Random(0, 360));
  ship.setTargetVector(ship.ypr.getView());
}

/**
\brief Adds a drone to the game.

*/

void GraphicsEngine::addProbe() {
  float now = GameClock.getElapsedTime().asSeconds();

  ShipNavInfo thisprobe;

  thisprobe.setNumLasers(1);
  thisprobe.setLaserStartOffset(0, glm::vec3(0, 0, 0));
  resetShipPosition(thisprobe);
  thisprobe.setRotation(Random(0, 10),
                        glm::vec3(Random(0, 10), Random(0, 10), Random(0, 10)));
  thisprobe.setLastUpdateTime(now);

  if (GameLevel > 1)
    thisprobe.setShipType(1);

  probeInfo.push_back(thisprobe);
}

/**
\brief Adds a Tie Fighter to the game.

*/

void GraphicsEngine::addTie() {
  float now = GameClock.getElapsedTime().asSeconds();

  ShipNavInfo thistie;

  thistie.setNumLasers(2);
  thistie.setLaserStartOffset(0, glm::vec3(0.31, -0.83, 0));
  thistie.setLaserStartOffset(1, glm::vec3(-0.31, -0.83, 0));
  resetShipPosition(thistie);
  thistie.setLastUpdateTime(now);

  if (GameLevel == 1) {
    thistie.setSpeed(Random(0.25, 0.5) * ywingMaxVel);
    thistie.setShipType(0);
  } else if (GameLevel == 2) {
    thistie.setSpeed(Random(0.3, 0.6) * ywingMaxVel);
    thistie.setShipType(3);
  } else if (GameLevel == 3) {
    thistie.setSpeed(Random(0.5, 0.75) * ywingMaxVel);
    thistie.setShipType(2);
  }

  tieInfo.push_back(thistie);
}

/**
\brief Adds velocity to the YWing fighter.

\param amt --- Percentage to add.

*/

void GraphicsEngine::addYWingVelocity(float amt) {
  YWingVelocity += amt;

  if (YWingVelocity > 100)
    YWingVelocity = 100;

  if (YWingVelocity < 0)
    YWingVelocity = 0;
}

/**
\brief Adds an explosion to the game.

\param Center --- (x, y, z) coordinate of the center.
\param ScaleStart --- The starting value of the explosion scaling.
\param ScaleMax --- The maximum value of the explosion scaling.
\param Duration --- The length of time the scaling (and fading) will last.
\param time --- Current game time as a timestamp.

*/

void GraphicsEngine::addExplosion(glm::vec3 Center, float ScaleStart,
                                  float ScaleMax, float Duration, float time) {
  ExplosionInfo expl;

  expl.setCenter(Center);
  expl.setScales(ScaleStart, ScaleMax);
  expl.setDuration(Duration);
  expl.setTimeStamp(time);

  explosions.push_back(expl);

  if (!muteSound)
    ExplosionSound.play();
}

/**
\brief Adds a laser blast from the YWing to the game.

*/

void GraphicsEngine::addYWingLaser() {
  float now = GameClock.getElapsedTime().asSeconds();
  int laserposition = ywingInfo.getLastLaserFired();

  if (now - ywingInfo.getLastLaserFiredTime() < 0.1)
    return;

  ywingInfo.LaserFired(now);
  laserposition++;
  laserposition = laserposition % ywingInfo.getNumLasers();
  ywingInfo.setLastLaserFired(laserposition);

  for (int i = 0; i < ywingInfo.getNumLasers(); i++)
    if (laserposition == i) {
      LaserInfo laserinf(
          glm::vec3(ywingInfo.ypr.getWorldTransform() *
                    glm::vec4(ywingInfo.getLaserStartOffset(i), 1)),
          ywingInfo.ypr.getView(), 5);
      laserinf.setTimeStamp(now);
      lasers.push_back(laserinf);
    }

  PowerLevel -=
      0.1; // lose 1% every 10 shots, i.e. 1% per second of continuous fire.
  if (!muteSound)
    YWingLaserSound.play();
}

/**
\brief Adds a laser blast from Vader's ship while in introduction display mode.

*/

void GraphicsEngine::addDisplayVaderLaser() { addEnemyLaser(displayVaderInfo); }

/**
\brief Adds a laser blast from the Tie Fighter while in introduction display
mode.

*/

void GraphicsEngine::addTieDisplayLaser() { addEnemyLaser(displayTieInfo); }

/**
\brief Adds a laser blast from the Drone while in introduction display mode.

*/

void GraphicsEngine::addProbeDisplayLaser() { addEnemyLaser(displayProbeInfo); }

/**
\brief Adds a laser blast from an enemy ship to the game.

\param shipinfo --- Ship that fired.

*/

void GraphicsEngine::addEnemyLaser(ShipNavInfo &shipinfo) {
  float now = GameClock.getElapsedTime().asSeconds();

  if (GameState == 0) // Display Mode
  {
    if (now - shipinfo.getLastLaserFiredTime() < 0.1)
      return;
  } else //  Game play
  {
    if (now - shipinfo.getLastLaserFiredTime() < 0.25)
      return;
  }

  int laserposition = shipinfo.getLastLaserFired();
  shipinfo.LaserFired(now);
  laserposition++;
  laserposition = laserposition % shipinfo.getNumLasers();
  shipinfo.setLastLaserFired(laserposition);

  for (int i = 0; i < shipinfo.getNumLasers(); i++)
    if (laserposition == i) {
      LaserInfo laserinf(
          glm::vec3(shipinfo.ypr.getWorldTransform() *
                    glm::vec4(shipinfo.getLaserStartOffset(i), 1)),
          shipinfo.ypr.getView(), 5);
      laserinf.setTimeStamp(now);
      laserinf.setColor(glm::vec4(0, 1, 0, 1));

      if (GameState == 0)
        lasers.push_back(laserinf);
      else
        enemylasers.push_back(laserinf);
    }

  if (!muteSound)
    TieLaserSound.play();
}

/**
\brief Saves a screenshot of the current display to a file, ScreenShot###.png.

*/

void GraphicsEngine::screenshot() {
  char ssfilename[100];
  sprintf(ssfilename, "ScreenShot%d.png", sscount);
  sf::Vector2u windowSize = getSize();
  sf::Texture texture;
  texture.create(windowSize.x, windowSize.y);
  texture.update(*this);
  sf::Image img = texture.copyToImage();
  img.saveToFile(ssfilename);
  sscount++;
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
\brief Returns a pointer to the spherical camera.

*/

SphericalCamera *GraphicsEngine::getSphericalCamera() { return &sphcamera; }

/**
\brief Returns a pointer to the spherical camera that represents the movable
light..

*/

SphericalCamera *GraphicsEngine::getLtPos() { return &LtPos[0]; }

/**
\brief Returns a pointer to the yaw-pitch-roll camera for the object.

*/

YPRCamera *GraphicsEngine::getYwingYPR() { return &ywingInfo.ypr; }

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
\brief Turns the Ship camera on.

*/

void GraphicsEngine::setShipCameraOn() { CameraNumber = 4; }

/**
\brief Turns the Outside Ship camera on.

*/

void GraphicsEngine::setShipOutsideCameraOn() { CameraNumber = 3; }

/**
\brief Turns the Far Outside Ship camera on.

*/

void GraphicsEngine::setShipFurtherOutsideCameraOn() { CameraNumber = 5; }

/**
\brief Turns the Ship camera on with front of ship visible.

*/

void GraphicsEngine::setShipCameraWithFrontOn() { CameraNumber = 6; }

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
\brief Toggles the display of the targeting spheres.

*/

void GraphicsEngine::toggleTargetingSpheres() {
  TargetingSpheresOn = !TargetingSpheresOn;
}

/**
\brief Toggles the display of the cross hairs.

*/

void GraphicsEngine::toggleCrossHairs() { CrossHairsOn = !CrossHairsOn; }

/**
\brief Toggles the sound.

*/

void GraphicsEngine::toggleSound() { muteSound = !muteSound; }
