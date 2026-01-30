#ifndef GRAPHICSENGINE_H_INCLUDED
#define GRAPHICSENGINE_H_INCLUDED

#ifdef __APPLE__
#include <OpenGL/gl3.h>
#include <OpenGL/glu.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

#include <SFML/Graphics.hpp>
#include <SFML/OpenGL.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>

#include <iostream>
#include <string>
#include <stdio.h>
#include <time.h>

#include "Laser.h"
#include "Asteroid.h"
#include "Blast.h"
#include "SpaceShip.h"
#include "TextRendererTTF.h"

#include "LoadShaders.h"
#include "ProgramDefines.h"
#include "SupportFunctions.h"

/**
\file GraphicsEngine.h
\brief Header file for GraphicsEngine.cpp

\author    Don Spickler
\version   1.1
\date      Written: 1/9/2016  <BR> Revised: 1/9/2016

*/

/**
\class GraphicsEngine

\brief The GraphicsEngine class is an extension of sf::RenderWindow which
handles all of the graphics rendering in the program.

*/

class GraphicsEngine : public sf::RenderWindow
{
private:
    int sscount;           ///< Screenshot count to be appended to the screenshot filename.
    int Score;             ///< Current score of the game.
    int soundVol;          ///< Volume of the sounds.
    GLint MinAsteroids;    ///< The minimum number of large asteroids in play.
    GLboolean PlayingGame; ///< True if a game is in progress.
    GLboolean GameOver;    ///< True if a game has ended.
    GLboolean SoundMuted;  ///< Mute for the sounds, true if the sound is muted.

    Asteroid Asteroids[MAX_ASTERIODS]; ///< Array of Asteroids
    Blast Blasts[MAX_BLASTS];          ///< Array of Blasts
    Laser Lasers[MAX_LASERS];          ///< Array of Lasers

    SpaceShip Ship;        ///< The ship
    sf::Clock LaserClock;  ///< Clock tracking the amount of time between laser fires.
    sf::Clock ShieldClock; ///< Clock tracking the amount of time between ship hits.
    sf::Clock GameClock;   ///< Clock tracking the amount of time the game is in progress.

    sf::Sound LaserSound;          ///< Laser sound to be played.
    sf::Sound BoomSound;           ///< Blast sound to be played.
    sf::SoundBuffer LaserBuffer;   ///< Sound buffer memory holding the laser sound wav file data.
    sf::SoundBuffer BoomBuffer;    ///< Sound buffer memory holding the boom sound wav file data.

    TextRendererTTF ttftr;   ///< TextRendererTTF object for graphical text display.
    TextRendererTTF ttftr2;  ///< TextRendererTTF object for graphical text display.

    GLuint projLoc;           ///< Location of the projection matrix in the shader program.
    GLfloat ScreenBounds[4];  ///< Bounds of the screen.
    GLuint program;           ///< Shader program ID

public:
    GraphicsEngine(std::string title = "OpenGL Window", GLint MajorVer = 3, GLint MinorVer = 3,
                   int width = 600, int height = 600);
    ~GraphicsEngine();

    void display();
    void changeMode();
    void screenshot();
    void resize();
    void setSize(unsigned int, unsigned int);
    void printOpenGLErrors();
    void setProjectionMatrix();
    SpaceShip* getShip();
    void UpdateGame();
    void FireLaser();
    sf::Time getGameTime();
    void AddAsteroid(GLfloat x = 0, GLfloat y = 0, GLfloat sz = 8, GLboolean fromHit = GL_FALSE);
    void AddBlast(glm::vec2 p, GLfloat sz);
    void addToVolume(int a);
    GLboolean gameInProgress();
    void StartNewGame();
    void toggleMute();
};

#endif // GRAPHICSENGINE_H_INCLUDED
