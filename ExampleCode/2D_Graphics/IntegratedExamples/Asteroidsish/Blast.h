#ifndef BLAST_H_INCLUDED
#define BLAST_H_INCLUDED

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
\file Blast.h
\brief Header file for the Blast.cpp file.

\author    Don Spickler
\version   1.1
\date      Written: 2/17/2016  <BR> Revised: 2/20/2016

*/

/**
\class Blast

\brief A single blast object to be incorporated in the Asteroids-ish program.

A blast is when an asteroid has been destroyed there is a brief time when the
debris of the destruction is visible, this is the blast.

*/

class Blast
{
private:
    glm::vec2 position;   ///<  Current position of the center of the blast
    GLfloat size;         ///<  Size of the blast
    GLfloat intensity;    ///<  Intensity of the blast
    glm::vec2 pts[20];    ///<  Array of points that make up the blast
    sf::Time StartTime;   ///<  Timestamp of the start time of the blast
    GLboolean InPlay;     ///<  If the blast is in play, i.e. being executed

    GLuint BlastVAO;      ///<  Vertex Array Object ID
    GLuint VertexBuffer;  ///<  Vertex Information Array Buffer ID
    GLuint ColorBuffer;   ///<  Color Array Buffer ID
    GLuint BlastEBO;      ///<  Indices Array Object ID

    GLint vPosition;      ///<  Array Buffer position index.
    GLint vColor;         ///<  Array Buffer color index.

    void LoadDataToGraphicsCard();

public:
    Blast(GLfloat sz = 1, glm::vec2 p = glm::vec2(0, 0), sf::Time st = sf::Time::Zero);
    ~Blast();

    void LoadBlastInfo(glm::vec2 p, GLfloat sz, sf::Time st, GLboolean inplay);
    void draw();
    void UpdateBlast(sf::Time now);
    glm::vec2 getPosition();
    GLfloat getSize();
    GLboolean isInPlay();
    void setInPlay(GLboolean b);
    void setInPlayOn();
    void setInPlayOff();
};

#endif // BLAST_H_INCLUDED
