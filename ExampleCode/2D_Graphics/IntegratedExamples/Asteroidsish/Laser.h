#ifndef LASER_H_INCLUDED
#define LASER_H_INCLUDED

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

/**
\file Laser.h
\brief Header file for the Laser.cpp file.

\author    Don Spickler
\version   1.1
\date      Written: 2/17/2016  <BR> Revised: 2/20/2016

*/

/**
\class Laser

\brief A single laser object to be incorporated in the Asteroids-ish program.

*/

class Laser
{
private:
    glm::vec2 position;       ///< Position of the laser blast.
    glm::vec2 startposition;  ///< Starting position of the laser blast.
    glm::vec2 direction;      ///< Direction laser blast is moving.
    GLfloat laserSpeed;       ///< Speed of the laser.
    GLfloat color[3];         ///< (r, g, b) values for the color, in that order.

    GLboolean InPlay;     ///< If the laser is in play or not.
    sf::Time StartTime;   ///< Timestamp of the beginning of the laser fire.

    GLuint LaserVAO;      ///< Vertex Array Object ID.
    GLuint VertexBuffer;  ///< Vertex Information Array Buffer ID.
    GLuint ColorBuffer;   ///< Color Array Buffer ID.
    GLuint LaserEBO;      ///< Indices Array Object ID.

    GLint vPosition;       ///< Array Buffer position index.
    GLint vColor;          ///< Array Buffer color index.

    void LoadDataToGraphicsCard();

public:
    Laser(glm::vec2 p = glm::vec2(0,0), glm::vec2 dir = glm::vec2(0,0), GLfloat sp = 1, sf::Time st = sf::Time::Zero);
    ~Laser();
    void LoadLaserInfo(glm::vec2 p, glm::vec2 dir, GLfloat sp, sf::Time st, GLfloat r, GLfloat g, GLfloat b, GLboolean inplay);
    void draw();
    void UpdatePosition(sf::Time now);
    glm::vec2 getPosition();
    GLboolean isInPlay();
    void setInPlay(GLboolean b);
    void setInPlayOn();
    void setInPlayOff();
};

#endif // LASER_H_INCLUDED
