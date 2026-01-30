#include "UI.h"

/**
\file UI.cpp
\brief User interface processor for the program.

\author    Don Spickler
\version   1.2
\date      1/4/2018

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

\param key --- The SFML key event.

\remark

- M: Toggles between fill mode and line mode to draw the triangles.
- R: Resets the window size to 700 X 500.
- A: Resets the window size to 600 X 600.
- F5: Resets the box center to (0, 0).
- F6: Resets the circle center to (0, 0).
- F10: Saves a screen shot of the graphics window to a png file.

*/

void UI::keyPressed(sf::Event::KeyEvent keyevent) {
  int key = keyevent.code;

  switch (key) {
  // F5 Resets the box center to (0, 0)
  case sf::Keyboard::F5:
    ge->getBox()->setCenter(0, 0);
    break;

  // F6 Resets the circle center to (0, 0)
  case sf::Keyboard::F6:
    ge->getPolygon()->setCenter(0, 0);
    break;

  // F10 takes a screenshot saves as png.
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

If the B key is pressed:

- Left: Moves the box to the left.
- Right: Moves the box to the right.
- Up: Moves the box up.
- Down: Moves the box down.

If the C key is pressed:

- Left: Moves the circle to the left.
- Right: Moves the circle to the right.
- Up: Moves the circle up.
- Down: Moves the circle down.

*/

void UI::keyboardStateProcessing() {
  GLfloat Center[2];

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::B)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
      ge->getBox()->getCenter(Center);
      ge->getBox()->setCenter(Center[0] - 0.01, Center[1]);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
      ge->getBox()->getCenter(Center);
      ge->getBox()->setCenter(Center[0] + 0.01, Center[1]);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
      ge->getBox()->getCenter(Center);
      ge->getBox()->setCenter(Center[0], Center[1] + 0.01);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
      ge->getBox()->getCenter(Center);
      ge->getBox()->setCenter(Center[0], Center[1] - 0.01);
    }
  }

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::C)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
      ge->getPolygon()->getCenter(Center);
      ge->getPolygon()->setCenter(Center[0] - 0.01, Center[1]);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
      ge->getPolygon()->getCenter(Center);
      ge->getPolygon()->setCenter(Center[0] + 0.01, Center[1]);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
      ge->getPolygon()->getCenter(Center);
      ge->getPolygon()->setCenter(Center[0], Center[1] + 0.01);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
      ge->getPolygon()->getCenter(Center);
      ge->getPolygon()->setCenter(Center[0], Center[1] - 0.01);
    }
  }
}
