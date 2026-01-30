#ifndef OBJMODEL_H_INCLUDED
#define OBJMODEL_H_INCLUDED

#ifdef __APPLE__
#include <OpenGL/gl3.h>
#include <OpenGL/glu.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

#include <fstream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <stdlib.h>
#include <string>
#include <vector>

#include "Light.h"
#include "LoadShaders.h"
#include "Material.h"
#include "Shape.h"
#include "SupportFunctions.h"

/**
\file ObjModel.h
\brief Header file for ObjModel.cpp

\author    Don Spickler
\version   1.3
\date      1/23/2018

*/

/**
\class ObjModel

\brief Model loader class for simple Wavefront obj files.

Loads in a simple Wavefront obj file, one that contains only vertex, normal, and
texture coordinate data.  No other data is read in and the vertex data most be
in triangulated form.

This version uses its own shader programs in order to keep the loading and
graphing of the models encapsulated.  It is also designed to be easily
manipulated from an external method.  Since this version uses its own shaders,
lights, along with the projection, viewing, and model matrices must be loaded
from an external controling method.

Code was altered from Tutorial 7 : Model loading from
http://www.opengl-tutorial.org/.

*/

#define MaxLights 10

class ObjModel : public Shape {
private:
  GLuint vboptr; ///< ID for the VBO.
  GLuint bufptr; ///< ID for the array buffer.
  GLuint eboptr; ///< ID for the index array buffer.

  GLuint ModelLoc;  ///< Location ID of the Model matrix in the shader.
  GLuint NormalLoc; ///< Location ID of the Normal matrix in the shader.
  GLuint PVMLoc;    ///< Location ID of the PVM matrix in the shader.
  GLuint program;   ///< ID of the shader program.

  glm::mat4 projection; ///< Projection Matrix
  glm::mat4 view;       ///< View Matrix
  glm::mat4 model;      ///< Model Matrix

  std::vector<glm::vec3> vertices; ///< Vector for storing the vertex data.
  std::vector<glm::vec2>
      texcoords; ///< Vector for storing the texture coordinate data.
  std::vector<glm::vec3>
      normals; ///< Vector for storing the normal vector data.

  Material mat;        ///< Material of the current object.
  Light lt[MaxLights]; ///< Light object.
  int numLights;       ///< Number of lights.

  glm::vec4 GlobalAmbient; ///< Global Ambient for lighting.
  glm::vec3 eye;           ///< Camera position.

  void LoadDataToGraphicsCard();

  void turnLightOn();
  void turnLightOff();
  void turnLightOn(std::string name, int i);
  void turnLightOff(std::string name, int i);
  void turnLightsOn(std::string name, int num);
  void turnLightsOff(std::string name, int num);

  void LoadLights(Light Lt[], std::string name, int num);
  void LoadLight(Light Lt, std::string name, int i);

public:
  ObjModel();
  ~ObjModel();

  bool Load(std::string path, std::string filename);

  void loadMaterial();
  void setMaterial(Material Mat);
  void loadMatrices(glm::mat4 projection, glm::mat4 view, glm::mat4 model,
                    GLuint PVMLocation, GLuint ModelLocation,
                    GLuint NormalLocation);

  void setNumberOfLights(int num);
  void setLight(int num, Light light);
  Light getLight(int num);
  void setGlobalAmbient(glm::vec4 ga);

  void turnLightOn(int num);
  void turnLightOff(int num);

  void setViewMatrix(glm::mat4 viewMatrix);
  void setProjectionMatrix(glm::mat4 projectionMatrix);
  void setModelMatrix(glm::mat4 modelMatrix);
  void setEye(glm::vec3 Eye);

  void draw();
};

#endif // OBJMODEL_H_INCLUDED
