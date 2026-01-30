#ifndef ASTEROID_H_INCLUDED
#define ASTEROID_H_INCLUDED

#ifdef __APPLE__
    #include <OpenGL/gl3.h>
    #include <OpenGL/glu.h>
#else
    #include <GL/glew.h>
#endif // __APPLE__

#include <SFML/Graphics.hpp>
#include <SFML/OpenGL.hpp>
#include <SFML/System.hpp>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <cmath>
#include <cstdlib>
#include <time.h>
#include <iostream>

#include "ProgramDefines.h"
#include "SupportFunctions.h"

/**
\file Asteroid.h
\brief Header file for the Asteroids.cpp file.

\author    Don Spickler
\version   1.1
\date      Written: 2/17/2016  <BR> Revised: 2/20/2016

*/

/**
\class Asteroid

\brief A single asteroid object to be incorporated in the Asteroids-ish program.

*/

class Asteroid
{
private:
    GLfloat rotationSpeed;    ///<  The speed the asteroid rotates
    GLfloat rotation;         ///<  The current rotation of the asteroid
    GLfloat moveSpeed;        ///<  Speed the asteroid moves
    glm::vec2 position;       ///<  Current position of the center of the asteroid
    glm::vec2 startposition;  ///<  Start position of the center of the asteroid
    glm::vec2 direction;      ///<  The direction the asteroid is moving.
    GLfloat rocksize;         ///<  Size of the asteroid.
    GLfloat edges[20];        ///<  Array of radii (max the size) used to give the asteroid a jagged edge
    GLfloat color[3];         ///<  (r, g, b) values for the color, in that order
    sf::Time StartTime;       ///<  Timestamp for the time the asteroid was put into play
    GLboolean InPlay;         ///<  Boolean which determines if the asteroid is in play or not

    GLuint AsteroidVAO;    ///< Vertex Array Object ID.
    GLuint VertexBuffer;   ///< Vertex Information Array Buffer ID.
    GLuint ColorBuffer;    ///< Color Array Buffer ID.
    GLuint AsteroidEBO;    ///< Indices Array Object ID.

    GLint vPosition;       ///< Array Buffer position index.
    GLint vColor;          ///< Array Buffer color index.

    void LoadDataToGraphicsCard();

public:
    Asteroid(sf::Time st = sf::Time::Zero, GLfloat moveSp = 0, GLfloat rotSp = 0,
             GLfloat sz = 10, glm::vec2 p = glm::vec2(0,0), glm::vec2 dir = glm::vec2(0,0),
             GLfloat r = 1, GLfloat g = 1, GLfloat b = 1);

    ~Asteroid();

    void LoadAsteroidInfo(sf::Time st, GLfloat moveSp, GLfloat rotSp, GLfloat sz,
                          glm::vec2 p, glm::vec2 dir, GLfloat r, GLfloat g, GLfloat b, GLboolean inplay);

    void draw();
    void UpdatePosition(sf::Time st);
    GLfloat distancesq();
    GLfloat distance();
    glm::vec2 getPosition();
    void setPosition(glm::vec2 p);
    GLfloat getSize();
    GLboolean isInPlay();
    void setInPlay(GLboolean b);
    void setInPlayOn();
    void setInPlayOff();
};

#endif // ASTEROID_H_INCLUDED
