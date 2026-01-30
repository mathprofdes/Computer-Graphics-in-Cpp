#include "SpaceShip.h"

/**
\file SpaceShip.cpp
\brief Class for data storage and manipulation of a simple spaceship object similar to
the one used in the original Asteroids game.

\author    Don Spickler
\version   1.1
\date      Written: 2/17/2016  <BR> Revised: 2/20/2016

*/

/**
\brief Constructor

\param cx --- X position of the center.

\param cx --- Y position of the center.

\param r --- Radius of the polygon.

\param s --- The number of sides of the polygon.

Creates a SpaceShip object, loads the attributes, generates the needed buffers
and IDs, and finally calls the function that loads the object data up to the
graphics card.

*/

SpaceShip::SpaceShip(GLfloat cx, GLfloat cy, GLfloat r, GLint s)
{
    radius = r;
    sides = s;
    rotation = 0;
    position = glm::vec2(cx, cy);
    color[0] = 0;
    color[1] = 1;
    color[2] = 0;

    LastMoveTime = sf::Time::Zero;
    ShieldStrength = 100;

    shipcolor[0] = 1;
    shipcolor[1] = 0;
    shipcolor[2] = 0;

    shipcolor[3] = 0;
    shipcolor[4] = 0;
    shipcolor[5] = 1;

    shipcolor[6] = 0;
    shipcolor[7] = 1;
    shipcolor[8] = 1;

    shipcolor[9] = 0;
    shipcolor[10] = 0;
    shipcolor[11] = 1;

    glGenVertexArrays(1, &ShipVAO);
    glGenBuffers(1, &VertexBuffer);
    glGenBuffers(1, &ColorBuffer);
    glGenBuffers(1, &ShieldEBO);
    glGenBuffers(1, &ShipEBO);

    LoadDataToGraphicsCard();
}

/**
\brief Destructor

Clears the graphics memory used for the ship.

*/

SpaceShip::~SpaceShip()
{
    glBindVertexArray(ShipVAO);
    glDeleteBuffers(1, &VertexBuffer);
    glDeleteBuffers(1, &ColorBuffer);
    glDeleteBuffers(1, &ShieldEBO);
    glDeleteBuffers(1, &ShipEBO);
}

/**
\brief Resets the ship clock, used in the process of starting a new game.

*/

void SpaceShip::ResetShipClock()
{
    LastMoveTime = sf::Time::Zero;
}

/**
\brief Loads the vertex and color data for just the shields up to
the graphics card.

*/

void SpaceShip::LoadShieldDataToGraphicsCard()
{
    GLfloat vertices[2*sides];

    for (int s = 0; s < sides; s++)
    {
        vertices[2*s] = position.x + radius*cos((GLfloat)s/sides*(2*PI));
        vertices[2*s+1] = position.y + radius*sin((GLfloat)s/sides*(2*PI));
    }

    GLfloat vertexColors[3*sides];
    for (int s = 0; s < sides; s++)
        for (int i = 0; i < 3; i++)
            vertexColors[3*s+i] = color[i];

    glBindVertexArray(ShipVAO);
    glBindBuffer(GL_ARRAY_BUFFER, VertexBuffer);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glVertexAttribPointer(vPosition, 2, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

    glBindBuffer(GL_ARRAY_BUFFER, ColorBuffer);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertexColors), vertexColors);
    glVertexAttribPointer(vColor, 3, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));
}

/**
\brief Loads the vertex and color data for just the ship up to
the graphics card.

*/

void SpaceShip::LoadShipDataToGraphicsCard()
{
    GLfloat radiusReduction = 0.95;
    GLfloat vertices[8];

    vertices[0] = position.x - 0.25*radiusReduction*radius*cos(rotation*deg);
    vertices[1] = position.y - 0.25*radiusReduction*radius*sin(rotation*deg);
    vertices[2] = position.x + radiusReduction*radius*cos(3*PI/4 + rotation*deg);
    vertices[3] = position.y + radiusReduction*radius*sin(3*PI/4 + rotation*deg);
    vertices[4] = position.x + radiusReduction*radius*cos(rotation*deg);
    vertices[5] = position.y + radiusReduction*radius*sin(rotation*deg);;
    vertices[6] = position.x + radiusReduction*radius*cos(-3*PI/4 + rotation*deg);
    vertices[7] = position.y + radiusReduction*radius*sin(-3*PI/4 + rotation*deg);

    GLfloat vertexColors[12];
    for (int i = 0; i < 12; i++)
        vertexColors[i] = shipcolor[i];

    glBindVertexArray(ShipVAO);
    glBindBuffer(GL_ARRAY_BUFFER, VertexBuffer);
    glBufferSubData(GL_ARRAY_BUFFER, 2*sides*sizeof(GLfloat), sizeof(vertices), vertices);
    glVertexAttribPointer(vPosition, 2, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

    glBindBuffer(GL_ARRAY_BUFFER, ColorBuffer);
    glBufferSubData(GL_ARRAY_BUFFER, 3*sides*sizeof(GLfloat), sizeof(vertexColors), vertexColors);
    glVertexAttribPointer(vColor, 3, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));
}

/**
\brief Loads indices arrays for the ship and shields to the graphics card,
allocates memory for the vertex and color data for the ship and shields, and
calls LoadShipDataToGraphicsCard() and LoadShieldDataToGraphicsCard() to
load the ship and shield data.

*/

void SpaceShip::LoadDataToGraphicsCard()
{
    vPosition = 0;
    vColor = 1;

    GLuint indices[sides];
    for (int i = 0; i < sides; i++)
        indices[i] = i;

    GLuint shipindices[6];
    shipindices[0] = sides;
    shipindices[1] = sides+1;
    shipindices[2] = sides+2;
    shipindices[3] = sides;
    shipindices[4] = sides+2;
    shipindices[5] = sides+3;

    // Bind (turn on) a vertex array.
    glBindVertexArray(ShipVAO);

    // Load the indexing arrays on the graphics card.
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ShieldEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ShipEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(shipindices), shipindices, GL_STATIC_DRAW);

    // Bind (turn on) the vertex buffer (storage location).
    glBindBuffer(GL_ARRAY_BUFFER, VertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, (2*(sides+4))*sizeof(GLfloat), NULL, GL_DYNAMIC_DRAW);

    // Bind (turn on) the color buffer (storage location).
    glBindBuffer(GL_ARRAY_BUFFER, ColorBuffer);
    glBufferData(GL_ARRAY_BUFFER, (3*(sides+4))*sizeof(GLfloat), NULL, GL_DYNAMIC_DRAW);

    // Load data
    LoadShipDataToGraphicsCard();
    LoadShieldDataToGraphicsCard();

    // Set position indexes for shader streams.
    glEnableVertexAttribArray(vPosition);
    glEnableVertexAttribArray(vColor);
}

/**
\brief Resets the radius of the shields.

\param r --- The radius of the shield.

*/

void SpaceShip::setRadius(GLfloat r)
{
    radius = r;
    LoadDataToGraphicsCard();
}

/**
\brief Resets the number of sides of the shield.

\param r --- The number of sides of the shield.

*/

void SpaceShip::setSides(GLint s)
{
    sides = s;
    LoadDataToGraphicsCard();
}

/**
\brief Changes the color of the shields.

\param r --- Red intensity for the shields.

\param g --- Green intensity for the shields.

\param b --- Blue intensity for the shields.

Resets the color of the shields to the new (r, g, b) value and calls the data loading method.

*/

void SpaceShip::setColor(GLfloat r, GLfloat g,GLfloat b)
{
    color[0] = r;
    color[1] = g;
    color[2] = b;

    LoadDataToGraphicsCard();
}

/**
\brief Returns the radius of the shields.

*/

GLfloat SpaceShip::getRadius()
{
    return radius;
}

/**
\brief Returns the number of sides of the shields.

*/

GLint SpaceShip::getSides()
{
    return sides;
}

/**
\brief Updates the amount of rotation of the ship.

\param t --- Current time, used to restrict movement that is too fast.

\param r --- Amount of rotation to add to the current ship's rotation.

*/

void SpaceShip::addRotation(sf::Time t, GLfloat r)
{
    if ((t - LastMoveTime).asSeconds() < 0.01)
        return;

    rotation += r;
    LoadShipDataToGraphicsCard();
    LastMoveTime = t;
}

/**
\brief Returns the current rotation of the ship.

\return The current rotation of the ship.

*/

GLfloat SpaceShip::getRotation()
{
    return rotation;
}


/**
\brief Returns the current position of the ship.

\return The current position of the ship.

*/

glm::vec2 SpaceShip::getPosition()
{
    return position;
}

/**
\brief Sets the current position of the ship.

\param p --- The new position of the ship.

*/

void SpaceShip::setPosition(glm::vec2 p)
{
    position = p;
}


/**
\brief Returns the current shield strength of the ship.

\return The current shield strength of the ship.

*/

GLfloat SpaceShip::getShieldStrength()
{
    return ShieldStrength;
}

/**
\brief Sets the current shield strength of the ship.

\param st --- The new shield strength of the ship.

*/

void SpaceShip::setShieldStrength(GLfloat st)
{
    ShieldStrength = st;
    setShieldColorFromStrength();
}

/**
\brief Adds to the current shield strength of the ship.

\param st --- The amount of shield strength to add.

*/

void SpaceShip::addToShieldStrength(GLfloat st)
{
    ShieldStrength += st;
    setShieldColorFromStrength();
}

/**
\brief Sets the color of the shield depending on the current value of the
shield strength.

*/

void SpaceShip::setShieldColorFromStrength()
{
    if (ShieldStrength > 30)
        setColor(0, 1, 0);
    else if (ShieldStrength > 10)
        setColor(1, 1, 0);
    else if (ShieldStrength > 0)
        setColor(1, 0, 0);
    else
        setColor(0, 0, 0);
}

/**
\brief Draws the ship to the OpenGL window.

*/

void SpaceShip::draw()
{
    glBindVertexArray(ShipVAO);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ShieldEBO);
    glDrawElements(GL_LINE_LOOP, sides, GL_UNSIGNED_INT, NULL);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ShipEBO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, NULL);
}
