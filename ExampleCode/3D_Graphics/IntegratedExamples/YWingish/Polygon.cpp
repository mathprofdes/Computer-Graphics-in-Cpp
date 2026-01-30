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
\version   1.3
\date      1/10/2018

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
  color[0] = 0;
  color[1] = 0;
  color[2] = 1;
  color[3] = 1;

  glGenVertexArrays(1, &PolygonVAO);
  glGenBuffers(1, &ArrayBuffer);
  glGenBuffers(1, &PolygonEBO);
  glGenBuffers(1, &PolygonBorderEBO);

  LoadDataToGraphicsCard();
}

/**
\brief Destructor

Clears the graphics memory.

*/

Polygon::~Polygon() {
  glBindVertexArray(PolygonVAO);
  glDeleteBuffers(1, &ArrayBuffer);
  glDeleteBuffers(1, &PolygonEBO);
  glDeleteBuffers(1, &PolygonBorderEBO);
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

  GLfloat vertices[2 * (sides + 2)];
  vertices[0] = centerX;
  vertices[1] = centerY;

  for (int s = 1; s <= sides + 1; s++) {
    vertices[2 * s] =
        centerX + radius * cos((GLfloat)(s - 1) / sides * (2 * PI));
    vertices[2 * s + 1] =
        centerY + radius * sin((GLfloat)(s - 1) / sides * (2 * PI));
  }

  GLfloat vertexColors[3 * (sides + 2)];
  for (int s = 0; s <= sides + 1; s++)
    for (int i = 0; i < 3; i++)
      vertexColors[3 * s + i] = color[i];

  GLuint indices[sides + 2];
  for (int i = 0; i < sides + 2; i++)
    indices[i] = i;

  GLfloat bordervertices[2 * sides];

  for (int s = 0; s < sides; s++) {
    bordervertices[2 * s] =
        centerX + radius * cos((GLfloat)(s) / sides * (2 * PI));
    bordervertices[2 * s + 1] =
        centerY + radius * sin((GLfloat)(s) / sides * (2 * PI));
  }

  GLfloat borderVertexColors[3 * sides];
  for (int s = 0; s < sides; s++)
    for (int i = 0; i < 3; i++)
      borderVertexColors[3 * s + i] = color[i];

  GLuint borderindices[sides];
  for (int i = 0; i < sides; i++)
    borderindices[i] = i;

  // Bind (turn on) a vertex array.
  glBindVertexArray(PolygonVAO);

  if (drawBorder) {
    // Load the indexing array on the graphics card.
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, PolygonBorderEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(borderindices), borderindices,
                 GL_STATIC_DRAW);

    // Bind (turn on) the vertex buffer (storage location).
    glBindBuffer(GL_ARRAY_BUFFER, ArrayBuffer);

    // Allocate space for the vertex and color data. Do not load data at this
    // point.
    glBufferData(GL_ARRAY_BUFFER,
                 sizeof(bordervertices) + sizeof(borderVertexColors), NULL,
                 GL_DYNAMIC_DRAW);

    // Load the vertex data.
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(bordervertices), bordervertices);

    // Load the color data.
    glBufferSubData(GL_ARRAY_BUFFER, sizeof(bordervertices),
                    sizeof(borderVertexColors), borderVertexColors);

    // Setup vertex data position information. Note that the 5th parameter is 0,
    // indicating tightly packed.
    glVertexAttribPointer(vPosition, 2, GL_FLOAT, GL_FALSE, 0,
                          BUFFER_OFFSET(0));

    // Setup color data position information. Note that the 5th parameter is 0,
    // indicating tightly packed.
    glVertexAttribPointer(vColor, 3, GL_FLOAT, GL_FALSE, 0,
                          BUFFER_OFFSET(sizeof(bordervertices)));
  } else {
    // Load the indexing array on the graphics card.
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, PolygonEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
                 GL_STATIC_DRAW);

    // Bind (turn on) the vertex buffer (storage location).
    glBindBuffer(GL_ARRAY_BUFFER, ArrayBuffer);

    // Allocate space for the vertex and color data. Do not load data at this
    // point.
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices) + sizeof(vertexColors), NULL,
                 GL_DYNAMIC_DRAW);

    // Load the vertex data.
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);

    // Load the color data.
    glBufferSubData(GL_ARRAY_BUFFER, sizeof(vertices), sizeof(vertexColors),
                    vertexColors);

    // Setup vertex data position information. Note that the 5th parameter is 0,
    // indicating tightly packed.
    glVertexAttribPointer(vPosition, 2, GL_FLOAT, GL_FALSE, 0,
                          BUFFER_OFFSET(0));

    // Setup color data position information. Note that the 5th parameter is 0,
    // indicating tightly packed.
    glVertexAttribPointer(vColor, 3, GL_FLOAT, GL_FALSE, 0,
                          BUFFER_OFFSET(sizeof(vertices)));
  }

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
\brief Returns the color array.

*/
GLfloat *Polygon::getColor() { return color; }

/**
\brief Set the mode to draw just the border.

*/
void Polygon::setDrawLine() {
  drawBorder = true;
  LoadDataToGraphicsCard();
}

/**
\brief Set the mode to draw filled.

*/
void Polygon::setDrawFill() {
  drawBorder = false;
  LoadDataToGraphicsCard();
}

/**
\brief Draws the polygon to the OpenGL window.

*/
void Polygon::draw() {
  glBindVertexArray(PolygonVAO);

  if (drawBorder) {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, PolygonBorderEBO);
    glDrawElements(GL_LINE_LOOP, sides, GL_UNSIGNED_INT, NULL);
  } else {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, PolygonEBO);
    glDrawElements(GL_TRIANGLE_FAN, sides + 2, GL_UNSIGNED_INT, NULL);
  }
}
