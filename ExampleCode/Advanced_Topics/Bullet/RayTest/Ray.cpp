#include "Ray.h"

/**
\file Ray.cpp

\brief Implementation file for the Ray class.

\author    Don Spickler
\version   1.2
\date      2/27/2018

*/

/**
\brief Constructor, default.

Generates IDs, sets default ray positions and color, finally loads data to the
graphics card.

*/

Ray::Ray() {
  GenArrayIDs();

  From = glm::vec3(0, 0, 0);
  To = glm::vec3(1, 1, 1);
  Color = glm::vec4(1, 1, 1, 1);

  LoadDataToGraphicsCard();
}

/**
\brief Constructor

Generates IDs, sets ray positions and default color, finally loads data to the
graphics card.

\param fx --- From x coordinate.
\param fy --- From y coordinate.
\param fz --- From z coordinate.

\param tx --- To x coordinate.
\param ty --- To y coordinate.
\param tz --- To z coordinate.

*/

Ray::Ray(GLfloat fx, GLfloat fy, GLfloat fz, GLfloat tx, GLfloat ty,
         GLfloat tz) {
  GenArrayIDs();

  From = glm::vec3(fx, fy, fz);
  To = glm::vec3(tx, ty, tz);
  Color = glm::vec4(1, 1, 1, 1);

  LoadDataToGraphicsCard();
}

/**
\brief Constructor

Generates IDs, sets ray positions and default color, finally loads data to the
graphics card.

\param from --- From vector, position.
\param to --- To vector, position.

*/

Ray::Ray(glm::vec3 from, glm::vec3 to) {
  GenArrayIDs();

  From = from;
  To = to;
  Color = glm::vec4(1, 1, 1, 1);

  LoadDataToGraphicsCard();
}

/**
\brief Constructor

Generates IDs, sets ray positions and color, finally loads data to the graphics
card.

\param fx --- From x coordinate.
\param fy --- From y coordinate.
\param fz --- From z coordinate.

\param tx --- To x coordinate.
\param ty --- To y coordinate.
\param tz --- To z coordinate.

\param r --- Red channel for color.
\param g --- Green channel for color.
\param b --- Blue channel for color.
\param a --- Alpha channel for color.

*/

Ray::Ray(GLfloat fx, GLfloat fy, GLfloat fz, GLfloat tx, GLfloat ty, GLfloat tz,
         GLfloat r, GLfloat g, GLfloat b, GLfloat a) {
  GenArrayIDs();

  From = glm::vec3(fx, fy, fz);
  To = glm::vec3(tx, ty, tz);
  Color = glm::vec4(r, g, b, a);

  LoadDataToGraphicsCard();
}

/**
\brief Constructor

Generates IDs, sets ray positions and color, finally loads data to the graphics
card.

\param from --- From vector, position.
\param to --- To vector, position.
\param col --- Color vector.

*/

Ray::Ray(glm::vec3 from, glm::vec3 to, glm::vec4 col) {
  GenArrayIDs();

  From = from;
  To = to;
  Color = col;

  LoadDataToGraphicsCard();
}

/**
\brief Sets the From vector (position) and loads data to the graphics card.

\param x --- From x coordinate.
\param y --- From y coordinate.
\param z --- From z coordinate.

*/

void Ray::setFrom(GLfloat x, GLfloat y, GLfloat z) {
  From = glm::vec3(x, y, z);
  LoadDataToGraphicsCard();
}

/**
\brief Sets the To vector (position) and loads data to the graphics card.

\param x --- To x coordinate.
\param y --- To y coordinate.
\param z --- To z coordinate.

*/

void Ray::setTo(GLfloat x, GLfloat y, GLfloat z) {
  To = glm::vec3(x, y, z);
  LoadDataToGraphicsCard();
}

/**
\brief Sets the From vector (position) and loads data to the graphics card.

\param from --- From vector.

*/

void Ray::setFrom(glm::vec3 from) {
  From = from;
  LoadDataToGraphicsCard();
}

/**
\brief Sets the To vector (position) and loads data to the graphics card.

\param from --- To vector.

*/

void Ray::setTo(glm::vec3 to) {
  To = to;
  LoadDataToGraphicsCard();
}

/**
\brief Generates the buffer IDs

*/

void Ray::GenArrayIDs() {
  glGenVertexArrays(1, &vboptr);
  glGenBuffers(1, &eboptr);
  glGenBuffers(1, &bufptr);
}

/**
\brief Destructor

Removes allocated data from the graphics card.

*/

Ray::~Ray() {
  glBindVertexArray(vboptr);
  glDeleteBuffers(1, &bufptr);
  glDeleteBuffers(1, &eboptr);
}

/**
\brief Sets the solid color.

\param r --- Red channel for the box color.
\param g --- Green channel for the box color.
\param b --- Blue channel for the box color.
\param a --- Alpha channel for the box color.

*/

void Ray::setColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a) {
  Color = glm::vec4(r, g, b, a);
  LoadDataToGraphicsCard();
}

/**
\brief Sets the solid color.

\param col --- Color vector.

*/

void Ray::setColor(glm::vec4 col) {
  Color = col;
  LoadDataToGraphicsCard();
}

/**
\brief Loads the vertex and color data to the graphics card.

*/

void Ray::LoadDataToGraphicsCard() {
  GLuint vPosition = 0;
  GLuint vColor = 1;
  GLuint vNormal = 2;
  GLuint vTex = 3;

  GLushort indices[2];
  indices[0] = 0;
  indices[1] = 1;

  GLfloat points[8];
  points[0] = From.x;
  points[1] = From.y;
  points[2] = From.z;
  points[3] = 1;
  points[4] = To.x;
  points[5] = To.y;
  points[6] = To.z;
  points[7] = 1;

  GLfloat normals[6];
  normals[0] = 0;
  normals[1] = 1;
  normals[2] = 0;
  normals[3] = 0;
  normals[4] = 1;
  normals[5] = 0;

  GLfloat tex[4];
  tex[0] = 0;
  tex[1] = 0;
  tex[2] = 1;
  tex[3] = 1;

  GLfloat colors[8];
  colors[0] = Color.r;
  colors[1] = Color.g;
  colors[2] = Color.b;
  colors[3] = Color.a;
  colors[4] = Color.r;
  colors[5] = Color.g;
  colors[6] = Color.b;
  colors[7] = Color.a;

  glBindVertexArray(vboptr);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboptr);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
               GL_DYNAMIC_DRAW);

  glBindBuffer(GL_ARRAY_BUFFER, bufptr);
  glBufferData(GL_ARRAY_BUFFER,
               sizeof(points) + sizeof(colors) + sizeof(normals) + sizeof(tex),
               NULL, GL_DYNAMIC_DRAW);

  glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(points), points);
  glBufferSubData(GL_ARRAY_BUFFER, sizeof(points), sizeof(colors), colors);
  glBufferSubData(GL_ARRAY_BUFFER, sizeof(points) + sizeof(colors),
                  sizeof(normals), normals);
  glBufferSubData(GL_ARRAY_BUFFER,
                  sizeof(points) + sizeof(colors) + sizeof(normals),
                  sizeof(tex), tex);

  glVertexAttribPointer(vPosition, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));
  glVertexAttribPointer(vColor, 4, GL_FLOAT, GL_FALSE, 0,
                        BUFFER_OFFSET(sizeof(points)));
  glVertexAttribPointer(vNormal, 3, GL_FLOAT, GL_FALSE, 0,
                        BUFFER_OFFSET(sizeof(points) + sizeof(colors)));
  glVertexAttribPointer(
      vTex, 2, GL_FLOAT, GL_FALSE, 0,
      BUFFER_OFFSET(sizeof(points) + sizeof(colors) + sizeof(normals)));

  glEnableVertexAttribArray(vPosition);
  glEnableVertexAttribArray(vColor);
  glEnableVertexAttribArray(vNormal);
  glEnableVertexAttribArray(vTex);
}

/**
\brief Draws the box to the screen.

*/

void Ray::draw() {
  glBindVertexArray(vboptr);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboptr);
  glDrawElements(GL_LINES, 2, GL_UNSIGNED_SHORT, NULL);
}
