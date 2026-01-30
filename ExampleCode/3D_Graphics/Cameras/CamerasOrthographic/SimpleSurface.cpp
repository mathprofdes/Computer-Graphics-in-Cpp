#include "SimpleSurface.h"

/**
\file SimpleSurface.cpp

\brief Implementation file for the SimpleSurface class.

\author    Don Spickler
\version   1.2
\date      1/14/2018

*/

/**
\brief Constructor

Simply stores the pointer of the GraphicsEngine.

*/

SimpleSurface::SimpleSurface() {
  Color = glm::vec4(1, 0, 0, 1);
  BoarderColor = glm::vec4(0, 0, 0, 1);

  drawFaces = GL_TRUE;
  drawBorder = GL_TRUE;
  colorByHeight = GL_FALSE;

  glGenVertexArrays(1, &vboptr);
  glGenBuffers(1, &eboptr);
  glGenBuffers(1, &bufptr);
  glGenVertexArrays(1, &vboptrborder);
  glGenBuffers(1, &eboptrborder);
  glGenBuffers(1, &bufptrborder);

  for (int i = 0; i <= 20; i++)
    for (int j = 0; j <= 20; j++) {
      GLfloat x = i - 10;
      GLfloat y = j - 10;
      data[i][j][0] = x;
      data[i][j][1] = (x * x - y * y) / 20.0;
      data[i][j][2] = y;
    }

  LoadDataToGraphicsCard();
}

/**
\brief Destructor

Removes allocated data from the graphics card.

*/

SimpleSurface::~SimpleSurface() {
  glBindVertexArray(vboptr);
  glDeleteBuffers(1, &bufptr);
  glDeleteBuffers(1, &eboptr);
  glBindVertexArray(vboptrborder);
  glDeleteBuffers(1, &eboptrborder);
  glDeleteBuffers(1, &bufptrborder);
}

/**
\brief Turns on and off the drawing of the box border.

\param d --- True to turn the border drawing on and false for off.

*/

void SimpleSurface::setDrawBorder(GLboolean d) { drawBorder = d; }

/**
\brief Turns on and off the drawing of the box faces.

\param d --- True to turn the face drawing on and false for off.

*/

void SimpleSurface::setDrawFaces(GLboolean d) { drawFaces = d; }

/**
\brief Sets the solid box color.

\param r --- Red channel for the box color.
\param g --- Green channel for the box color.
\param b --- Blue channel for the box color.
\param a --- Alpha channel for the box color.

*/

void SimpleSurface::setColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a) {
  Color = glm::vec4(r, g, b, a);
  LoadDataToGraphicsCard();
}

/**
\brief Sets the border color.

\param r --- Red channel for the border color.
\param g --- Green channel for the border color.
\param b --- Blue channel for the border color.
\param a --- Alpha channel for the border color.

*/

void SimpleSurface::setBorderColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a) {
  BoarderColor = glm::vec4(r, g, b, a);
  LoadDataToGraphicsCard();
}

/**
\brief Turns on and off the use of height values for setting the surface color.

\param d --- True to use height values and false for solid color faces.

*/

void SimpleSurface::setColorByHeight(GLboolean d) {
  if (colorByHeight != d) {
    colorByHeight = d;
    LoadDataToGraphicsCard();
  }
}

/**
\brief Returns if the grid border is being drawn.

*/

GLboolean SimpleSurface::getDrawBorder() { return drawBorder; }

/**
\brief Returns if the grid faces are being drawn.

*/

GLboolean SimpleSurface::getDrawFaces() { return drawFaces; }

/**
\brief Returns if the face colors are set by the height of the data point.

*/

GLboolean SimpleSurface::getColorByHeight() { return colorByHeight; }

/**
\brief Loads the vertex and color data to the graphics card.

*/

void SimpleSurface::LoadDataToGraphicsCard() {
  GLuint vPosition = 0;
  GLuint vColor = 1;

  GLushort indices[2400];
  int pos = 0;
  for (int i = 0; i <= 20; i++)
    for (int j = 0; j <= 20; j++) {
      if (i + 1 <= 20 && j + 1 <= 20) {
        indices[pos++] = i * 21 + j;
        indices[pos++] = i * 21 + j + 1;
        indices[pos++] = (i + 1) * 21 + j;

        indices[pos++] = (i + 1) * 21 + j;
        indices[pos++] = i * 21 + j + 1;
        indices[pos++] = (i + 1) * 21 + j + 1;
      }
    }

  GLushort border_indices[1680];
  pos = 0;
  for (int i = 0; i <= 20; i++)
    for (int j = 0; j <= 20; j++) {
      if (i + 1 <= 20) {
        border_indices[pos] = i * 21 + j;
        pos++;
        border_indices[pos] = (i + 1) * 21 + j;
        pos++;
      }

      if (j + 1 <= 20) {
        border_indices[pos] = i * 21 + j;
        pos++;
        border_indices[pos] = i * 21 + j + 1;
        pos++;
      }
    }

  GLfloat colors[1323];

  if (colorByHeight) {
    float minHeight = data[0][0][1];
    float maxHeight = data[0][0][1];

    for (int i = 0; i <= 20; i++)
      for (int j = 0; j <= 20; j++) {
        if (minHeight > data[i][j][1])
          minHeight = data[i][j][1];
        if (maxHeight < data[i][j][1])
          maxHeight = data[i][j][1];
      }

    for (int i = 0; i < 441; i++) {
      float ht = data[i / 21][i % 21][1];
      float adj = (ht - minHeight) / (maxHeight - minHeight);

      colors[3 * i] = Color.r * adj;
      colors[3 * i + 1] = Color.g * adj;
      colors[3 * i + 2] = Color.b * adj;
    }
  } else {
    for (int i = 0; i < 441; i++) {
      colors[3 * i] = Color.r;
      colors[3 * i + 1] = Color.g;
      colors[3 * i + 2] = Color.b;
    }
  }

  GLfloat border_colors[1323];
  for (int i = 0; i < 441; i++) {
    border_colors[3 * i] = BoarderColor.r;
    border_colors[3 * i + 1] = BoarderColor.g;
    border_colors[3 * i + 2] = BoarderColor.b;
  }

  glBindVertexArray(vboptr);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboptr);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
               GL_DYNAMIC_DRAW);

  glBindBuffer(GL_ARRAY_BUFFER, bufptr);
  glBufferData(GL_ARRAY_BUFFER, sizeof(data) + sizeof(colors), NULL,
               GL_DYNAMIC_DRAW);

  glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(data), data);
  glBufferSubData(GL_ARRAY_BUFFER, sizeof(data), sizeof(colors), colors);
  glVertexAttribPointer(vColor, 3, GL_FLOAT, GL_FALSE, 0,
                        BUFFER_OFFSET(sizeof(data)));
  glVertexAttribPointer(vPosition, 3, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

  glEnableVertexAttribArray(vPosition);
  glEnableVertexAttribArray(vColor);

  glBindVertexArray(vboptrborder);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboptrborder);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(border_indices), border_indices,
               GL_DYNAMIC_DRAW);

  glBindBuffer(GL_ARRAY_BUFFER, bufptrborder);
  glBufferData(GL_ARRAY_BUFFER, sizeof(data) + sizeof(border_colors), NULL,
               GL_DYNAMIC_DRAW);

  glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(data), data);
  glBufferSubData(GL_ARRAY_BUFFER, sizeof(data), sizeof(border_colors),
                  border_colors);
  glVertexAttribPointer(vColor, 3, GL_FLOAT, GL_FALSE, 0,
                        BUFFER_OFFSET(sizeof(data)));
  glVertexAttribPointer(vPosition, 3, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

  glEnableVertexAttribArray(vPosition);
  glEnableVertexAttribArray(vColor);
}

/**
\brief Draws the box to the screen.

*/

void SimpleSurface::draw() {
  if (drawFaces) {
    glBindVertexArray(vboptr);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboptr);
    glDrawElements(GL_TRIANGLES, 2400, GL_UNSIGNED_SHORT, NULL);
  }

  if (drawBorder) {
    glBindVertexArray(vboptrborder);
    // glLineWidth(2);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboptrborder);
    glDrawElements(GL_LINES, 1680, GL_UNSIGNED_SHORT, NULL);
    // glLineWidth(1);
  }
}
