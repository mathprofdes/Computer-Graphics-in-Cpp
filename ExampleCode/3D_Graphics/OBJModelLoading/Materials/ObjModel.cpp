#include "ObjModel.h"

/**
\file ObjModel.cpp
\brief Implementation for graphing Wavefront obj files.

\author    Don Spickler
\version   1.3
\date      1/23/2018

*/

/**
\brief Constructor

Default constructor.

*/

ObjModel::ObjModel() {
  program =
      LoadShadersFromFile("ObjVertexShader.glsl", "ObjFragmentShader.glsl");

  if (!program) {
    std::cerr << "Could not load Wavefront Object Shader programs."
              << std::endl;
    exit(EXIT_FAILURE);
  }

  // Turn on the shader & get location of transformation matrix.
  glUseProgram(program);
  PVMLoc = glGetUniformLocation(program, "PVM");
  ModelLoc = glGetUniformLocation(program, "Model");
  NormalLoc = glGetUniformLocation(program, "NormalMatrix");

  numLights = 0;
  GlobalAmbient = glm::vec4(0);

  VBOs.clear();
  MatNames.clear();
  VertexSizes.clear();

  mat.setMaterial(0, 0, 0, 1, 0.6, 0.6, 0.6, 1, 0.6, 0.6, 0.6, 1, 0, 0, 0, 1,
                  0);
}

/**
\brief Destructor

Removes the stored data the clears the memory on the graphics card.

*/

ObjModel::~ObjModel() {
  glBindVertexArray(vboptr);
  glDeleteBuffers(1, &bufptr);

  vertices.clear();
  texcoords.clear();
  normals.clear();
}

/**
\brief Default for derived class.

*/

void ObjModel::LoadDataToGraphicsCard() {}

/**
\brief Loads the data from the vertex, normal, and texture coordinate
vectors to the graphics card.

*/

void ObjModel::LoadDataToGraphicsCard(std::string matname) {
  GLint vPosition = 0;
  GLint vNormal = 2;
  GLint vTex = 3;

  glGenVertexArrays(1, &vboptr);
  glGenBuffers(1, &bufptr);

  VBOs.push_back(vboptr);
  MatNames.push_back(matname);
  VertexSizes.push_back(vertices.size());

  unsigned int vsize = vertices.size() * sizeof(glm::vec3);
  unsigned int nsize = normals.size() * sizeof(glm::vec3);
  unsigned int tsize = texcoords.size() * sizeof(glm::vec2);

  glBindVertexArray(vboptr);
  glBindBuffer(GL_ARRAY_BUFFER, bufptr);
  glBufferData(GL_ARRAY_BUFFER, vsize + nsize + tsize, NULL, GL_DYNAMIC_DRAW);
  glBufferSubData(GL_ARRAY_BUFFER, 0, vsize, &vertices[0]);
  glBufferSubData(GL_ARRAY_BUFFER, vsize, nsize, &normals[0]);
  glBufferSubData(GL_ARRAY_BUFFER, vsize + nsize, tsize, &texcoords[0]);

  glVertexAttribPointer(vPosition, 3, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));
  glVertexAttribPointer(vNormal, 3, GL_FLOAT, GL_FALSE, 0,
                        BUFFER_OFFSET(vsize));
  glVertexAttribPointer(vTex, 2, GL_FLOAT, GL_FALSE, 0,
                        BUFFER_OFFSET(vsize + nsize));

  glEnableVertexAttribArray(vPosition);
  glEnableVertexAttribArray(vNormal);
  glEnableVertexAttribArray(vTex);
}

/**
\brief Loads the material file from the Wavefromt obj file.

*/

bool ObjModel::LoadMateials(std::string path, std::string filename) {
  std::string fullFilename = path + filename;
  FILE *file = fopen(fullFilename.c_str(), "r");

  objMaterial objmat;
  objmat.name = "";
  objmat.mat.setMaterial(0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0);

  if (file == NULL) {
    std::cout << "Cannot open file: " << filename << std::endl;
    return false;
  }

  bool finished = false;
  bool firstmat = true;

  while (!finished) {
    char lineHeader[512];

    int res = fscanf(file, "%s", lineHeader);
    if (res == EOF) {
      finished = true;
      mats.push_back(objmat);
    } else {
      if (strcmp(lineHeader, "newmtl") == 0) {
        char MaterialName[4096];
        fscanf(file, "%s", MaterialName);

        if (firstmat) {
          objmat.name = MaterialName;
          firstmat = false;
        } else {
          mats.push_back(objmat);
          objmat.name = MaterialName;
          objmat.mat.setMaterial(0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1,
                                 0);
        }
      } else if (strcmp(lineHeader, "Ns") == 0) {
        float sh = 0;
        int matches = fscanf(file, "%f\n", &sh);
        if (matches == 1)
          objmat.mat.setShininess(sh);
      } else if (strcmp(lineHeader, "Ka") == 0) {
        glm::vec4 color;
        color.a = 0;
        int matches = fscanf(file, "%f %f %f\n", &color.r, &color.g, &color.b);
        if (matches == 3)
          objmat.mat.setAmbient(color);
      } else if (strcmp(lineHeader, "Kd") == 0) {
        glm::vec4 color;
        color.a = 0;
        int matches = fscanf(file, "%f %f %f\n", &color.r, &color.g, &color.b);
        if (matches == 3)
          objmat.mat.setDiffuse(color);
      } else if (strcmp(lineHeader, "Ks") == 0) {
        glm::vec4 color;
        color.a = 0;
        int matches = fscanf(file, "%f %f %f\n", &color.r, &color.g, &color.b);
        if (matches == 3)
          objmat.mat.setSpecular(color);
      } else if (strcmp(lineHeader, "Ke") == 0) {
        glm::vec4 color;
        color.a = 0;
        int matches = fscanf(file, "%f %f %f\n", &color.r, &color.g, &color.b);
        if (matches == 3)
          objmat.mat.setEmission(color);
      }
    }
  }
  fclose(file);
  return true;
}

/**
\brief Loads the data from a Wavefront obj file and stores the data in
the vertex, normal, and texture coordinate vectors.  Finally, the loader
method is called to load the data to the graphics card.

*/

bool ObjModel::Load(std::string path, std::string filename) {
  std::vector<unsigned int> vertexIndices, texIndices, normalIndices;
  std::vector<glm::vec3> file_vertices;
  std::vector<glm::vec2> file_texcoords;
  std::vector<glm::vec3> file_normals;

  std::string nextmatname = "";
  std::string matname = "";
  bool firstfaceset = true;

  std::string fullFilename = path + filename;

  FILE *file = fopen(fullFilename.c_str(), "r");

  if (file == NULL) {
    std::cout << "Cannot open file: " << filename << std::endl;
    return false;
  }

  vertices.clear();
  texcoords.clear();
  normals.clear();

  bool finished = false;
  while (!finished) {
    char lineHeader[512];

    int res = fscanf(file, "%s", lineHeader);
    if (res == EOF) {
      finished = true;
    } else {
      if (strcmp(lineHeader, "mtllib") == 0) {
        char MaterialFilename[4096];
        fscanf(file, "%s", MaterialFilename);
        std::string matfile = MaterialFilename;

        LoadMateials(path, matfile);

        /*
        //  test material loading
        std::cout << mats.size() << std::endl;

        for (int i = 0; i < mats.size(); i++)
        {
            std::cout << mats[i].name << std::endl;

            glm::vec4 vec = mats[i].mat.getAmbient();
            std::cout << vec.r << "  " << vec.g << "  " << vec.b << "  " <<
        vec.a << std::endl;

            vec = mats[i].mat.getDiffuse();
            std::cout << vec.r << "  " << vec.g << "  " << vec.b << "  " <<
        vec.a << std::endl;

            vec = mats[i].mat.getSpecular();
            std::cout << vec.r << "  " << vec.g << "  " << vec.b << "  " <<
        vec.a << std::endl;

            vec = mats[i].mat.getEmission();
            std::cout << vec.r << "  " << vec.g << "  " << vec.b << "  " <<
        vec.a << std::endl;

            std::cout << mats[i].mat.getShininess() << std::endl << std::endl;
        }
        //*/

      } else if (strcmp(lineHeader, "usemtl") == 0) {
        matname = nextmatname;
        char MaterialName[4096];
        fscanf(file, "%s", MaterialName);
        nextmatname = MaterialName;

        if (firstfaceset) {
          firstfaceset = false;
        } else {
          for (unsigned int i = 0; i < vertexIndices.size(); i++) {
            unsigned int vertexIndex = vertexIndices[i];
            glm::vec3 vertex = file_vertices[vertexIndex - 1];
            vertices.push_back(vertex);
          }

          for (unsigned int i = 0; i < normalIndices.size(); i++) {
            unsigned int normalIndex = normalIndices[i];
            glm::vec3 normal = file_normals[normalIndex - 1];
            normals.push_back(normal);
          }

          for (unsigned int i = 0; i < texIndices.size(); i++) {
            unsigned int texIndex = texIndices[i];
            glm::vec2 texcoord = file_texcoords[texIndex - 1];
            texcoords.push_back(texcoord);
          }

          LoadDataToGraphicsCard(matname);

          vertexIndices.clear();
          texIndices.clear();
          normalIndices.clear();
          vertices.clear();
          texcoords.clear();
          normals.clear();
        }
      } else if (strcmp(lineHeader, "v") == 0) {
        glm::vec3 vertex;
        fscanf(file, "%f %f %f\n", &vertex.x, &vertex.y, &vertex.z);
        file_vertices.push_back(vertex);
      } else if (strcmp(lineHeader, "vt") == 0) {
        glm::vec2 tex;
        fscanf(file, "%f %f\n", &tex.x, &tex.y);
        file_texcoords.push_back(tex);
      } else if (strcmp(lineHeader, "vn") == 0) {
        glm::vec3 normal;
        fscanf(file, "%f %f %f\n", &normal.x, &normal.y, &normal.z);
        file_normals.push_back(normal);
      } else if (strcmp(lineHeader, "f") == 0) {
        unsigned int vertexIndex[3], uvIndex[3], normalIndex[3];

        vertexIndex[0] = 1;
        vertexIndex[1] = 1;
        vertexIndex[2] = 1;
        uvIndex[0] = 1;
        uvIndex[1] = 1;
        uvIndex[2] = 1;
        normalIndex[0] = 1;
        normalIndex[1] = 1;
        normalIndex[2] = 1;

        long filepos = ftell(file);
        int matches = fscanf(file, "%d/%d/%d %d/%d/%d %d/%d/%d\n",
                             &vertexIndex[0], &uvIndex[0], &normalIndex[0],
                             &vertexIndex[1], &uvIndex[1], &normalIndex[1],
                             &vertexIndex[2], &uvIndex[2], &normalIndex[2]);
        if (matches == 9) {
          vertexIndices.push_back(vertexIndex[0]);
          vertexIndices.push_back(vertexIndex[1]);
          vertexIndices.push_back(vertexIndex[2]);
          texIndices.push_back(uvIndex[0]);
          texIndices.push_back(uvIndex[1]);
          texIndices.push_back(uvIndex[2]);
          normalIndices.push_back(normalIndex[0]);
          normalIndices.push_back(normalIndex[1]);
          normalIndices.push_back(normalIndex[2]);
        } else {
          fseek(file, filepos, SEEK_SET);
          matches = fscanf(file, "%d//%d %d//%d %d//%d\n", &vertexIndex[0],
                           &normalIndex[0], &vertexIndex[1], &normalIndex[1],
                           &vertexIndex[2], &normalIndex[2]);
          if (matches == 6) {
            vertexIndices.push_back(vertexIndex[0]);
            vertexIndices.push_back(vertexIndex[1]);
            vertexIndices.push_back(vertexIndex[2]);
            normalIndices.push_back(normalIndex[0]);
            normalIndices.push_back(normalIndex[1]);
            normalIndices.push_back(normalIndex[2]);
          } else {
            fseek(file, filepos, SEEK_SET);
            matches = fscanf(file, "%d/%d %d/%d %d/%d\n", &vertexIndex[0],
                             &uvIndex[0], &vertexIndex[1], &uvIndex[1],
                             &vertexIndex[2], &uvIndex[2]);
            if (matches == 6) {
              vertexIndices.push_back(vertexIndex[0]);
              vertexIndices.push_back(vertexIndex[1]);
              vertexIndices.push_back(vertexIndex[2]);
              texIndices.push_back(uvIndex[0]);
              texIndices.push_back(uvIndex[1]);
              texIndices.push_back(uvIndex[2]);
            } else {
              fseek(file, filepos, SEEK_SET);
              matches = fscanf(file, "%d %d %d\n", &vertexIndex[0],
                               &vertexIndex[1], &vertexIndex[2]);
              if (matches == 3) {
                vertexIndices.push_back(vertexIndex[0]);
                vertexIndices.push_back(vertexIndex[1]);
                vertexIndices.push_back(vertexIndex[2]);
              } else {
                std::cout << "File read error" << std::endl;
                return false;
              }
            }
          }
        }
      }
    }
  }

  for (unsigned int i = 0; i < vertexIndices.size(); i++) {
    unsigned int vertexIndex = vertexIndices[i];
    glm::vec3 vertex = file_vertices[vertexIndex - 1];
    vertices.push_back(vertex);
  }

  for (unsigned int i = 0; i < normalIndices.size(); i++) {
    unsigned int normalIndex = normalIndices[i];
    glm::vec3 normal = file_normals[normalIndex - 1];
    normals.push_back(normal);
  }

  for (unsigned int i = 0; i < texIndices.size(); i++) {
    unsigned int texIndex = texIndices[i];
    glm::vec2 texcoord = file_texcoords[texIndex - 1];
    texcoords.push_back(texcoord);
  }

  matname = nextmatname;
  LoadDataToGraphicsCard(matname);

  vertexIndices.clear();
  texIndices.clear();
  normalIndices.clear();
  vertices.clear();
  texcoords.clear();
  normals.clear();

  fclose(file);
  return true;
}

/**
\brief Draws the object.

*/

void ObjModel::draw() {
  glUseProgram(program);

  for (unsigned int i = 0; i < VBOs.size(); i++) {
    std::string matname = MatNames[i];
    Material sectionmat = mat;

    for (unsigned int j = 0; j < mats.size(); j++)
      if (matname.compare(mats[j].name) == 0)
        sectionmat = mats[j].mat;

    loadMaterial(sectionmat);

    glBindVertexArray(VBOs[i]);
    glDrawArrays(GL_TRIANGLES, 0, VertexSizes[i]);
  }
}

/**
\brief Loads the material structure to the shader material structure.

*/

void ObjModel::loadMaterial() {
  glUseProgram(program);

  glUniform4fv(glGetUniformLocation(program, "Mat.ambient"), 1,
               glm::value_ptr(mat.getAmbient()));
  glUniform4fv(glGetUniformLocation(program, "Mat.diffuse"), 1,
               glm::value_ptr(mat.getDiffuse()));
  glUniform4fv(glGetUniformLocation(program, "Mat.specular"), 1,
               glm::value_ptr(mat.getSpecular()));
  glUniform4fv(glGetUniformLocation(program, "Mat.emission"), 1,
               glm::value_ptr(mat.getEmission()));
  glUniform1f(glGetUniformLocation(program, "Mat.shininess"),
              mat.getShininess());
}

/**
\brief Loads the material structure to the shader material structure.

\param Mat --- Material structure to load.

*/

void ObjModel::loadMaterial(Material Mat) {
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
\brief Sets the material structure to the object material structure.

\param Mat --- Material structure to set.

*/

void ObjModel::setMaterial(Material Mat) {
  mat = Mat;
  loadMaterial();
}

/**
\brief Loads a single light into a light array in the shader.

\param Lt --- Light to load.

\param name --- The name of the array in the shader.

\param i --- The index of the light to load.

*/

void ObjModel::LoadLight(Light Lt, std::string name, int i) {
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

void ObjModel::LoadLights(Light Lt[], std::string name, int num) {
  for (int i = 0; i < num; i++)
    LoadLight(Lt[i], name.c_str(), i);
}

/**
\brief Turns the light at index i on.

\param name --- The name of the array in the shader.

\param i --- The index of the light to turn on.

*/

void ObjModel::turnLightOn(std::string name, int i) {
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

void ObjModel::turnLightOff(std::string name, int i) {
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

void ObjModel::turnLightsOn(std::string name, int num) {
  for (int i = 0; i < num; i++)
    turnLightOn(name.c_str(), i);
}

/**
\brief Turns the first num lights off.

\param name --- The name of the array in the shader.

\param num --- Number of lights to turn off.

*/

void ObjModel::turnLightsOff(std::string name, int num) {
  for (int i = 0; i < num; i++)
    turnLightOff(name.c_str(), i);
}

/**
\brief Sets the global view matrix to the object view matrix.

*/

void ObjModel::setViewMatrix(glm::mat4 viewMatrix) {
  view = viewMatrix;
  glUseProgram(program);
  glUniformMatrix4fv(PVMLoc, 1, GL_FALSE,
                     glm::value_ptr(projection * view * model));
}

/**
\brief Sets the global projection matrix to the object projection matrix.

*/

void ObjModel::setProjectionMatrix(glm::mat4 projectionMatrix) {
  projection = projectionMatrix;
  glUseProgram(program);
  glUniformMatrix4fv(PVMLoc, 1, GL_FALSE,
                     glm::value_ptr(projection * view * model));
}

/**
\brief Sets the object model matrix.  Also calculates and loads the PVM matrix
and normal matrices.

\param modelMatrix --- glm::mat4 that represents the model matrix.

*/

void ObjModel::setModelMatrix(glm::mat4 modelMatrix) {
  model = modelMatrix;
  glUseProgram(program);
  glUniformMatrix4fv(PVMLoc, 1, GL_FALSE,
                     glm::value_ptr(projection * view * model));

  glUniformMatrix4fv(ModelLoc, 1, GL_FALSE, glm::value_ptr(model));
  glm::mat3 nM(model);
  glm::mat3 normalMatrix = glm::transpose(glm::inverse(nM));
  glUniformMatrix3fv(NormalLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));
}

/**
\brief Sets the number of lights.

\param num --- the number of lights to use.

*/

void ObjModel::setNumberOfLights(int num) {
  if (num < 0)
    num = 0;
  if (num > MaxLights)
    num = MaxLights;

  numLights = num;

  glUseProgram(program);
  glUniform1i(glGetUniformLocation(program, "numLights"), numLights);
}

/**
\brief Sets a light value.

\param num --- the number of the light to set.

\param light --- the Light struct with the light information.

*/

void ObjModel::setLight(int num, Light light) {
  if (num < 0 || num >= MaxLights)
    return;

  lt[num] = light;
  LoadLight(lt[num], "Lt", num - 1);
}

/**
\brief Gets a light value.

\param num --- the number of the light to get.

\return Light object in position num.

*/

Light ObjModel::getLight(int num) {
  Light retlight;
  if (num < 0 || num >= MaxLights)
    return retlight;

  return lt[num];
}

/**
\brief Sets the global ambient color.

\param ga --- glm::vec4 holding the (r, g, b, a) for the global ambient.

*/

void ObjModel::setGlobalAmbient(glm::vec4 ga) {
  GlobalAmbient = ga;
  glUseProgram(program);
  glUniform4fv(glGetUniformLocation(program, "GlobalAmbient"), 1,
               glm::value_ptr(GlobalAmbient));
}

/**
\brief Sets the position of the camera, used for lighting calculations.

\param Eye --- glm::vec3 holding the (x, y, z) position of the camera.

*/

void ObjModel::setEye(glm::vec3 Eye) {
  eye = Eye;
  glUseProgram(program);
  glUniform3fv(glGetUniformLocation(program, "eye"), 1, glm::value_ptr(eye));
}

/**
\brief Turns a light on.

\param num --- number of the light to turn on.

*/

void ObjModel::turnLightOn(int num) {
  if (num < 0 || num >= MaxLights)
    return;

  glUseProgram(program);
  char locID[100];
  sprintf(locID, "%s[%d].%s", "Lt", num, "on");
  glUniform1i(glGetUniformLocation(program, locID), true);
}

/**
\brief Turns a light off.

\param num --- number of the light to turn off.

*/

void ObjModel::turnLightOff(int num) {
  if (num < 0 || num >= MaxLights)
    return;

  glUseProgram(program);
  char locID[100];
  sprintf(locID, "%s[%d].%s", "Lt", num, "on");
  glUniform1i(glGetUniformLocation(program, locID), false);
}
