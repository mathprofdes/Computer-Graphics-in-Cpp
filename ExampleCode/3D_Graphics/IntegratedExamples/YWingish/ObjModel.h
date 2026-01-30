#ifndef OBJMODEL_H_INCLUDED
#define OBJMODEL_H_INCLUDED

#ifdef __APPLE__
#include <OpenGL/gl3.h>
#include <OpenGL/glu.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <SFML/Graphics.hpp> // Used only for image loading.

#include <fstream>
#include <iostream>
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
\version   1.4
\date      6/10/2018

*/

/**
\class ObjModel

\brief Model loader class for simple Wavefront obj files.

Loads in a simple Wavefront obj file, one that contains vertex, normal, and
texture coordinate data.  The vertex data must be in triangulated form.  This
version also reads in material data and segments face groups by material type,
including textures.

Tags that are supported are the standard ambient, diffuse, specular, emission,
and shininess exponent in addition to textures, that is, Ka, Kd, Ks, Ke, Ns,
map_Ka, map_Kd, and map_Ks.

This version uses its own shader programs in order to keep the loading and
graphing of the models encapsulated, there is one shader program for each
segment of the model. It is also designed to be easily manipulated from an
external method.  Since this version uses its own shaders, lights, along with
the projection, viewing, and model matrices must be loaded from an external
controling method.

Code was altered from Tutorial 7 : Model loading from
http://www.opengl-tutorial.org/.

*/

/**
\class objMaterial

\brief Struct that holds all of the material information stored in the object's
materials file.

This struct will store a single material form the object's materials file,
including the filenames of each of the textures associated with the material.

*/
struct objMaterial {
  std::string
      name;     ///< Material name, these are specified in the materials file.
  Material mat; ///< Material attributes, ambient, diffuse, specular, shininess
                ///< exponent, ...
  std::string ATextureFile; ///< Filename for the Ambient texture.
  std::string DTextureFile; ///< Filename for the Diffuse texture.
  std::string STextureFile; ///< Filename for the Specular texture.
};

/**
\class objTexture

\brief Struct that holds all of the texture information for each texture in the
object's materials file.

Specifically, it holds the image filename along with the loaded texture.

*/
struct objTexture {
  std::string Filename; ///< Filename for the texture.
  sf::Image Texture; ///< SFML Image object holding the image information of the
                     ///< texture.
};

#define MaxLights 10

class ObjModel : public Shape {
private:
  GLuint vboptr; ///< ID for the VBO.
  GLuint bufptr; ///< ID for the array buffer.

  std::vector<GLuint> VBOs;          ///< Vector for storing the VBO addresses.
  std::vector<std::string> MatNames; ///< Vector for storing the Material names.
  std::vector<unsigned int>
      VertexSizes; ///< Vector for storing the vertex set sizes.

  glm::mat4 projection; ///< Projection Matrix
  glm::mat4 view;       ///< View Matrix
  glm::mat4 model;      ///< Model Matrix

  std::vector<glm::vec3> vertices; ///< Vector for storing the vertex data.
  std::vector<glm::vec2>
      texcoords; ///< Vector for storing the texture coordinate data.
  std::vector<glm::vec3>
      normals; ///< Vector for storing the normal vector data.

  std::vector<objMaterial> mats; ///< Vector for storing the object materials.
  std::vector<objTexture> textures; ///< Vector for storing the object textures.

  std::vector<GLuint>
      programs; ///< Vector for storing the GLSL program addresses.

  Material mat;        ///< Default material for the object.
  Light lt[MaxLights]; ///< Light object.
  int numLights;       ///< Number of lights.

  glm::vec4 GlobalAmbient; ///< Global Ambient for lighting.
  glm::vec3 eye;           ///< Camera position.

  float
      texRatio; ///< Material texture ratio, r to texture and (1-r) to material.
  float scaleFactor;         ///< Factor to scale object.
  glm::vec3 translateAmount; ///< Amount to translate the object, helps to align
                             ///< the object to a particular center point.
  glm::vec3 rotateVector; ///< Vector to rotate the object data around, helping
                          ///< to align the object to a particular orientation.
  float rotateAngle; ///< Angle to rotate the object data around, helping to
                     ///< align the object to a particular orientation.

  glm::mat4 adjustMatrix; ///< Internally used, the matrix transformation to do
                          ///< the rotation, scaling, and translation defined by
                          ///< those attributes.

  std::string fragShader; ///< Fragment shader for rendering.
  std::string vertShader; ///< Vertex shader for rendering.

  void LoadDataToGraphicsCard(std::string matname);

  void turnLightOn(GLuint program, std::string name, int i);
  void turnLightOff(GLuint program, std::string name, int i);
  void LoadLights(GLuint program, Light Lt[], std::string name, int num);
  void LoadLight(GLuint program, Light Lt, std::string name, int i);

  std::string RemovePath(std::string filename);

  void setViewMatrix(GLuint program);
  void setProjectionMatrix(GLuint program);
  void setModelMatrix(GLuint program);
  void setEye(GLuint program);

public:
  ObjModel();
  ~ObjModel();

  void LoadDataToGraphicsCard();

  bool Load(std::string path, std::string filename);
  bool LoadMateials(std::string path, std::string filename);
  bool LoadTextures(std::string path);
  bool LoadPrograms();

  void loadMaterial();
  void loadMaterial(Material Mat);
  void loadMaterial(GLuint program, Material mat);
  void setMaterial(Material Mat);

  void loadTexture(GLuint program, sf::Image tex, std::string name);

  void setNumberOfLights(int num);
  void setLight(int num, Light light);
  Light getLight(int num);
  void setGlobalAmbient(glm::vec4 ga);

  void turnLightOn(int num);
  void turnLightOff(int num);

  void turnLightOnOff(int num, bool setting);

  void setViewMatrix(glm::mat4 viewMatrix);
  void setProjectionMatrix(glm::mat4 projectionMatrix);
  void setModelMatrix(glm::mat4 modelMatrix);
  void setEye(glm::vec3 Eye);
  void setScaleFactor(float sfac);
  void setTranslation(glm::vec3 t);
  void setRotation(glm::vec3 rv, float ang);
  void setRotationVector(glm::vec3 rv);
  void setRotationAngle(float ang);
  void setAllAdjustments(float scale, glm::vec3 t, glm::vec3 rv, float ang);
  void setAdjustmentMatrix();

  void setTextureRatio(float texR);

  void draw();
};

#endif // OBJMODEL_H_INCLUDED
