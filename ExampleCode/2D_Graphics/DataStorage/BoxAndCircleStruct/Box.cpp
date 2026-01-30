#include "Box.h"

/**
\file Box.cpp
\brief Simple rectangle object for drawing

Simple rectangle object with OpenGL data loading and drawing interfaces.  The
data that is being stored is a single array of 30 floats that represent two
triangles.  The lower left triangle of the rectangle and the upper right
triangle.  For each of these 6 vertices the array holds 5 floating point values
of the form [r, g, b, x, y] where the (r, g, b) is the color of the vertex and
the (x, y) is the vertex position.

\author    Don Spickler
\version   1.2
\date      1/4/2018

*/

/**
\brief Constructor

\param cx --- X position of the center.
\param cx --- Y position of the center.
\param w --- The width of the box.
\param h --- The height of the box.

Creates a box object, loads the attributes, generates the needed buffers
and IDs, and finally loads the object data up to the graphics card.

*/

Box::Box(GLfloat cx, GLfloat cy, GLfloat w, GLfloat h) {
  width = w;
  height = h;
  centerX = cx;
  centerY = cy;
  colors[0] = 1;
  colors[1] = 0;
  colors[2] = 0;
  colors[3] = 0;
  colors[4] = 1;
  colors[5] = 0;
  colors[6] = 0;
  colors[7] = 0;
  colors[8] = 1;
  colors[9] = 1;
  colors[10] = 1;
  colors[11] = 1;

  glGenVertexArrays(1, &BoxVAO);
  glGenBuffers(1, &ArrayBuffer);

  LoadDataToGraphicsCard();
}

/**
\brief Destructor

Clears the graphics memory used for the rectangle.

*/

Box::~Box() {
  glBindVertexArray(BoxVAO);
  glBindBuffer(GL_ARRAY_BUFFER, ArrayBuffer);
  glBufferData(GL_ARRAY_BUFFER, 0, NULL, GL_STATIC_DRAW);
}

/**
\brief Loads the box data to the graphics card.

Creates an array of vertex positions and colors from the data stored in the
object, allocates graphics memory for the array and loads the array into
graphics memory. Finally, it sets up pointers to the vertex and color data
positions in the array.

*/

void Box::LoadDataToGraphicsCard() {
  GLint vPosition = 0;
  GLint vColor = 1;

  // Vertex and Color data for the box, using two triangles.
  VertexInfo vertices[6];

  for (int i = 0; i < 3; i++)
    vertices[0].color[i] = colors[i];
  vertices[0].color[3] = 1;
  vertices[0].vertex[0] = centerX - width / 2;
  vertices[0].vertex[1] = centerY + height / 2;
  vertices[0].vertex[2] = 0;
  vertices[0].vertex[3] = 1;

  for (int i = 0; i < 3; i++)
    vertices[1].color[i] = colors[9 + i];
  vertices[1].color[3] = 1;
  vertices[1].vertex[0] = centerX - width / 2;
  vertices[1].vertex[1] = centerY - height / 2;
  vertices[1].vertex[2] = 0;
  vertices[1].vertex[3] = 1;

  for (int i = 0; i < 3; i++)
    vertices[2].color[i] = colors[6 + i];
  vertices[2].color[3] = 1;
  vertices[2].vertex[0] = centerX + width / 2;
  vertices[2].vertex[1] = centerY - height / 2;
  vertices[2].vertex[2] = 0;
  vertices[2].vertex[3] = 1;

  for (int i = 0; i < 3; i++)
    vertices[3].color[i] = colors[i];
  vertices[3].color[3] = 1;
  vertices[3].vertex[0] = centerX - width / 2;
  vertices[3].vertex[1] = centerY + height / 2;
  vertices[3].vertex[2] = 0;
  vertices[3].vertex[3] = 1;

  for (int i = 0; i < 3; i++)
    vertices[4].color[i] = colors[6 + i];
  vertices[4].color[3] = 1;
  vertices[4].vertex[0] = centerX + width / 2;
  vertices[4].vertex[1] = centerY - height / 2;
  vertices[4].vertex[2] = 0;
  vertices[4].vertex[3] = 1;

  for (int i = 0; i < 3; i++)
    vertices[5].color[i] = colors[3 + i];
  vertices[5].color[3] = 1;
  vertices[5].vertex[0] = centerX + width / 2;
  vertices[5].vertex[1] = centerY + height / 2;
  vertices[5].vertex[2] = 0;
  vertices[5].vertex[3] = 1;

  // Bind (turn on) a vertex array.
  glBindVertexArray(BoxVAO);

  // Bind (turn on) a buffer (storage location).
  glBindBuffer(GL_ARRAY_BUFFER, ArrayBuffer);

  // Transfer the vertex information to the buffer.
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);

  // Setup color data position information.
  glVertexAttribPointer(vColor, 3, GL_FLOAT, GL_TRUE, sizeof(vertices[0]),
                        BUFFER_OFFSET(0));

  // Setup vertex data position information.
  glVertexAttribPointer(vPosition, 2, GL_FLOAT, GL_FALSE, sizeof(vertices[0]),
                        BUFFER_OFFSET(4 * sizeof(GLfloat)));

  // Set position indexes for shader streams.
  glEnableVertexAttribArray(vPosition);
  glEnableVertexAttribArray(vColor);
}

/**
\brief Resets the width of the box.

\param w --- The width of the box.

Resets the width of the box and then calls the data loading method.

*/

void Box::setWidth(GLfloat w) {
  width = w;
  LoadDataToGraphicsCard();
}

/**
\brief Resets the height of the box.

\param h --- The height of the box.

Resets the height of the box and then calls the data loading method.

*/

void Box::setHeight(GLfloat h) {
  height = h;
  LoadDataToGraphicsCard();
}

/**
\brief Resets the center of the box.

\param cx --- X position of the center.

\param cx --- Y position of the center.

Resets the center of the box and then calls the data loading method.

*/

void Box::setCenter(GLfloat cx, GLfloat cy) {
  centerX = cx;
  centerY = cy;
  LoadDataToGraphicsCard();
}

/**
\brief Changes the color of the selected vertex.

\param v --- Number of the vertex to alter. Valid numbers are 0, 1, 2, 3, with 0
representing the upper left vertex and then moving clockwise for the other three
vertices.

\param r --- Red intensity for the vertex.

\param g --- Green intensity for the vertex.

\param b --- Blue intensity for the vertex.

Resets the color of vertex v to the new (r, g, b) value and calls the data
loading method.

*/

void Box::setVertexColor(GLint v, GLfloat r, GLfloat g, GLfloat b) {
  colors[3 * v] = r;
  colors[3 * v + 1] = g;
  colors[3 * v + 2] = b;
  LoadDataToGraphicsCard();
}

/**
\brief Returns the width of the rectangle.

*/

GLfloat Box::getWidth() { return width; }

/**
\brief Returns the height of the rectangle.

*/

GLfloat Box::getHeight() { return height; }

/**
\brief Populates the array c with the (x, y) coordinates of the center.

The array c must have length at least two.

*/

void Box::getCenter(GLfloat *c) {
  c[0] = centerX;
  c[1] = centerY;
}

/**
\brief Draws the rectangle to the OpenGL window.

*/

void Box::draw() {
  glBindVertexArray(BoxVAO);
  glDrawArrays(GL_TRIANGLES, 0, 6);
}
