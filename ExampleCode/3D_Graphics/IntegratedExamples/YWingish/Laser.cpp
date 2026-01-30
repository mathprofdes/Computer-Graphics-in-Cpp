#include "Laser.h"

/**
\file Laser.cpp
\brief Implementation for graphing the xyz Laser.

\author    Don Spickler
\version   1.1
\date      6/10/2018

*/

/**
\brief Constructor

Calls the data loading method to load the default Laser data to the graphics
card.

*/

Laser::Laser() {
  start = glm::vec3(0, 0, 0);
  direction = glm::vec3(0, 0, -1);
  length = 1;
  color = glm::vec4(1, 0, 0, 1);

  glGenVertexArrays(1, &vboptr);
  glGenBuffers(1, &eboptr);
  glGenBuffers(1, &bufptr);

  LoadDataToGraphicsCard();
}

/**
\brief Constructor

Calls the data loading method to load the given Laser data to the graphics card.

\param s --- Starting position (x, y, z).
\param d --- Direction vector <x, y, z>.
\param l --- Length.

*/

Laser::Laser(glm::vec3 s, glm::vec3 d, float l) {
  start = s;
  direction = d;
  length = l;
  color = glm::vec4(1, 0, 0, 1);

  glGenVertexArrays(1, &vboptr);
  glGenBuffers(1, &eboptr);
  glGenBuffers(1, &bufptr);

  LoadDataToGraphicsCard();
}

/**
\brief Destructor

Removes allocated data from the graphics card.

*/

Laser::~Laser() {
  glBindVertexArray(vboptr);
  glDeleteBuffers(1, &bufptr);
  glDeleteBuffers(1, &eboptr);
}

/**
\brief Sets the laser color.

\param c --- Color (r, g, b, a).

*/
void Laser::setColor(glm::vec4 c) { color = c; }

/**
\brief Returns the current laser color.

*/
glm::vec4 Laser::getColor() { return color; }

/**
\brief Sets all of the attributes of the laser blast and loads this information
to the graphics card.

\param s --- Starting position (x, y, z).
\param d --- Direction vector <x, y, z>.
\param l --- Length.
\param c --- Color (r, g, b, a).

*/

void Laser::setup(glm::vec3 s, glm::vec3 d, float l, glm::vec4 c) {
  start = s;
  direction = d;
  length = l;
  color = c;

  LoadDataToGraphicsCard();
}

/**
\brief Returns the starting point of the laser.

*/
glm::vec3 Laser::getStart() { return start; }

/**
\brief Returns the direction of the laser.

*/
glm::vec3 Laser::getDirection() { return direction; }

/**
\brief Returns the length of the laser.

*/
float Laser::getLength() { return length; }

/**
\brief Loads the vertex and color data to the graphics card.

Only vertex data is loaded ot the graphics card, so this needs to used in
conjunction with a shader that supports a uniform constant color for rendering.

*/

void Laser::LoadDataToGraphicsCard() {
  GLint vPosition = 0;
  GLushort indices[] = {0, 1};
  GLfloat points[8];

  points[0] = start.x;
  points[1] = start.y;
  points[2] = start.z;
  points[3] = 1;

  points[4] = start.x + direction.x * length;
  points[5] = start.y + direction.y * length;
  points[6] = start.z + direction.z * length;
  points[7] = 1;

  glBindVertexArray(vboptr);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboptr);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
               GL_DYNAMIC_DRAW);

  glBindBuffer(GL_ARRAY_BUFFER, bufptr);
  glBufferData(GL_ARRAY_BUFFER, sizeof(points), NULL, GL_DYNAMIC_DRAW);

  glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(points), points);
  glVertexAttribPointer(vPosition, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));
  glEnableVertexAttribArray(vPosition);
}

/**
\brief Draws the Laser to the screen.

*/

void Laser::draw() {
  glLineWidth(3);
  glBindVertexArray(vboptr);
  glDrawElements(GL_LINES, 2, GL_UNSIGNED_SHORT, NULL);
  glLineWidth(1);
}
