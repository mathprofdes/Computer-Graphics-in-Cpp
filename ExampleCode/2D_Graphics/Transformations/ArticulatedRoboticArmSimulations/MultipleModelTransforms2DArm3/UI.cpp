#include "UI.h"

/**
\file UI.cpp
\brief User interface processor for the program.

\author    Don Spickler
\version   1.2
\date      1/7/2018

*/

/**
\brief Constructor

\param graph --- Pointer to the GraphicsEngine that this interface processor is
attached.

Simply stores the pointer of the GraphicsEngine.

*/

UI::UI(GraphicsEngine *graph) { ge = graph; }

/**
\brief Destructor

No implementation needed at this point.

*/

UI::~UI() {}

/**
\brief The method handles the SFML event processing.

This method processes all events in the current SFML event queue and calls
the corresponding processing method.

*/

void UI::processEvents() {
  // Process user events
  sf::Event event;
  while (ge->pollEvent(event)) {
    // Close Window or Escape Key Pressed: exit
    if (event.type == sf::Event::Closed ||
        (event.type == sf::Event::KeyPressed &&
         event.key.code == sf::Keyboard::Escape))
      ge->close();

    // Key is pressed.
    if (event.type == sf::Event::KeyPressed)
      keyPressed(event.key);

    // Window is resized.
    if (event.type == sf::Event::Resized)
      ge->resize();
  }

  keyboardStateProcessing();
}

/**
\brief The function handles the keyboard input from the user.

\param keyevent --- The SFML key event.

\remark

- M: Toggles between fill mode and line mode to draw the triangles.
- R: Resets the window size to 700 X 500.
- A: Resets the window size to 600 X 600.
- F10: Saves a screen shot of the graphics window to a png file.

*/

void UI::keyPressed(sf::Event::KeyEvent keyevent) {
  switch (keyevent.code) {
  // F10 takes a screenshot saves as JPG.
  case sf::Keyboard::F10:
    ge->screenshot();
    break;

  // If the M key is pressed toggle the display mode between Fill and Line.
  case sf::Keyboard::M:
    ge->changeMode();
    break;

  case sf::Keyboard::V:
    ge->toggleVerticalSync();
    break;

  // Resets the window to (700, 500)
  case sf::Keyboard::R:
    ge->setSize(700, 500);
    break;

  // Sets the window to (600, 600)
  case sf::Keyboard::A:
    ge->setSize(600, 600);
    break;

  default:
    break;
  }
}

/**
\brief The method processes the keyboard state.

\remark

If 1, 2, or 3 is pressed it will do the following to that arm segment:

- Left: Increases the arm rotation by 1 degree.
- Right:  Decreases the arm rotation by 1 degree.
- Up:  Increases the arm length.
- Down:  Decreases the arm length.

*/

void UI::keyboardStateProcessing() {
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
      ge->addRotations(0, 1);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
      ge->addRotations(0, -1);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
      ge->addScales(0, 0.01);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
      ge->addScales(0, -0.01);
    }
  }

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
      ge->addRotations(1, 1);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
      ge->addRotations(1, -1);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
      ge->addScales(1, 0.01);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
      ge->addScales(1, -0.01);
    }
  }

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
      ge->addRotations(2, 1);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
      ge->addRotations(2, -1);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
      ge->addScales(2, 0.01);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
      ge->addScales(2, -0.01);
    }
  }
}
