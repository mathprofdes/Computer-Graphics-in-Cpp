#include "UI.h"

/**
\file UI.cpp
\brief User interface processor for the program.

\author    Don Spickler
\version   1.1
\date      Written: 1/16/2016  <BR> Revised: 1/16/2016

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
}

/**
\brief The function handles the keyboard input from the user.

\param keyevent --- The SFML key event.

\remark

If neither of the control, shift, or alt keys are down:

- M: Toggles between fill mode and line mode to draw the triangles.
- R: Resets the window size to 700 X 500.
- A: Resets the window size to 600 X 600.
- Right Arrow: Moves the box a little to the right.
- Left Arrow: Moves the box a little to the left.
- Up Arrow: Moves the box a little up.
- Down Arrow: Moves the box a little down.
- F5: Resets the box center to (0, 0).
- F10: Saves a screen shot of the graphics window to a png file.

If the control key is down:

- Right Arrow: Increases the width of the box.
- Left Arrow: Decreases the width of the box.
- Up Arrow: Decreases the height of the box.
- Down Arrow: Increases the height of the box.
- R: Resets the size of the box.

If the alt key is down:

- Right Arrow: Increases the width and height of the box.
- Left Arrow: Decreases the width and height of the box.

*/

void UI::keyPressed(sf::Event::KeyEvent keyevent) {
  GLfloat BoxCenter[2];
  int key = keyevent.code;
  bool altdown = keyevent.alt;
  bool ctrldown = keyevent.control;
  bool shiftdown = keyevent.shift;
  float w, h;
  sf::Vector2i wp;

  if (ctrldown) {
    switch (key) {
    // Increase the width of the box.
    case sf::Keyboard::Right:
      w = ge->getBox()->getWidth();
      ge->getBox()->setWidth(w + 0.01);
      break;

    // Decrease the width of the box.
    case sf::Keyboard::Left:
      w = ge->getBox()->getWidth();
      ge->getBox()->setWidth(w - 0.01);
      break;

    // Decrease the height of the box.
    case sf::Keyboard::Up:
      h = ge->getBox()->getHeight();
      ge->getBox()->setHeight(h - 0.01);
      break;

    // Increase the height of the box.
    case sf::Keyboard::Down:
      h = ge->getBox()->getHeight();
      ge->getBox()->setHeight(h + 0.01);
      break;

    // Resets the box size.
    case sf::Keyboard::R:
      ge->getBox()->setWidth(1);
      ge->getBox()->setHeight(1);
      break;

    default:
      break;
    }
  } else if (altdown) {
    switch (key) {
    // Move window right.
    case sf::Keyboard::Right:
      w = ge->getBox()->getWidth();
      ge->getBox()->setWidth(w + 0.01);
      h = ge->getBox()->getHeight();
      ge->getBox()->setHeight(h + 0.01);
      break;

    // Move window left.
    case sf::Keyboard::Left:
      w = ge->getBox()->getWidth();
      ge->getBox()->setWidth(w - 0.01);
      h = ge->getBox()->getHeight();
      ge->getBox()->setHeight(h - 0.01);
      break;

    default:
      break;
    }
  } else if (shiftdown) {
    // Do nothing
  } else // No modifiers
  {
    switch (key) {
    // F5 Resets the box center to (0, 0)
    case sf::Keyboard::F5:
      ge->getBox()->setCenter(0, 0);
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

    // Move the box a little to the right.
    case sf::Keyboard::Right:
      ge->getBox()->getCenter(BoxCenter);
      ge->getBox()->setCenter(BoxCenter[0] + 0.01, BoxCenter[1]);
      break;

    // Move the box a little to the left.
    case sf::Keyboard::Left:
      ge->getBox()->getCenter(BoxCenter);
      ge->getBox()->setCenter(BoxCenter[0] - 0.01, BoxCenter[1]);
      break;

    // Move the box a little up.
    case sf::Keyboard::Up:
      ge->getBox()->getCenter(BoxCenter);
      ge->getBox()->setCenter(BoxCenter[0], BoxCenter[1] + 0.01);
      break;

    // Move the box a little down.
    case sf::Keyboard::Down:
      ge->getBox()->getCenter(BoxCenter);
      ge->getBox()->setCenter(BoxCenter[0], BoxCenter[1] - 0.01);
      break;

    default:
      break;
    }
  }
}
