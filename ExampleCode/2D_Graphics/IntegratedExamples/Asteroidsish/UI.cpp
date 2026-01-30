#include "UI.h"

/**
\file UI.cpp
\brief User interface processor for the program.

\author    Don Spickler
\version   1.2
\date      1/13/2018

*/

/**
\brief Constructor

\param graph --- Pointer to the GraphicsEngine that this interface processor is attached.

Simply stores the pointer of the GraphicsEngine.

*/

UI::UI(GraphicsEngine* graph)
{
    ge = graph;
}


/**
\brief Destructor

No implementation needed at this point.

*/

UI::~UI() {}

/**
\brief The method handles the SFML event processing and calls the keyboard state processor
method.

This method processes all events in the current SFML event queue and calls the
corresponding processing method.  At the end it calls the keyboard state processor
method, outside the event loop.

*/

void UI::processEvents()
{
    // Process user events
    sf::Event event;
    while (ge->pollEvent(event))
    {
        // Escape Key Pressed: exit --- REMOVE FOR RELEASE
        if  (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
            ge->close();

        // Close Window: exit
        if (event.type == sf::Event::Closed)
            ge->close();

        // Key is pressed.
        if (event.type == sf::Event::KeyPressed)
            keyPressed(event.key);

        // Window is resized.
        if (event.type == sf::Event::Resized)
            ge->resize();
    }

    // Process the state of the keyboard outside of event firing,
    keyboardStateProcessing();

}

/**
\brief The function handles the keyboard input events from the user.

\param keyevent --- The SFML key code for the key pressed.

\remark

If no modifier keys are pressed:

- S: Starts a new game.
- M: Toggles the mute of sound.
- F3: Decreases the volume of the sounds.
- F4: Increases the volume of the sounds.
- F10: Saves a screen shot of the graphics window to a png file.

*/

void UI::keyPressed(sf::Event::KeyEvent keyevent)
{
    switch (keyevent.code)
    {
    // S Starts a new game.
    case sf::Keyboard::S:
        ge->StartNewGame();
        break;

    // M Mutes the sounds
    case sf::Keyboard::M:
        ge->toggleMute();
        break;

    // F3 Decrease Volume
    case sf::Keyboard::F3:
        ge->addToVolume(-1);
        break;

    // F4 Increase Volume
    case sf::Keyboard::F4:
        ge->addToVolume(1);
        break;

    // F10 takes a screenshot (JPG).
    case sf::Keyboard::F10:
        ge->screenshot();
        break;

    default:
        break;
    }
}

/**
\brief The method processes the keyboard state.

\remark

- Left: Rotates the ship to counterclockwise.
- Right: Rotates the ship to clockwise.
- Space: Fires the laser.

*/

void UI::keyboardStateProcessing()
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
    {
        ge->getShip()->addRotation(ge->getGameTime(), 2);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
    {
        ge->getShip()->addRotation(ge->getGameTime(), -2);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
    {
        ge->FireLaser();
    }
}
