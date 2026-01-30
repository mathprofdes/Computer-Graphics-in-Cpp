#include "UI.h"

/**
\file UI.cpp
\brief User interface processor for the program.

\author    Don Spickler
\version   1.1
\date      Written: 1/30/2016  <BR> Revised: 1/30/2016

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

\param key --- The SFML key event.

\remark

- M: Toggles between fill mode and line mode to draw the triangles.
- R: Resets the window size to 700 X 500.
- A: Resets the window size to 600 X 600.
- F10: Saves a screen shot of the graphics window to a png file.
- 1-7: Sets the circle to different colors.

*/

void UI::keyPressed(sf::Event::KeyEvent keyevent) {
  int key = keyevent.code;

  switch (key) {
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

  case sf::Keyboard::Num1:
    ge->SetCircleColor(1, 0, 0, 1);
    break;

  case sf::Keyboard::Num2:
    ge->SetCircleColor(0, 1, 0, 1);
    break;

  case sf::Keyboard::Num3:
    ge->SetCircleColor(0, 0, 1, 1);
    break;

  case sf::Keyboard::Num4:
    ge->SetCircleColor(1, 1, 0, 1);
    break;

  case sf::Keyboard::Num5:
    ge->SetCircleColor(1, 0, 1, 1);
    break;

  case sf::Keyboard::Num6:
    ge->SetCircleColor(0, 1, 1, 1);
    break;

  case sf::Keyboard::Num7:
    ge->SetCircleColor(1, 1, 1, 1);
    break;

  default:
    break;
  }
}
