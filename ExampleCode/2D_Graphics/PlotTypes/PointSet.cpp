#include "PointSet.h"

/**
\file PointSet.cpp
\brief Implementation of the PointSet functions.

\author    Don Spickler
\version   1.4
\date      1/5/2018

*/

/**
\brief Constructor

\param sz --- Number of points in the point set.

Creates vertex and color arrays, both of size 4*sz to hold packed data of the
form [x1, y1, z1, w1, x2, y2, z2, w2, ...] for the vertices and
[r1, g1, b1, a1, r2, g2, b2, a2, ...] for the colors.  Generates the needed
buffers and call the function to load the data to the graphics card.

*/

PointSet::PointSet(GLint sz) {
  if (sz <= 0)
    size = 0;
  else
    size = sz;

  vertexData = NULL;
  colorData = NULL;

  glGenVertexArrays(1, &PointsVAO);
  glGenBuffers(1, &ArrayBuffer);
  glGenBuffers(1, &PointsEBO);

  if (size > 0) {
    vertexData = new GLfloat[size * 4];
    colorData = new GLfloat[size * 4];

    for (int i = 0; i < size; i++) {
      for (int j = 0; j < 3; j++)
        vertexData[4 * i + j] = 0;

      vertexData[4 * i + 3] = 1;

      for (int j = 0; j < 4; j++)
        colorData[4 * i + j] = 1;
    }
    LoadDataToGraphicsCard();
  }
}

/**
\brief Destructor

Deletes the vertex and color arrays.

*/

PointSet::~PointSet() {
  if (vertexData)
    delete vertexData;

  if (colorData)
    delete colorData;
}

/**
\brief Loads the point set data to the graphics card.

Creates an indices array to process the points in order.  Allocates graphics
memory for the data arrays, indexing array and loads the arrays into graphics
memory. Finally, it sets up pointers to the vertex and color data positions in
the array.

*/

void PointSet::LoadDataToGraphicsCard() {
  vPosition = 0;
  vColor = 1;

  // Vertex and Color data for the box, using two triangles.

  GLuint *indices = new GLuint[size];

  for (int i = 0; i < size; i++)
    indices[i] = i;

  // Bind (turn on) a vertex array.
  glBindVertexArray(PointsVAO);

  // Load the indexing array on the graphics card.
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, PointsEBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, size * sizeof(GLuint), indices,
               GL_STATIC_DRAW);

  // Bind (turn on) the vertex buffer (storage location).
  glBindBuffer(GL_ARRAY_BUFFER, ArrayBuffer);

  // Allocate space for the vertex and color data. Do not load data at this
  // point.
  glBufferData(GL_ARRAY_BUFFER, 8 * size * sizeof(GLfloat), NULL,
               GL_DYNAMIC_DRAW);

  // Load the vertex data.
  glBufferSubData(GL_ARRAY_BUFFER, 0, 4 * size * sizeof(GLfloat), vertexData);

  // Load the color data.
  glBufferSubData(GL_ARRAY_BUFFER, 4 * size * sizeof(GLfloat),
                  4 * size * sizeof(GLfloat), colorData);

  // Setup vertex data position information. Note that the 5th parameter is 0,
  // indicating tightly packed.
  glVertexAttribPointer(vPosition, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

  // Setup color data position information. Note that the 5th parameter is 0,
  // indicating tightly packed.
  glVertexAttribPointer(vColor, 4, GL_FLOAT, GL_FALSE, 0,
                        BUFFER_OFFSET(4 * size * sizeof(GLfloat)));

  // Set position indexes for shader streams.
  glEnableVertexAttribArray(vPosition);
  glEnableVertexAttribArray(vColor);

  delete[] indices;
}

/**
\brief Resets the size of the dataset and loads the old data into the new set.

\param sz --- Number of points in the point set.

*/

void PointSet::setSize(GLint sz) {
  GLint oldsize = size;

  if (sz <= 0)
    size = 0;
  else
    size = sz;

  GLint minsize = size;
  if (minsize > oldsize)
    minsize = oldsize;

  GLfloat *vertexDataNew;
  GLfloat *colorDataNew;

  if (size > 0) {
    vertexDataNew = new GLfloat[size * 4];
    colorDataNew = new GLfloat[size * 4];

    for (int i = 0; i < size; i++) {
      for (int j = 0; j < 3; j++)
        vertexDataNew[4 * i + j] = 0;

      vertexDataNew[4 * i + 3] = 1;

      for (int j = 0; j < 4; j++)
        colorDataNew[4 * i + j] = 1;
    }
  }

  if (vertexData) {
    for (int i = 0; i < minsize; i++)
      for (int j = 0; j < 3; j++)
        vertexDataNew[4 * i + j] = vertexData[4 * i + j];

    delete vertexData;
  }
  vertexData = vertexDataNew;

  if (colorData) {
    for (int i = 0; i < minsize; i++)
      for (int j = 0; j < 3; j++)
        colorDataNew[4 * i + j] = colorData[4 * i + j];

    delete colorData;
  }
  colorData = colorDataNew;

  if (size == 0) {
    vertexData = NULL;
    colorData = NULL;
  }

  LoadDataToGraphicsCard();
}

/**
\brief Returns the current number of points in the point set.

*/

GLint PointSet::getSize() { return size; }

/**
\brief Sets vertex pt, to (x, y, z, w).

\param pt --- Number of the point to alter.
\param x --- X coordinate.
\param y --- Y coordinate.
\param z --- Z coordinate, defaulted to 0.
\param w --- W coordinate, defaulted to 1.

*/

void PointSet::setVertex(GLint pt, GLfloat x, GLfloat y, GLfloat z, GLfloat w) {
  if (pt >= size || pt < 0)
    return;

  vertexData[4 * pt] = x;
  vertexData[4 * pt + 1] = y;
  vertexData[4 * pt + 2] = z;
  vertexData[4 * pt + 3] = w;

  LoadDataToGraphicsCard();
}

/**
\brief Sets the color of vertex pt, to (r, g, b, a).

\param pt --- Number of the point to alter.
\param r --- Red channel.
\param g --- Green channel.
\param b --- Blue channel.
\param a --- Alpha channel, defaulted to 1.

*/

void PointSet::setColor(GLint pt, GLfloat r, GLfloat g, GLfloat b, GLfloat a) {
  if (pt >= size || pt < 0)
    return;

  colorData[4 * pt] = r;
  colorData[4 * pt + 1] = g;
  colorData[4 * pt + 2] = b;
  colorData[4 * pt + 3] = a;

  LoadDataToGraphicsCard();
}

/**
\brief Draws the point set to the screen using the specified OpenGL mode.

\param mode --- The OpenGL drawing mode.  Can be any one of the following:
GL_POINTS, GL_LINES, GL_LINE_STRIP, GL_LINE_LOOP, GL_TRIANGLES,
GL_TRIANGLE_STRIP, or GL_TRIANGLE_FAN.

*/

void PointSet::draw(GLenum mode) {
  if (size == 0)
    return;

  // Force an error as a demo.
  // glPointSize(-1);

  glBindVertexArray(PointsVAO);
  glDrawElements(mode, size, GL_UNSIGNED_INT, NULL);
}
