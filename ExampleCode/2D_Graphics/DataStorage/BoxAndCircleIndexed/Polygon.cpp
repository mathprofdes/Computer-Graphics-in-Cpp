#include "Polygon.h"

/**
\file Polygon.cpp
\brief Simple polygon object for drawing

Simple polygon object with OpenGL data loading and drawing interfaces.  The data
that is being stored is a single array of floats that represent the center
vertex and then vertices around the center, one vertex for each side with the
first and last being the same vertex. For each vertex, the array holds 5
floating point values of the form [r, g, b, x, y] where the (r, g, b) is the
color of the vertex and the (x, y) is the vertex position.

\author    Don Spickler
\version   1.2
\date      1/4/2018

*/

/**
\brief Constructor

\param cx --- X position of the center.
\param cx --- Y position of the center.
\param r --- Radius of the polygon.
\param s --- The number of sides of the polygon.

Creates a polygon object, loads the attributes, generates the needed buffers
and IDs, and finally loads the object data up to the graphics card.

*/

Polygon::Polygon(GLfloat cx, GLfloat cy, GLfloat r, GLint s) {
  radius = r;
  sides = s;
  centerX = cx;
  centerY = cy;
  color[0] = 1;
  color[1] = 0;
  color[2] = 0;

  glGenVertexArrays(1, &PolygonVAO);
  glGenBuffers(1, &ArrayBuffer);
  glGenBuffers(1, &PolygonEBO);

  LoadDataToGraphicsCard();
}

/**
\brief Destructor

Clears the graphics memory used for the rectangle.

*/

Polygon::~Polygon() {
  glBindVertexArray(PolygonVAO);
  // glBindBuffer(GL_ARRAY_BUFFER, ArrayBuffer);
  // glBufferData(GL_ARRAY_BUFFER, 0, NULL, GL_STATIC_DRAW);
  // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, PolygonEBO);
  // glBufferData(GL_ELEMENT_ARRAY_BUFFER, 0, NULL, GL_STATIC_DRAW);

  glDeleteBuffers(1, &ArrayBuffer);
  glDeleteBuffers(1, &PolygonEBO);
}
/**
\brief Loads the box data to the graphics card.

Creates an array of vertex positions and colors from the data stored in the
object, creates an index array, allocates graphics memory for the arrays and
loads the arrays into graphics memory.  Finally, it sets up pointers to the
vertex and color data positions in the array.

*/

void Polygon::LoadDataToGraphicsCard() {
  vPosition = 0;
  vColor = 1;

  // Vertex and Color data for the box, using two triangles.

  GLfloat vertices[5 * (sides + 2)];
  GLuint indices[sides + 2];

  for (int i = 0; i < 3; i++)
    vertices[i] = color[i];
  vertices[3] = centerX;
  vertices[4] = centerY;

  for (int s = 1; s <= sides + 1; s++) {
    for (int i = 0; i < 3; i++)
      vertices[5 * s + i] = color[i];
    vertices[5 * s + 3] =
        centerX + radius * cos((GLfloat)(s - 1) / sides * (2 * PI));
    vertices[5 * s + 4] =
        centerY + radius * sin((GLfloat)(s - 1) / sides * (2 * PI));
  }

  for (int i = 0; i < sides + 2; i++)
    indices[i] = i;

  // Bind (turn on) a vertex array.
  glBindVertexArray(PolygonVAO);

  // Load the indexing array on the graphics card.
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, PolygonEBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
               GL_STATIC_DRAW);

  // Bind (turn on) a buffer (storage location).
  glBindBuffer(GL_ARRAY_BUFFER, ArrayBuffer);

  // Transfer the vertex information to the buffer.
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  // Setup color data position information.
  glVertexAttribPointer(vColor, 3, GL_FLOAT, GL_TRUE, 5 * sizeof(GLfloat),
                        BUFFER_OFFSET(0));

  // Setup vertex data position information.
  glVertexAttribPointer(vPosition, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat),
                        BUFFER_OFFSET(3 * sizeof(GLfloat)));

  // Set position indexes for shader streams.
  glEnableVertexAttribArray(vPosition);
  glEnableVertexAttribArray(vColor);
}

/**
\brief Resets the radius of the polygon.

\param r --- The radius of the polygon.

Resets the radius and then calls the data loading method.

*/

void Polygon::setRadius(GLfloat r) {
  radius = r;
  LoadDataToGraphicsCard();
}

/**
\brief Resets the number of sides of the polygon.

\param r --- The number of sides of the polygon.

Resets the number of sides of the polygon and then calls the data loading
method.

*/

void Polygon::setSides(GLint s) {
  sides = s;
  LoadDataToGraphicsCard();
}

/**
\brief Resets the center of the polygon.

\param cx --- X position of the center.
\param cx --- Y position of the center.

Resets the center of the polygon and then calls the data loading method.

*/

void Polygon::setCenter(GLfloat cx, GLfloat cy) {
  centerX = cx;
  centerY = cy;
  LoadDataToGraphicsCard();
}

/**
\brief Changes the color of the polygon.

\param r --- Red intensity for the polygon.

\param g --- Green intensity for the polygon.

\param b --- Blue intensity for the polygon.

Resets the color of the polygon to the new (r, g, b) value and calls the data
loading method.

*/

void Polygon::setColor(GLfloat r, GLfloat g, GLfloat b) {
  color[0] = r;
  color[1] = g;
  color[2] = b;

  LoadDataToGraphicsCard();
}

/**
\brief Returns the radius of the polygon.

*/

GLfloat Polygon::getRadius() { return radius; }

/**
\brief Returns the number of sides of the polygon.

*/

GLint Polygon::getSides() { return sides; }

/**
\brief Populates the array c with the (x, y) coordinates of the center.

The array c must have length at least two.

*/

void Polygon::getCenter(GLfloat *c) {
  c[0] = centerX;
  c[1] = centerY;
}

/**
\brief Draws the polygon to the OpenGL window.

*/

void Polygon::draw() {
  glBindVertexArray(PolygonVAO);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, PolygonEBO);
  glDrawElements(GL_TRIANGLE_FAN, sides + 2, GL_UNSIGNED_INT, NULL);
}
