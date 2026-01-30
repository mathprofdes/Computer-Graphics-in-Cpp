#include "Laser.h"

/**
\file Laser.cpp
\brief Laser object for the drawing, data, and updating the attributes of the laser.

\author    Don Spickler
\version   1.1
\date      Written: 2/17/2016  <BR> Revised: 2/20/2016

*/

/**
\brief Constructor

glm::vec2 p, glm::vec2 dir, GLfloat sp, sf::Time st

\param p --- glm::vec2 which stores the current position of the laser.
\param dir --- glm::vec2 which stores the current direction the laser is moving.
\param sp --- Speed at which the laser is moving.
\param st --- sf::Time time-stamp of the start time of the creation of the laser.

Generates the needed buffers and IDs, and finally calls the function to load the
object data up to the graphics card.

*/


Laser::Laser(glm::vec2 p, glm::vec2 dir, GLfloat sp, sf::Time st)
{
    glGenVertexArrays(1, &LaserVAO);
    glGenBuffers(1, &VertexBuffer);
    glGenBuffers(1, &ColorBuffer);
    glGenBuffers(1, &LaserEBO);

    LoadLaserInfo(p, dir, sp, st, 1, 1, 1, GL_FALSE);
}

/**
\brief Destructor

Releases all of the buffer data space used by the asteroid on the graphics card.

*/

Laser::~Laser()
{
    glBindVertexArray(LaserVAO);
    glDeleteBuffers(1, &VertexBuffer);
    glDeleteBuffers(1, &ColorBuffer);
    glDeleteBuffers(1, &LaserEBO);
}


/**
\brief Loads the laser information.

\param p --- glm::vec2 which stores the current position of the center of the laser.
\param dir --- glm::vec2 which stores the current direction the laser is moving.
\param sp --- Speed at which the laser is moving.
\param st --- sf::Time time-stamp of the start time of the creation of the laser.
Used for the calculation of position.
\param r --- Red channel of the color of the laser.
\param g --- Green channel of the color of the laser.
\param b --- Blue channel of the color of the laser.
\param inplay --- Flag if the laser is being used for the current game.  If false,
updates and drawing are ignored.  This allows the programmer to store more lasers
than are currently being used for the game.

Loads the attributes of the object and call the loader to the graphics card.

*/

void Laser::LoadLaserInfo(glm::vec2 p, glm::vec2 dir, GLfloat sp, sf::Time st, GLfloat r, GLfloat g, GLfloat b, GLboolean inplay)
{
    position = p;
    startposition = p;
    direction = dir;
    laserSpeed = sp;
    StartTime = st;

    color[0] = r;
    color[1] = g;
    color[2] = b;

    InPlay = inplay;

    LoadDataToGraphicsCard();
}

/**
\brief Loads the vertex data, color data, and index arrays to the graphics card.

Specifically,

- Creates an indices array for a line draw.
- Creates a color array for each vertex.
- Creates the vertices array given the current position of the laser.
- Loads the arrays to the respective buffers.

*/

void Laser::LoadDataToGraphicsCard()
{
    if (!isInPlay())
        return;

    vPosition = 0;
    vColor = 1;

    GLuint indices[2] = {0, 1};

    GLfloat vertices[4];
    vertices[0] = position.x;
    vertices[1] = position.y;
    vertices[2] = position.x - 0.5*direction.x;
    vertices[3] = position.y - 0.5*direction.y;

    GLfloat colors[6];
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 3; j++)
            colors[3*i+j] = color[j];

    // Bind (turn on) a vertex array.
    glBindVertexArray(LaserVAO);

    // Load the indexing arrays on the graphics card.
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, LaserEBO);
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
\brief Invokes the draw routines to draw the laser.

*/

void Laser::draw()
{
    if (!isInPlay())
        return;

    glBindVertexArray(LaserVAO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, LaserEBO);
    glDrawElements(GL_LINES, 2, GL_UNSIGNED_INT, NULL);
}

/**
\brief Updates the current position of the laser.

Uses the SFML clock to set the position of the laser, then uses the
LoadDataToGraphicsCard() method to transfer the data to the graphics
card.

\param now --- sf::Time object holding the current time.

*/

void Laser::UpdatePosition(sf::Time now)
{
    if (!isInPlay())
        return;

    float et = (now - StartTime).asSeconds();
    position = startposition + direction*laserSpeed*et;
    LoadDataToGraphicsCard();
}

/**
\brief Returns the position of the laser.

\return glm::vec2 type holding the coordinates of the laser.

*/

glm::vec2 Laser::getPosition()
{
    return position;
}

/**
\brief Gets the play state of the laser.

\return True if the laser is in play, false otherwise.

*/

GLboolean Laser::isInPlay()
{
    return InPlay;
}

/**
\brief Sets the play state of the laser.

\param b --- GLboolean for the new state.

*/

void Laser::setInPlay(GLboolean b)
{
    InPlay = b;
}

/**
\brief Sets the play state of the laser to true.

*/

void Laser::setInPlayOn()
{
    setInPlay(GL_TRUE);
}

/**
\brief Sets the play state of the laser to false.

*/

void Laser::setInPlayOff()
{
    setInPlay(GL_FALSE);
}
