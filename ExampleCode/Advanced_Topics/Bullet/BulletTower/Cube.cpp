#include "Cube.h"

/**
\file Cube.cpp

\brief Implementation file for the Cube class.

\author    Don Spickler
\version   1.2
\date      3/3/2018

*/

/**
\brief Constructor

Simply stores the pointer of the GraphicsEngine.

*/

Cube::Cube() {
  glGenVertexArrays(1, &vboptr);
  glGenBuffers(1, &eboptr);
  glGenBuffers(1, &bufptr);

  Color = glm::vec4(1, 1, 1, 1);

  LoadDataToGraphicsCard();
}

/**
\brief Destructor

Removes allocated data from the graphics card.

*/

Cube::~Cube() {
  glBindVertexArray(vboptr);
  glDeleteBuffers(1, &bufptr);
  glDeleteBuffers(1, &eboptr);
}

/**
\brief Sets the solid box color.

\param r --- Red channel for the box color.

\param g --- Green channel for the box color.

\param b --- Blue channel for the box color.

\param a --- Alpha channel for the box color.

*/

void Cube::setColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a) {
  Color = glm::vec4(r, g, b, a);
  LoadDataToGraphicsCard();
}

/**
\brief Loads the vertex and color data to the graphics card.

*/

void Cube::LoadDataToGraphicsCard() {
  GLuint vPosition = 0;
  GLuint vColor = 1;
  GLuint vNormal = 2;
  GLuint vTex = 3;

  GLushort indices[] = {0,  1,  2,  2,  3,  0,  6,  5,  4,  4,  7,  6,
                        10, 9,  8,  8,  11, 10, 12, 13, 14, 14, 15, 12,
                        16, 17, 18, 18, 19, 16, 22, 21, 20, 20, 23, 22};

  GLfloat points[] = {
      -0.5, 0.5,  0.5,  1, -0.5, -0.5, 0.5,  1,
      0.5,  -0.5, 0.5,  1, 0.5,  0.5,  0.5,  1,

      -0.5, 0.5,  -0.5, 1, -0.5, -0.5, -0.5, 1,
      0.5,  -0.5, -0.5, 1, 0.5,  0.5,  -0.5, 1,

      -0.5, 0.5,  0.5,  1, -0.5, 0.5,  -0.5, 1,
      0.5,  0.5,  -0.5, 1, 0.5,  0.5,  0.5,  1,

      -0.5, -0.5, 0.5,  1, -0.5, -0.5, -0.5, 1,
      0.5,  -0.5, -0.5, 1, 0.5,  -0.5, 0.5,  1,

      0.5,  -0.5, 0.5,  1, 0.5,  -0.5, -0.5, 1,
      0.5,  0.5,  -0.5, 1, 0.5,  0.5,  0.5,  1,

      -0.5, -0.5, 0.5,  1, -0.5, -0.5, -0.5, 1,
      -0.5, 0.5,  -0.5, 1, -0.5, 0.5,  0.5,  1,
  };

  GLfloat normals[] = {
      0,  0,  1,  0,  0,  1,  0,  0,  1,  0,  0,  1,

      0,  0,  -1, 0,  0,  -1, 0,  0,  -1, 0,  0,  -1,

      0,  1,  0,  0,  1,  0,  0,  1,  0,  0,  1,  0,

      0,  -1, 0,  0,  -1, 0,  0,  -1, 0,  0,  -1, 0,

      1,  0,  0,  1,  0,  0,  1,  0,  0,  1,  0,  0,

      -1, 0,  0,  -1, 0,  0,  -1, 0,  0,  -1, 0,  0,
  };

  GLfloat tex[] = {
      0, 0, 0, 1, 1, 1, 1, 0,

      1, 0, 1, 1, 0, 1, 0, 0,

      1, 0, 1, 1, 0, 1, 0, 0,

      0, 0, 0, 1, 1, 1, 1, 0,

      0, 1, 1, 1, 1, 0, 0, 0,

      1, 1, 0, 1, 0, 0, 1, 0,
  };

  GLfloat colors[72];
  for (int i = 0; i < 24; i++) {
    colors[3 * i] = Color.r;
    colors[3 * i + 1] = Color.g;
    colors[3 * i + 2] = Color.b;
  }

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
  glVertexAttribPointer(vColor, 3, GL_FLOAT, GL_FALSE, 0,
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

void Cube::draw() {
  glBindVertexArray(vboptr);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboptr);
  glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_SHORT, NULL);
}
