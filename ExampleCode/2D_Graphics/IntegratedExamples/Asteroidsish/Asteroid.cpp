#include "Asteroid.h"

/**
\file Asteroid.cpp
\brief Asteroid object for the drawing, data, and updating the attributes of the asteroid.

\author    Don Spickler
\version   1.1
\date      Written: 2/17/2016  <BR> Revised: 2/20/2016

*/

/**
\brief Constructor

\param st --- sf::Time time-stamp of the start time of the creation of the asteroid.
Used for the calculation of position and rotation.
\param moveSp --- Speed at which the asteroid is moving.
\param rotSp --- Speed at which the asteroid is rotating.
\param sz --- Size of the asteroid.
\param p --- glm::vec2 which stores the current position of the center of the asteroid.
\param dir --- glm::vec2 which stores the current direction the asteroid is moving.
\param r --- Red channel of the color of the asteroid.
\param g --- Green channel of the color of the asteroid.
\param b --- Blue channel of the color of the asteroid.

Creates an asteroid object, loads the attributes, generates the needed buffers
and IDs, and finally calls the function to load the object data up to the graphics card.

*/

Asteroid::Asteroid(sf::Time st, GLfloat moveSp, GLfloat rotSp, GLfloat sz,
                   glm::vec2 p, glm::vec2 dir, GLfloat r, GLfloat g, GLfloat b)
{
    glGenVertexArrays(1, &AsteroidVAO);
    glGenBuffers(1, &VertexBuffer);
    glGenBuffers(1, &ColorBuffer);
    glGenBuffers(1, &AsteroidEBO);

    LoadAsteroidInfo(st, moveSp, rotSp, sz, p, dir, r, g, b, GL_FALSE);
}

/**
\brief Destructor

Releases all of the buffer data space used by the asteroid on the graphics card.

*/

Asteroid::~Asteroid()
{
    glBindVertexArray(AsteroidVAO);
    glDeleteBuffers(1, &VertexBuffer);
    glDeleteBuffers(1, &ColorBuffer);
    glDeleteBuffers(1, &AsteroidEBO);
}


/**
\brief Loads the asteroid information.

\param st --- sf::Time time-stamp of the start time of the creation of the asteroid.
Used for the calculation of position and rotation.
\param moveSp --- Speed at which the asteroid is moving.
\param rotSp --- Speed at which the asteroid is rotating.
\param sz --- Size of the asteroid.
\param p --- glm::vec2 which stores the current position of the center of the asteroid.
\param dir --- glm::vec2 which stores the current direction the asteroid is moving.
\param r --- Red channel of the color of the asteroid.
\param g --- Green channel of the color of the asteroid.
\param b --- Blue channel of the color of the asteroid.
\param inplay --- Flag if the asteroid is being used for the current game.  If false,
updates and drawing are ignored.  This allows the programmer to store more asteroids
than are currently being used for the game.

Loads the attributes, randomly makes and calls the function to load the object data
up to the graphics card.

*/

void Asteroid::LoadAsteroidInfo(sf::Time st, GLfloat moveSp, GLfloat rotSp, GLfloat sz,
                                glm::vec2 p, glm::vec2 dir, GLfloat r, GLfloat g, GLfloat b, GLboolean inplay)
{
    rotationSpeed = rotSp;
    rotation = 0;
    moveSpeed = moveSp;
    position = p;
    startposition = p;
    direction = dir;
    rocksize = sz;
    StartTime = st;
    InPlay = inplay;

    color[0] = r;
    color[1] = g;
    color[2] = b;

    for (int i = 0; i < 20; i++)
        edges[i] = sz-sz*frand(0, 0.2);

    LoadDataToGraphicsCard();
}

/**
\brief Loads the vertex data, color data, and index arrays to
the graphics card.

Specifically,

- Creates an indices array for a line loop draw.
- Creates a color array for each vertex.
- Creates the vertices array given the current position and rotation
of the asteroid.
- Loads the arrays to the respective buffers.

*/

void Asteroid::LoadDataToGraphicsCard()
{
    if (!isInPlay())
        return;

    vPosition = 0;
    vColor = 1;

    // Create indices array assuming a line loop draw.
    GLuint indices[20];
    for (int i = 0; i < 20; i++)
        indices[i] = i;

    // Create the color array, constant color.
    GLfloat vertexColors[60];
    for (int s = 0; s < 20; s++)
        for (int i = 0; i < 3; i++)
            vertexColors[3*s+i] = color[i];

    // Create the vertices array, given the current position and rotation.
    GLfloat vertices[40];
    for (int s = 0; s < 20; s++)
    {
        vertices[2*s] = position.x + edges[s]*cos(s*(2*PI)/20+rotation*deg);
        vertices[2*s+1] = position.y + edges[s]*sin(s*(2*PI)/20+rotation*deg);
    }

    // Bind (turn on) a vertex array.
    glBindVertexArray(AsteroidVAO);

    // Load the indexing arrays on the graphics card.
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, AsteroidEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Bind (turn on) the vertex buffer (storage location).
    glBindBuffer(GL_ARRAY_BUFFER, VertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STREAM_DRAW);
    glVertexAttribPointer(vPosition, 2, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

    // Bind (turn on) the color buffer (storage location).
    glBindBuffer(GL_ARRAY_BUFFER, ColorBuffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertexColors), vertexColors, GL_STREAM_DRAW);
    glVertexAttribPointer(vColor, 3, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

    // Set position indexes for shader streams.
    glEnableVertexAttribArray(vPosition);
    glEnableVertexAttribArray(vColor);
}

/**
\brief Invokes the draw routines to draw the asteroid.

*/

void Asteroid::draw()
{
    if (!isInPlay())
        return;

    glBindVertexArray(AsteroidVAO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, AsteroidEBO);
    glDrawElements(GL_LINE_LOOP, 20, GL_UNSIGNED_INT, NULL);
}

/**
\brief Updates the current position and rotation of the asteroid.

Uses the SFML clock to set the position and rotation of the asteroid, then
uses the LoadDataToGraphicsCard() method to transfer the data to the graphics
card.

\param now --- sf::Time object holding the current time.

*/

void Asteroid::UpdatePosition(sf::Time now)
{
    if (!isInPlay())
        return;

    sf::Time et = now - StartTime;
    position = startposition + et.asSeconds()*direction*moveSpeed;
    rotation = rotationSpeed*et.asSeconds();
    if (rotation > 360) rotation = rotation - 360;
    if (rotation < 0) rotation = rotation + 360;

    LoadDataToGraphicsCard();
}

/**
\brief Finds the distance between the center of the asteroid and
the origin.

*/

GLfloat Asteroid::distance()
{
    return glm::length(position);
}

/**
\brief Finds the distance squared between the center of the asteroid and
the origin.

*/

GLfloat Asteroid::distancesq()
{
    return position.x * position.x + position.y * position.y;
}

/**
\brief Returns the position of the center of the asteroid.

\return glm::vec2 type holding the coordinates of the center of the asteroid.

*/

glm::vec2 Asteroid::getPosition()
{
    return position;
}

/**
\brief Sets the position of the center of the asteroid.

\param p --- glm::vec2 type of the new center.

*/

void Asteroid::setPosition(glm::vec2 p)
{
    position = p;
}

/**
\brief Gets the size of the asteroid.

\return The size of the asteroid.

*/

GLfloat Asteroid::getSize()
{
    return rocksize;
}

/**
\brief Gets the play state of the asteroid.

\return True if the asteroid is in play, false otherwise.

*/

GLboolean Asteroid::isInPlay()
{
    return InPlay;
}

/**
\brief Sets the play state of the asteroid.

\param b --- GLboolean for the new state.

*/

void Asteroid::setInPlay(GLboolean b)
{
    InPlay = b;
}

/**
\brief Sets the play state of the asteroid to true.

*/

void Asteroid::setInPlayOn()
{
    InPlay = GL_TRUE;
}

/**
\brief Sets the play state of the asteroid to false.

*/

void Asteroid::setInPlayOff()
{
    InPlay = GL_FALSE;
}
