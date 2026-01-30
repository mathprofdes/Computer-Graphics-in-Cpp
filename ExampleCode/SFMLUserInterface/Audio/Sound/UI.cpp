#include "UI.h"

/**
\file UI.cpp
\brief User interface processor for the program.

\author    Don Spickler
\version   1.2
\date      12/28/2017

*/

/**
\brief Constructor

\param graph --- Pointer to the GraphicsEngine that this interface processor is
attached.

Simply stores the pointer of the GraphicsEngine.

*/

UI::UI(GraphicsEngine *graph) {
  ge = graph;

  bool loaded = buffer.loadFromFile("Ding.wav");
  if (!loaded)
    std::cout << "Ding.wav not loaded." << std::endl;

  ding.setBuffer(buffer);
  ding.setVolume(100);
}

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
- D: Plays a Ding sound.
- Right Arrow: Moves the box a little to the right.
- Left Arrow: Moves the box a little to the left.
- Up Arrow: Moves the box a little up.
- Down Arrow: Moves the box a little down.
- F5: Resets the box center to (0, 0).
- F10: Saves a screen shot of the graphics window to a png file.

*/

void UI::keyPressed(sf::Event::KeyEvent keyevent) {
  GLfloat BoxCenter[2];
  int key = keyevent.code;

  switch (key) {
  // F5 Resets the box center to (0, 0)
  case sf::Keyboard::F5:
    ge->getBox()->setCenter(0, 0);
    break;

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

  // Play the ding sound.
  case sf::Keyboard::D:
    ding.play();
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
