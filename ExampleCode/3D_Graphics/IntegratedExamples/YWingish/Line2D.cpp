#include "Line2D.h"

/**
\file Line2D.cpp
\brief Implementation for graphing a 2D line.

\author    Don Spickler
\version   1.2
\date      11/4/2020

*/

/**
\brief Constructor

Calls the data loading method to load the line to the graphics card.

\param sx: X coordinate of the starting point.
\param sy: Y coordinate of the starting point.
\param ex: X coordinate of the ending point.
\param ey: Y coordinate of the ending point.
\param cr: Red component of the line color.
\param cg: Green component of the line color.
\param cb: Blue component of the line color.

*/

Line2D::Line2D(GLfloat sx, GLfloat sy, GLfloat ex, GLfloat ey, GLfloat cr,
               GLfloat cg, GLfloat cb) {
  startX = sx;
  startY = sy;
  endX = ex;
  endY = ey;

  colorR = cr;
  colorG = cg;
  colorB = cb;

  lineWidth = 1;

  glGenVertexArrays(1, &vboptr);
  glGenBuffers(1, &eboptr);
  glGenBuffers(1, &bufptr);

  LoadDataToGraphicsCard();
}

/**
\brief Updates the line attribute and loads the line to the graphics card.

\param sx: X coordinate of the starting point.
\param sy: Y coordinate of the starting point.
\param ex: X coordinate of the ending point.
\param ey: Y coordinate of the ending point.
\param cr: Red component of the line color.
\param cg: Green component of the line color.
\param cb: Blue component of the line color.

*/

void Line2D::setLine(GLfloat sx, GLfloat sy, GLfloat ex, GLfloat ey, GLfloat cr,
                     GLfloat cg, GLfloat cb) {
  startX = sx;
  startY = sy;
  endX = ex;
  endY = ey;

  colorR = cr;
  colorG = cg;
  colorB = cb;

  LoadDataToGraphicsCard();
}

/**
\brief Destructor

Removes allocated data from the graphics card.

*/

Line2D::~Line2D() {
  glBindVertexArray(vboptr);
  glDeleteBuffers(1, &bufptr);
  glDeleteBuffers(1, &eboptr);
}

/**
\brief Loads the vertex and color data to the graphics card.

*/

void Line2D::LoadDataToGraphicsCard() {
  GLint vPosition = 0;
  GLint vColor = 1;

  GLushort indices[] = {0, 1};

  GLfloat points[] = {startX, startY, endX, endY};

  GLfloat colors[6];
  colors[0] = colors[3] = colorR;
  colors[1] = colors[4] = colorG;
  colors[2] = colors[5] = colorB;

  glBindVertexArray(vboptr);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboptr);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
               GL_DYNAMIC_DRAW);

  glBindBuffer(GL_ARRAY_BUFFER, bufptr);
  glBufferData(GL_ARRAY_BUFFER, sizeof(points) + sizeof(colors), NULL,
               GL_DYNAMIC_DRAW);

  glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(points), points);
  glBufferSubData(GL_ARRAY_BUFFER, sizeof(points), sizeof(colors), colors);
  glVertexAttribPointer(vColor, 3, GL_FLOAT, GL_TRUE, 0,
                        BUFFER_OFFSET(sizeof(points)));
  glVertexAttribPointer(vPosition, 2, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

  glEnableVertexAttribArray(vPosition);
  glEnableVertexAttribArray(vColor);
}

/**
\brief Sets the line width.

\param w --- Line width.

*/
void Line2D::setLineWidth(GLint w) { lineWidth = w; }

/**
\brief Draws the axes to the screen.

*/
void Line2D::draw() {
  glLineWidth(lineWidth);
  glBindVertexArray(vboptr);
  glDrawElements(GL_LINES, 2, GL_UNSIGNED_SHORT, NULL);
  glLineWidth(1);
}
