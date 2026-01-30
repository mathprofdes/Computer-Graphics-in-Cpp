#include "Explosion.h"

/**
\file Explosion.cpp
\brief Implementation of the Explosion class.

\author    Don Spickler
\version   1.1
\date      6/12/2018

*/

/**
\brief Constructor

Sets the position and texture coordinate addresses and calls the data loader.

*/

Explosion::Explosion() {
  vPosition = 0;
  vTex = 3;
  LoadDataToGraphicsCard();
}

/**
\brief Destructor

Clears the buffer data on the graphics card.

*/

Explosion::~Explosion() {
  glBindVertexArray(vboptr);
  glDeleteBuffers(1, &bufptr);
  glDeleteBuffers(1, &eboptr);
}

/**
\brief Creates the data needed for the explosion and loads it to the graphics
card.

*/

void Explosion::LoadDataToGraphicsCard() {
  GLuint indices[18];
  GLfloat points[48];
  GLfloat tex[24];

  //  Index array data.
  indices[0] = 0;
  indices[1] = 1;
  indices[2] = 3;
  indices[3] = 3;
  indices[4] = 1;
  indices[5] = 2;

  indices[6] = 4;
  indices[7] = 5;
  indices[8] = 7;
  indices[9] = 7;
  indices[10] = 5;
  indices[11] = 6;

  indices[12] = 8;
  indices[13] = 9;
  indices[14] = 11;
  indices[15] = 11;
  indices[16] = 9;
  indices[17] = 10;

  //  Vertex data
  points[0] = -1;
  points[1] = -1;
  points[2] = 0;
  points[3] = 1;
  points[4] = 1;
  points[5] = -1;
  points[6] = 0;
  points[7] = 1;
  points[8] = 1;
  points[9] = 1;
  points[10] = 0;
  points[11] = 1;
  points[12] = -1;
  points[13] = 1;
  points[14] = 0;
  points[15] = 1;

  points[16] = -1;
  points[17] = 0;
  points[18] = -1;
  points[19] = 1;
  points[20] = 1;
  points[21] = 0;
  points[22] = -1;
  points[23] = 1;
  points[24] = 1;
  points[25] = 0;
  points[26] = 1;
  points[27] = 1;
  points[28] = -1;
  points[29] = 0;
  points[30] = 1;
  points[31] = 1;

  points[32] = 0;
  points[33] = -1;
  points[34] = -1;
  points[35] = 1;
  points[36] = 0;
  points[37] = 1;
  points[38] = -1;
  points[39] = 1;
  points[40] = 0;
  points[41] = 1;
  points[42] = 1;
  points[43] = 1;
  points[44] = 0;
  points[45] = -1;
  points[46] = 1;
  points[47] = 1;

  //  Texture coordinate data.
  tex[0] = 0;
  tex[1] = 1;
  tex[2] = 1;
  tex[3] = 1;
  tex[4] = 1;
  tex[5] = 0;
  tex[6] = 0;
  tex[7] = 0;

  tex[8] = 0;
  tex[9] = 1;
  tex[10] = 1;
  tex[11] = 1;
  tex[12] = 1;
  tex[13] = 0;
  tex[14] = 0;
  tex[15] = 0;

  tex[16] = 0;
  tex[17] = 1;
  tex[18] = 1;
  tex[19] = 1;
  tex[20] = 1;
  tex[21] = 0;
  tex[22] = 0;
  tex[23] = 0;

  //  Load data to graphics card.
  glGenVertexArrays(1, &vboptr);
  glBindVertexArray(vboptr);

  glGenBuffers(1, &eboptr);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboptr);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
               GL_DYNAMIC_DRAW);

  glGenBuffers(1, &bufptr);
  glBindBuffer(GL_ARRAY_BUFFER, bufptr);
  glBufferData(GL_ARRAY_BUFFER, sizeof(points) + sizeof(tex), NULL,
               GL_DYNAMIC_DRAW);

  glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(points), points);
  glBufferSubData(GL_ARRAY_BUFFER, sizeof(points), sizeof(tex), tex);

  glVertexAttribPointer(vTex, 2, GL_FLOAT, GL_FALSE, 0,
                        BUFFER_OFFSET(sizeof(points)));
  glVertexAttribPointer(vPosition, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

  glEnableVertexAttribArray(vPosition);
  glEnableVertexAttribArray(vTex);
}

/**
\brief Sets the location values and calls the load method.

\param v --- Location of the vertex data.
\param t --- Location of the texture data.

*/

void Explosion::LoadDataToGraphicsCard(GLint v, GLint t) {
  vPosition = v;
  vTex = t;
  LoadDataToGraphicsCard();
}

/**
\brief Draws the explosion planes.

*/

void Explosion::draw() {
  glBindVertexArray(vboptr);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboptr);
  glDrawElements(GL_TRIANGLES, 18, GL_UNSIGNED_INT, NULL);
}
