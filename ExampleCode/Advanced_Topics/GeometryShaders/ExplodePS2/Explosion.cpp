#include "Explosion.h"

/**
    \file Explosion.cpp
    \brief Explosion particle system.

    \author    Don Spickler
    \version   1.1
    \date      12/31/2020

*/

/**
    \brief Constructor

    \param x --- X value of the explosion center.
    \param y --- Y value of the explosion center.
    \param z --- Z value of the explosion center.
    \param pts --- Number of points to use in the rendering.

    Creates the system and then calls the data loading method.

*/

Explosion::Explosion(float x, float y, float z, int pts) {
  numPoints = pts;
  position = glm::vec4(x, y, z, 1);
  LoadDataToGraphicsCard();
}

/**
    \brief Destructor

*/

Explosion::~Explosion() {}

/**
    \brief Loads the vertex and random velocity vectors to the graphics card.

*/

void Explosion::LoadDataToGraphicsCard() {
  glGenVertexArrays(1, &vboptr);
  glBindVertexArray(vboptr);
  glGenBuffers(1, &eboptr);

  GLuint indices[numPoints];
  glm::vec3 vels[numPoints];
  glm::vec4 positions[numPoints];

  for (int i = 0; i < numPoints; i++) {
    indices[i] = i;
    positions[i] = position;
    vels[i] =
        glm::vec3(2.0 * rand() / RAND_MAX - 1, 2.0 * rand() / RAND_MAX - 1,
                  2.0 * rand() / RAND_MAX - 1);

    vels[i] =
        ((float)(0.5 * rand() / RAND_MAX + 0.5)) * glm::normalize(vels[i]);
    // vels[i] = glm::normalize(vels[i]);
  }

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboptr);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
               GL_DYNAMIC_DRAW);

  glGenBuffers(1, &bufptr);
  glBindBuffer(GL_ARRAY_BUFFER, bufptr);
  glBufferData(GL_ARRAY_BUFFER, sizeof(positions) + sizeof(vels), NULL,
               GL_DYNAMIC_DRAW);

  glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(positions), positions);
  glBufferSubData(GL_ARRAY_BUFFER, sizeof(positions), sizeof(vels), vels);

  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0,
                        BUFFER_OFFSET(sizeof(positions)));
  glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

  glEnableVertexAttribArray(0); // Positions
  glEnableVertexAttribArray(1); // Velocities
}

/**
    \brief Renders the points of the system.

*/

void Explosion::draw() {
  glBindVertexArray(vboptr);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboptr);
  glDrawElements(GL_POINTS, numPoints, GL_UNSIGNED_INT, NULL);
}
