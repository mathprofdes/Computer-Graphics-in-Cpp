#include "Blast.h"

/**
\file Blast.cpp
\brief Blast object for the drawing, data, and updating the attributes of a blast.

A blast is when an asteroid has been destroyed there is a brief time when the
debris of the destruction is visible, this is the blast.

\author    Don Spickler
\version   1.1
\date      Written: 2/17/2016  <BR> Revised: 2/20/2016

*/

/**
\brief Constructor

\param sz --- Size of the blast.
\param p --- glm::vec2 which stores the current position of the center of the blast.
\param st --- sf::Time time-stamp of the start time of the creation of the blast.

Generates the needed buffers and IDs, and calls the function to load the object
data up to the graphics card.

*/

Blast::Blast(GLfloat sz, glm::vec2 p, sf::Time st)
{
    glGenVertexArrays(1, &BlastVAO);
    glGenBuffers(1, &VertexBuffer);
    glGenBuffers(1, &ColorBuffer);
    glGenBuffers(1, &BlastEBO);

    LoadBlastInfo(p, sz, st, GL_FALSE);
}

/**
\brief Destructor

Releases all of the buffer data space used by the asteroid on the graphics card.

*/

Blast::~Blast()
{
    glBindVertexArray(BlastVAO);
    glDeleteBuffers(1, &VertexBuffer);
    glDeleteBuffers(1, &ColorBuffer);
    glDeleteBuffers(1, &BlastEBO);
}


/**
\brief Sets the attributes and loads the data to the graphics card.

\param sz --- Size of the blast.
\param p --- glm::vec2 which stores the current position of the center of the blast.
\param st --- sf::Time time-stamp of the start time of the creation of the blast.
\param inplay --- GLboolean type to determine if the blast is to be drawn and updated.

*/

void Blast::LoadBlastInfo(glm::vec2 p, GLfloat sz, sf::Time st, GLboolean inplay)
{
    position = p;
    size = sz;
    intensity = 1;
    StartTime = st;
    InPlay = inplay;

    for (int i = 0; i < 20; i++)
    {
        GLfloat dr = frand();
        GLfloat drot = frand();
        pts[i].x = position.x+size*dr*cos(drot*2*PI);
        pts[i].y = position.y+size*dr*sin(drot*2*PI);
    }

    LoadDataToGraphicsCard();
}

/**
\brief Loads the data to the graphics card.

*/

void Blast::LoadDataToGraphicsCard()
{
    if (!isInPlay())
        return;

    vPosition = 0;
    vColor = 1;

    GLuint indices[20];
    for (int i = 0; i < 20; i++)
        indices[i] = i;

    GLfloat vertices[40];
    for (int i = 0; i < 20; i++)
    {
        vertices[2*i] = pts[i].x;
        vertices[2*i+1] = pts[i].y;
    }

    GLfloat colors[60];
    for (int i = 0; i < 20; i++)
        for (int j = 0; j < 3; j++)
            colors[3*i+j] = intensity;

    // Bind (turn on) a vertex array.
    glBindVertexArray(BlastVAO);

    // Load the indexing arrays on the graphics card.
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, BlastEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Bind (turn on) the vertex buffer (storage location).
    glBindBuffer(GL_ARRAY_BUFFER, VertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(vPosition, 2, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

    // Bind (turn on) the color buffer (storage location).
    glBindBuffer(GL_ARRAY_BUFFER, ColorBuffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(colors), colors, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(vColor, 3, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

    // Set position indexes for shader streams.
    glEnableVertexAttribArray(vPosition);
    glEnableVertexAttribArray(vColor);
}

/**
\brief Invokes the draw routines to draw the asteroid.

*/

void Blast::draw()
{
    if (!isInPlay())
        return;

    glBindVertexArray(BlastVAO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, BlastEBO);
    glDrawElements(GL_POINTS, 20, GL_UNSIGNED_INT, NULL);
}

/**
\brief Updates the blast data.

Uses the SFML clock to set the intensity and random debris positions, then
uses the LoadDataToGraphicsCard() method to transfer the data to the graphics
card.

\param now --- sf::Time object holding the current time.

*/

void Blast::UpdateBlast(sf::Time now)
{
    if (!isInPlay())
        return;

    float et = (now - StartTime).asSeconds();

    if (et > 0.5)
    {
        InPlay = GL_FALSE;
        intensity = 0;
        return;
    }

    intensity = 1 - et;

    for (int i = 0; i < 20; i++)
    {
        GLfloat dr = frand();
        GLfloat drot = frand();
        pts[i].x = position.x+1.5*size*dr*cos(drot*2*PI);
        pts[i].y = position.y+1.5*size*dr*sin(drot*2*PI);
    }

    LoadDataToGraphicsCard();
}

/**
\brief Returns the position of the center of the blast.

\return glm::vec2 type holding the coordinates of the center of the blast.

*/

glm::vec2 Blast::getPosition()
{
    return position;
}

/**
\brief Gets the size of the blast.

\return The size of the blast.

*/

GLfloat Blast::getSize()
{
    return size;
}

/**
\brief Gets the play state of the blast.

\return True if the blast is in play, false otherwise.

*/

GLboolean Blast::isInPlay()
{
    return InPlay;
}

/**
\brief Sets the play state of the blast.

\param b --- GLboolean for the new state.

*/

void Blast::setInPlay(GLboolean b)
{
    InPlay = b;
}

/**
\brief Sets the play state of the blast to true.

*/

void Blast::setInPlayOn()
{
    setInPlay(GL_TRUE);
}

/**
\brief Sets the play state of the blast to false.

*/

void Blast::setInPlayOff()
{
    setInPlay(GL_FALSE);
}
