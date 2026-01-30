#include "UI.h"

/**
\file UI.cpp
\brief User interface processor for the program.

\author    Don Spickler
\version   1.3
\date      1/5/2018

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
- Right Arrow: Increase point size by 1 * granularity.
- Left Arrow: Decrease point size by 1 * granularity.
- Up Arrow: Increase line width by 1 * granularity.
- Down Arrow: Decrease line width by 1 * granularity.
- F1: Sets the point set to set 1.
- F2: Sets the point set to set 2.
- F10: Saves a screen shot of the graphics window to a png file.
- 1: Set Plot Style to Point
- 2: Set Plot Style to Line
- 3: Set Plot Style to Line Strip
- 4: Set Plot Style to Line Loop
- 5: Set Plot Style to Triangles
- 6: Set Plot Style to Triangle Strip
- 7: Set Plot Style to Triangle Fan
- 0: Set Plot Style to Default, Triangles

*/

void UI::keyPressed(sf::Event::KeyEvent keyevent) {
  int key = keyevent.code;

  switch (key) {
  // F1 use point set 1
  case sf::Keyboard::F1:
    ge->setPointSet(1);
    break;

  // F2 use point set 2
  case sf::Keyboard::F2:
    ge->setPointSet(2);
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

  // Print information on point and line sizes.
  case sf::Keyboard::I:
    ge->printInformation();
    break;

  // Set Plot Style to Point
  case sf::Keyboard::Num1:
    ge->setPlotStyle(1);
    break;

  // Set Plot Style to Line
  case sf::Keyboard::Num2:
    ge->setPlotStyle(2);
    break;

  // Set Plot Style to Line Strip
  case sf::Keyboard::Num3:
    ge->setPlotStyle(3);
    break;

  // Set Plot Style to Line Loop
  case sf::Keyboard::Num4:
    ge->setPlotStyle(4);
    break;

  // Set Plot Style to Triangles
  case sf::Keyboard::Num5:
    ge->setPlotStyle(5);
    break;

  // Set Plot Style to Triangle Strip
  case sf::Keyboard::Num6:
    ge->setPlotStyle(6);
    break;

  // Set Plot Style to Triangle Fan
  case sf::Keyboard::Num7:
    ge->setPlotStyle(7);
    break;

  // Set Plot Style to Default, Triangles
  case sf::Keyboard::Num0:
    ge->setPlotStyle(0);
    break;

  // Increase Point Size by 1 * granularity
  case sf::Keyboard::Right:
    ge->adjustPointSize(1);
    break;

  // Decrease Point Size by 1 * granularity
  case sf::Keyboard::Left:
    ge->adjustPointSize(-1);
    break;

  // Increase Line Width by 1 * granularity
  case sf::Keyboard::Up:
    ge->adjustLineWidth(1);
    break;

  // Decrease Line Width by 1 * granularity
  case sf::Keyboard::Down:
    ge->adjustLineWidth(-1);
    break;

  default:
    break;
  }
}
