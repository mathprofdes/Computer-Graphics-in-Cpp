#include "LineSegment2D.h"

/**
\file LineSegment2D.cpp
\brief Simple 2-D line segment for drawing.

\author    Don Spickler
\date      4/9/2023

*/

/**
\brief Constructor

\param len --- Line segment length.
\param r --- Red component for the color.
\param g --- Green component for the color.
\param b --- Blue component for the color.

Creates the object, loads the attributes, generates the needed buffers and IDs,
and finally loads the object data up to the graphics card.

*/

LineSegment2D::LineSegment2D(GLfloat len, GLfloat r, GLfloat g, GLfloat b) {
  length = len;
  Color[0] = r;
  Color[1] = g;
  Color[2] = b;

  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &ArrayBuffer);
  LoadDataToGraphicsCard();
}

/**
\brief Destructor

Clears the graphics memory used for the rectangle.

*/

LineSegment2D::~LineSegment2D() {
  glBindVertexArray(VAO);
  glDeleteBuffers(1, &ArrayBuffer);
}

/**
\brief Loads the axes data to the graphics card.

Creates an array of vertex positions and colors from the data stored in the
object, allocates graphics memory for the arrays and loads the arrays into
graphics memory. Finally, it sets up pointers to the vertex and color data in
the two arrays.

*/

void LineSegment2D::LoadDataToGraphicsCard() {
  vPosition = 0;
  vColor = 1;

  GLfloat vertices[4];

  vertices[0] = 0;
  vertices[1] = 0;
  vertices[2] = length;
  vertices[3] = 0;

  GLfloat colors[6];

  colors[3] = colors[0] = Color[0];
  colors[4] = colors[1] = Color[1];
  colors[5] = colors[2] = Color[2];

  // Bind (turn on) a vertex array.
  glBindVertexArray(VAO);

  // Bind (turn on) the vertex buffer (storage location).
  glBindBuffer(GL_ARRAY_BUFFER, ArrayBuffer);

  // Allocate space for the vertex and color data. Do not load data at this
  // point.
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices) + sizeof(colors), NULL,
               GL_DYNAMIC_DRAW);

  // Load the vertex data.
  glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);

  // Load the color data.
  glBufferSubData(GL_ARRAY_BUFFER, sizeof(vertices), sizeof(colors), colors);

  // Setup vertex data position information. Note that the 5th parameter is 0,
  // indicating tightly packed.
  glVertexAttribPointer(vPosition, 2, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

  // Setup color data position information. Note that the 5th parameter is 0,
  // indicating tightly packed.
  glVertexAttribPointer(vColor, 3, GL_FLOAT, GL_FALSE, 0,
                        BUFFER_OFFSET(sizeof(vertices)));

  // Set position indexes for shader streams.
  glEnableVertexAttribArray(vPosition);
  glEnableVertexAttribArray(vColor);
}

/**
\brief Sets the length of the segment and reloads the data.

\param len --- Line segment length.

*/

void LineSegment2D::setLength(GLfloat len) {
  length = len;
  LoadDataToGraphicsCard();
}

/**
\brief Returns the length of the segment.

*/

GLfloat LineSegment2D::getLength() { return length; }

/**
\brief Sets the color of the segment and reloads the data.

\param r --- Red component for the color.
\param g --- Green component for the color.
\param b --- Blue component for the color.

*/

void LineSegment2D::setColor(GLfloat r, GLfloat g, GLfloat b) {
  Color[0] = r;
  Color[1] = g;
  Color[2] = b;

  LoadDataToGraphicsCard();
}

/**
\brief Returns a pointer to the color array.

*/

GLfloat *LineSegment2D::getColor() { return Color; }

/**
\brief Draws the segment to the OpenGL window.

*/

void LineSegment2D::draw() {
  glBindVertexArray(VAO);
  glDrawArrays(GL_LINES, 0, 2);
}
