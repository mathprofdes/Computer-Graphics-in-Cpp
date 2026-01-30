#ifndef SPACESHIP_H_INCLUDED
#define SPACESHIP_H_INCLUDED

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

#include <iostream>
#include <math.h>

#include "ProgramDefines.h"

/**
\file SpaceShip.h

\brief Header file for SpaceShip.cpp

\author    Don Spickler
\version   1.1
\date      Written: 2/17/2016  <BR> Revised: 2/20/2016

*/

/**
\class SpaceShip

\brief The SpaceShip class holds position, rotation, and color data for the space ship.
It also has facilities for loading the data to the graphics card and invoking draw
commands on the data.

*/

class SpaceShip
{
private:
    GLfloat radius;         ///< Radius of the shield.
    GLint sides;            ///< The number of sides used to draw the shield.
    glm::vec2 position;     ///< Position of the center of the ship.
    GLfloat rotation;       ///< Current rotation of the ship.
    GLfloat color[3];       ///< (r, g, b) values for the color of the shield, in that order.
    GLfloat shipcolor[12];  ///< (r, g, b) values for the color, in that order.
    sf::Time LastMoveTime;  ///< Timestamp of the last movement.  Used to manage the rotational speed during game play.
    GLfloat ShieldStrength; ///< Amount of the shield that is left.

    GLuint ShipVAO;      ///< Vertex Array Object ID.
    GLuint VertexBuffer; ///< Vertex Information Array Buffer ID.
    GLuint ColorBuffer;  ///< Color Array Buffer ID.
    GLuint ShieldEBO;    ///< Indices Array Object ID for the shields.
    GLuint ShipEBO;      ///< Indices Array Object ID for the ship.

    GLint vPosition;  ///< Array Buffer position index.
    GLint vColor;     ///< Array Buffer color index.

    void LoadDataToGraphicsCard();
    void LoadShipDataToGraphicsCard();
    void LoadShieldDataToGraphicsCard();

public:
    SpaceShip(GLfloat cx = 0, GLfloat cy = 0, GLfloat r = 9, GLint s = 100);
    ~SpaceShip();

    void setRadius(GLfloat r);
    void setSides(GLint s);
    void setPosition(glm::vec2 p);
    void setColor(GLfloat r, GLfloat g,GLfloat b);
    GLfloat getRadius();
    GLfloat getRotation();
    GLint getSides();
    GLfloat getShieldStrength();
    void setShieldStrength(GLfloat st);
    void addToShieldStrength(GLfloat st);
    void setShieldColorFromStrength();
    glm::vec2 getPosition();
    void addRotation(sf::Time t, GLfloat r = 2.0);
    void ResetShipClock();
    void draw();
};

#endif // SPACESHIP_H_INCLUDED
