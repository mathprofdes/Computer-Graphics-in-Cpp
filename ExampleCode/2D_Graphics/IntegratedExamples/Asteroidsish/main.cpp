#ifdef __APPLE__
    #include <OpenGL/gl3.h>
#else
    #include <GL/glew.h>
#endif // __APPLE__

#include <SFML/Graphics.hpp>
#include <SFML/OpenGL.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <string>

#include "GraphicsEngine.h"
#include "UI.h"
#include "ProgramDefines.h"

/**
\mainpage Asteroids-ish

\tableofcontents

\section intro Introduction

\subsection history Original Asteroids Game

<IMG SRC="OutputImages/AsteroidsVG.jpg" class=ImageRightNB>
Asteroids is an arcade space shooter released in November 1979 by Atari, Inc.
and designed by Lyle Rains, Ed Logg, and Dominic Walsh. The player controls a
spaceship in an asteroid field which is periodically traversed by flying saucers.
The object of the game is to shoot and destroy asteroids and saucers while not
colliding with either or being hit by the saucers' counter-fire. The game becomes
harder as the number of asteroids increases.

Asteroids was one of the first major hits of the golden age of arcade games. The
game sold over 70,000 arcade cabinets and proved both popular with players and
influential with developers. It has since been ported to multiple platforms.
Asteroids was widely imitated and directly influenced two popular and often cloned
arcade games, Defender[2] and Gravitar, as well as many other video games.

Asteroids was conceived during a meeting between Logg and Rains and used hardware
developed by Howard Delman previously used for Lunar Lander. Based on an unfinished
game titled Cosmos and inspired by Spacewar! and Computer Space, both early
shoot 'em up video games, Asteroids' physics model and control scheme were
derived by Logg from these earlier games and refined through trial and error.
The game is rendered on a vector display in a two-dimensional view that wraps
around in both screen axes.

\subsection thisGame The Asteroids-ish Game

This game is really an example for computer graphics on how to put several of
the ideas together from 2-D graphics, specifically, a little about shaders,
SFML user interface processing, game play, and linking game animation and
process to the system clock.  Apart from a programming example, it is an alteration
of the 1979 Atari game of Asteroids.

<IMG SRC="OutputImages/ScreenShot1.jpg" class=ImageRightNB WIDTH=300>
When the game starts, you will see the title screen, simply press S to start
a game. Once the game has been started you will see the ship in the center of the
screen, a timer in the upper left, the score in the lower left and your shield
strength in the lower right.

\subsubsection thisGameDifferences Differences

The original Asteroids game and this one have several distinct differences.
The original game had a ship that could move around the screen, ours stays
fixed in the center.  The original game gave the player three lives with
additional lives depending on accumulated score.  Ours given only one life
but has a ship with shields. The original game also included flying saucers,
we do not incorporate these. The original game had distinct levels, once
all asteroids have been cleared the game went to the next level with more
asteroids and saucers.  This game continuously refreshes the influx of
asteroids and has more of a continuous scale of difficulty.  As the game
proceeds more larger asteroids are brought into play and their speeds,
although set randomly, increase in the allowable range of values, hence are
moving faster.  As with the original game, when a large asteroid is hit it
will break up into smaller asteroids, our game allows from two to four smaller
asteroids to be created on a laser hit with a larger asteroid, more than the
original.  In all, this game is significantly more challenging then the original.

\subsubsection thisGamePlay Game Play

When the game starts, large asteroids will begin to enter space from the
outer rim of the video area.  The space bar will fire the laser and the arrow
keys will rotate the ship.  When a large asteroid is hit the player will
gain 20 points and the asteroid will break into 2, 3, or 4 small asteroids,
chosen randomly.  If a small asteroid is hit by the laser the user will
gain 50 points and the asteroid will be destroyed.  If a small asteroid hits
the shields of the ship the asteroid will be destroyed but the shield strength
will be reduced by 10%.  If a large asteroid hits the shields of the ship the
asteroid will be destroyed, not spawning any smaller asteroids, and the shield
strength will be reduced by 15%.  If the shield strength drops below 0, the
game is over. If the shield strength is not at 100%, the strength will be
increased by 1% for every 5 seconds that the ship is not hit, hence giving
the player a little more life.  When the game is over, a final screen will
display the player's final score and give them the option to play another game.

\subsection options User Options

- S: Starts a new game.
- M: Toggles the mute of sound.
- F3: Decreases the volume of the sounds.
- F4: Increases the volume of the sounds.
- F10: Saves a screen shot of the graphics window to a png file.
- Left: Rotates the ship to counterclockwise.
- Right: Rotates the ship to clockwise.
- Space: Fires the laser.

\note  Your graphics card must also be able to support OpenGL version 3.3 to run this program.


---

\subsection copyright Copyright

\author    Don Spickler
\version   1.2
\date      1/13/2018
\copyright 2018


---

\subsection license License

GNU Public License

This software is provided as-is, without warranty of ANY KIND, either expressed or implied,
including but not limited to the implied warranties of merchant ability and/or fitness for a
particular purpose. The authors shall NOT be held liable for ANY damage to you, your computer,
or to anyone or anything else, that may result from its use, or misuse.
All trademarks and other registered names contained in this package are the property
of their respective owners.  USE OF THIS SOFTWARE INDICATES THAT YOU AGREE TO THE ABOVE CONDITIONS.

*/


/**
\file main.cpp
\brief Main driver for the program.

This is the main program driver that sets up the graphics engine and links it to
the user interface processor.

\author    Don Spickler
\version   1.2
\date      12/22/2017

*/


/**
\brief The Main function, program entry point.

\return Standard EXIT_SUCCESS return on successful run.

The main function, responsible for initializing OpenGL and setting up
the SFML interface for OpenGL.

*/

int main()
{
    //  Program setup variables.
    std::string programTitle = "Asteroids-ish";
    GLint MinMajor = 3;
    GLint MinMinor = 3;
    GLint WindowWidth = 700;
    GLint WindowHeight = 500;
    bool DisplayInfo = true;

    //  Other variables
    GLint major;
    GLint minor;
    sf::Clock clock;
    sf::Time time = clock.restart();
    long framecount = 0;

    // Try core context of 10.10 (too advanced) and see what card will resort to.
    // For setting up OpenGL, GLEW, and check versions.
    sf::RenderWindow window(sf::VideoMode(WindowWidth, WindowHeight), "OpenGL Setup", sf::Style::Default,
                            sf::ContextSettings(24, 8, 4, 10, 10, sf::ContextSettings::Core));

    window.setVisible(false);

#ifndef __APPLE__
    // Turn on GLEW for Windows and Linux.
    glewExperimental = true;
    if (glewInit())
    {
        std::cerr << "\nUnable to initialize GLEW ... exiting. \n";
        exit(EXIT_FAILURE);
    }
#endif // __APPLE__

    //  Get major and minor OpenGL version from graphics card.
    glGetIntegerv(GL_MAJOR_VERSION, &major);
    glGetIntegerv(GL_MINOR_VERSION, &minor);

    //  Check card version to minimum required version.
    bool versionOK = true;
    if (major < MinMajor)
        versionOK = false;
    else if (major == MinMajor && minor < MinMinor)
        versionOK = false;

    if (!versionOK)
    {
        std::cerr << "\nGraphics card OpenGL version is " << major << "." << minor << std::endl;
        std::cerr << "Program required OpenGL version is " << MinMajor << "." << MinMinor << std::endl;
        std::cerr << "Exiting\n";
        exit(EXIT_FAILURE);
    }

    //  Output OpenGL version to the console window.
    if (DisplayInfo)
    {
        std::cout << "\n";
        std::cout << "Version  = " << glGetString(GL_VERSION) << "\n";
        std::cout << "Major    = " << major << "\n";
        std::cout << "Minor    = " << minor << "\n";
        std::cout << "Vendor   = " << glGetString(GL_VENDOR) << "\n";
        std::cout << "Renderer = " << glGetString(GL_RENDERER) << "\n";
        std::cout << "\n";
    }
    //  Close setup window and context.
    window.close();

    //  Create graphics engine.
    GraphicsEngine ge(programTitle, major, minor, WindowWidth, WindowHeight);
    UI ui(&ge);

    // Start the Game/GUI loop
    while (ge.isOpen())
    {
        // Call the display function to do the OpenGL rendering.
        ge.display();

        // Process any events.
        ui.processEvents();

        //  Increment frame counts
        framecount++;

        //  Get Elapsed Time
        float timesec = clock.getElapsedTime().asSeconds();
        char titlebar[1000];

        //  If another second has elapsed, display the FPS and total FPS.
        if (timesec > 1.0)
        {
            float fps = framecount / timesec;
            sprintf(titlebar, "%s     FPS: %.2f", programTitle.c_str(), fps);
            ge.setTitle(titlebar);
            time = clock.restart();
            framecount = 0;
        }
    }

    return EXIT_SUCCESS;
}
