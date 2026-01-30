#include "UI.h"

/**
    \file UI.cpp
    \brief User interface processor for the program.

    \author    Don Spickler
    \version   1.2
    \date      4/7/2019

*/

/**
    \brief Constructor

    \param graph --- Pointer to the GraphicsEngine that this interface processor
   is attached.

    Simply stores the pointer of the GraphicsEngine.

*/

UI::UI(GraphicsEngine *graph) {
  ge = graph;
  mouseDown = false;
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
    bool altdown = sf::Keyboard::isKeyPressed(sf::Keyboard::LAlt) ||
                   sf::Keyboard::isKeyPressed(sf::Keyboard::RAlt);

    // Close Window or Escape Key Pressed: exit
    if (event.type == sf::Event::Closed ||
        (event.type == sf::Event::KeyPressed &&
         event.key.code == sf::Keyboard::Escape && altdown))
      ge->close();

    // Key is pressed.
    if (event.type == sf::Event::KeyPressed)
      keyPressed(event.key);

    // Window is resized.
    if (event.type == sf::Event::Resized)
      ge->resize();

    if (event.type == sf::Event::MouseMoved)
      processMouseMoved(event.mouseMove);

    if (event.type == sf::Event::MouseButtonPressed)
      processMouseButtonPressed(event.mouseButton);

    if (event.type == sf::Event::MouseButtonReleased)
      processMouseButtonReleased(event.mouseButton);

    if (event.type == sf::Event::MouseWheelMoved)
      processMouseWheelMoved(event.mouseWheel);
  }

  keyboardStateProcessing();
}

/**
    \brief The function handles the keyboard input from the user.

    \param keyevent --- The SFML key event.

    \remark

    - D: Toggles the precision between single and double.
    - S: Toggles the smooth graphing.
    - F10: Saves a screen shot of the graphics window to a png file.
    - F11: Saves a screen shot of the graphics window to a jpg file.
    - Ctrl+F12: Resets the fractal to the starting fractal.
    - I Key is Down: Iteration mode
        - 0: Sets bailout iteration to 50.
        - 1: Sets bailout iteration to 100.
        - 2: Sets bailout iteration to 250.
        - 3: Sets bailout iteration to 500.
        - 4: Sets bailout iteration to 1000.
        - 5: Sets bailout iteration to 2500.
        - 6: Sets bailout iteration to 5000.
        - 7: Sets bailout iteration to 7500.
        - 8: Sets bailout iteration to 10000.
        - 9: Sets bailout iteration to 20000.
    - B Key is Down: Boarder mode
        - 0: Sets border percentage to 0%.
        - 1: Sets border percentage to 10%.
        - 2: Sets border percentage to 20%.
        - 3: Sets border percentage to 30%.
        - 4: Sets border percentage to 40%.
        - 5: Sets border percentage to 50%.
        - 6: Sets border percentage to 60%.
        - 7: Sets border percentage to 70%.
        - 8: Sets border percentage to 80%.
        - 9: Sets border percentage to 90%.
    - E Key is Down: Exponent mode, the exponent for z^n+c.
        - 0: Sets exponent to 10.
        - 1: Sets exponent to 2.
        - 2: Sets exponent to 2.
        - 3: Sets exponent to 3.
        - 4: Sets exponent to 4.
        - 5: Sets exponent to 5.
        - 6: Sets exponent to 6.
        - 7: Sets exponent to 7.
        - 8: Sets exponent to 8.
        - 9: Sets exponent to 9.
    - O Key is Down: Iteration Offset mode
        - 0: Sets the offset to 0.
        - 1: Sets the offset to 10.
        - 2: Sets the offset to 20.
        - 3: Sets the offset to 30.
        - 4: Sets the offset to 40.
        - 5: Sets the offset to 50.
        - 6: Sets the offset to 60.
        - 7: Sets the offset to 70.
        - 8: Sets the offset to 80.
        - 9: Sets the offset to 90.
    - R Key is Down: Color palette scaling mode
        - 1: Sets the palette scale to 0.1.
        - 2: Sets the palette scale to 0.25.
        - 3: Sets the palette scale to 0.5.
        - 4: Sets the palette scale to 0.75.
        - 5: Sets the palette scale to 1.
        - 6: Sets the palette scale to 2.5.
        - 7: Sets the palette scale to 5.
        - 8: Sets the palette scale to 10.
        - 9: Sets the palette scale to 25.
    - T Key is Down: Color palette selection mode
        - 1: Sets the palette to a single color fade in and fade out.  The color
   can be altered by the user using the keyboard interface.
        - 2: Sets the palette to alternating color to black and the color is
   faded in and out in the sequence.  The color can be altered by the user using
   the keyboard interface.
        - 3: Sets the palette to a repeating ROYGBIV scheme.
        - 4: Sets the palette to a repeating RGB scheme.
        - 5: Sets the palette to a repeating KROYGBIV scheme with K = black.
        - 6: Sets the palette to a repeating RGB scheme with K = black.
        - 7: Sets the palette to a repeating KRKGKBKW scheme with K = black and
   W = white.
        - 8: Sets the palette to a repeating KRYGCBPW scheme.
        - 9: Sets the palette to a repeating 10 random color scheme.
        - 0: Sets the palette to a repeating random color scheme with between 5
   and 25 colors.

*/

void UI::keyPressed(sf::Event::KeyEvent keyevent) {
  switch (keyevent.code) {
  // F10 takes a screenshot saves as JPG.
  case sf::Keyboard::F10:
    ge->screenshot("png");
    break;

  case sf::Keyboard::F11:
    ge->screenshot("jpg");
    break;

  case sf::Keyboard::F12:
    if (keyevent.control)
      ge->resetFractal();
    break;

  case sf::Keyboard::D:
    ge->togglePrecision();
    break;

  case sf::Keyboard::V:
    ge->toggleVerticalSync();
    break;

  case sf::Keyboard::S:
    ge->toggleSmooth();
    break;

  case sf::Keyboard::Num0:
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::I))
      ge->setMaximumIteration(50);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::B))
      ge->setBorderFactor(1.0);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::E))
      ge->setExponent(10);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::O))
      ge->setIterationOffset(0);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::T))
      ge->setColorScheme(10);

    break;

  case sf::Keyboard::Num1:
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::I))
      ge->setMaximumIteration(100);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::B))
      ge->setBorderFactor(0.9);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::E))
      ge->setExponent(2);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
      ge->setIterationScale(0.1);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::O))
      ge->setIterationOffset(10);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::T))
      ge->setColorScheme(1);

    break;

  case sf::Keyboard::Num2:
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::I))
      ge->setMaximumIteration(250);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::B))
      ge->setBorderFactor(0.8);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::E))
      ge->setExponent(2);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
      ge->setIterationScale(0.25);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::O))
      ge->setIterationOffset(20);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::T))
      ge->setColorScheme(2);

    break;

  case sf::Keyboard::Num3:
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::I))
      ge->setMaximumIteration(500);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::B))
      ge->setBorderFactor(0.7);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::E))
      ge->setExponent(3);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
      ge->setIterationScale(0.5);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::O))
      ge->setIterationOffset(30);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::T))
      ge->setColorScheme(3);

    break;

  case sf::Keyboard::Num4:
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::I))
      ge->setMaximumIteration(1000);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::B))
      ge->setBorderFactor(0.6);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::E))
      ge->setExponent(4);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
      ge->setIterationScale(0.75);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::O))
      ge->setIterationOffset(40);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::T))
      ge->setColorScheme(4);

    break;

  case sf::Keyboard::Num5:
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::I))
      ge->setMaximumIteration(2500);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::B))
      ge->setBorderFactor(0.5);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::E))
      ge->setExponent(5);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
      ge->setIterationScale(1);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::O))
      ge->setIterationOffset(50);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::T))
      ge->setColorScheme(5);

    break;

  case sf::Keyboard::Num6:
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::I))
      ge->setMaximumIteration(5000);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::B))
      ge->setBorderFactor(0.4);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::E))
      ge->setExponent(6);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
      ge->setIterationScale(2.5);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::O))
      ge->setIterationOffset(60);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::T))
      ge->setColorScheme(6);

    break;

  case sf::Keyboard::Num7:
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::I))
      ge->setMaximumIteration(7500);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::B))
      ge->setBorderFactor(0.3);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::E))
      ge->setExponent(7);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
      ge->setIterationScale(5);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::O))
      ge->setIterationOffset(70);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::T))
      ge->setColorScheme(7);

    break;

  case sf::Keyboard::Num8:
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::I))
      ge->setMaximumIteration(10000);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::B))
      ge->setBorderFactor(0.2);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::E))
      ge->setExponent(8);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
      ge->setIterationScale(10);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::O))
      ge->setIterationOffset(80);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::T))
      ge->setColorScheme(8);

    break;

  case sf::Keyboard::Num9:
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::I))
      ge->setMaximumIteration(20000);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::B))
      ge->setBorderFactor(0.1);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::E))
      ge->setExponent(9);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
      ge->setIterationScale(25);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::O))
      ge->setIterationOffset(90);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::T))
      ge->setColorScheme(9);

    break;

  default:
    break;
  }
}

/**
    \brief The method processes the keyboard state.

    - Arrow keys alone
        - Left: Moves the image to the left.
        - Right: Moves the image to the right.
        - Up: Moves the image up.
        - Down: Moves the image down.

    - I Key is Down: Iteration mode
        - Up: Increases the bailout iteration by 1.
        - Down: Decreases the bailout iteration by 1.

    - U Key is Down: Fast iteration mode
        - Up: Increases the bailout iteration by 10.
        - Down: Decreases the bailout iteration by 10.

    - Y Key is Down: Very fast iteration mode
        - Up: Increases the bailout iteration by 100.
        - Down: Decreases the bailout iteration by 100.

    - B Key is Down: Boarder color mode
        - Up: Increases the boarder color percentage.
        - Down: Decreases the boarder color percentage.

    - R Key is Down: Palette scale mode.
        - Up: Increases the palette scale.
        - Down: Decreases the palette scale.

    - O Key is Down: Palette offset mode.
        - Up: Increases the palette offset.
        - Down: Decreases the palette offset.

    - N Key is Down: Bailout radius mode
        - Up: Increases the bailout radius.
        - Down: Decreases the bailout radius.

    - Z Key is Down: Zoom mode
        - Up: Zooms In
        - Down: Zooms Out

    - C and R Keys are Down: Color selection for Red
        - Up: Increases component.
        - Down: Decreases component.

    - C and G Keys are Down: Color selection for Green
        - Up: Increases component.
        - Down: Decreases component.

    - C and B Keys are Down: Color selection for Blue
        - Up: Increases component.
        - Down: Decreases component.

*/

void UI::keyboardStateProcessing() {
  bool altdown = sf::Keyboard::isKeyPressed(sf::Keyboard::LAlt) ||
                 sf::Keyboard::isKeyPressed(sf::Keyboard::RAlt);
  bool ctrldown = sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) ||
                  sf::Keyboard::isKeyPressed(sf::Keyboard::RControl);
  bool shiftdown = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) ||
                   sf::Keyboard::isKeyPressed(sf::Keyboard::RShift);

  if (ctrldown) {
  } else if (altdown) {
  } else if (shiftdown) {
  } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::C)) {
    if (ge->getColorScheme() > 2)
      return;

    glm::vec4 col = ge->getSolidColor();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::R)) {
      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
        col.r += 0.005;

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
        col.r -= 0.005;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::G)) {
      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
        col.g += 0.005;

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
        col.g -= 0.005;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::B)) {
      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
        col.b += 0.005;

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
        col.b -= 0.005;
    }

    if (col.r > 1)
      col.r = 1;

    if (col.g > 1)
      col.g = 1;

    if (col.b > 1)
      col.b = 1;

    if (col.r < 0)
      col.r = 0;

    if (col.g < 0)
      col.g = 0;

    if (col.b < 0)
      col.b = 0;

    col.a = 1;

    ge->setSolidColor(col);
    ge->loadColorScheme(ge->getColorScheme());
  } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->multScaleFactor(0.99);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->multScaleFactor(1.01);
  } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::N)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->multBailoutRadius(1.05);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->multBailoutRadius(0.95);
  } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::B)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->addToBorderFactor(-0.001);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->addToBorderFactor(0.001);
  } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::I)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->setMaximumIteration(ge->getMaximumIteration() + 1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->setMaximumIteration(ge->getMaximumIteration() - 1);
  } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::R)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->multIterationScale(1.01);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->multIterationScale(0.99);
  } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::O)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->addIterationOffset(0.1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->addIterationOffset(-0.1);
  } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::U)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->setMaximumIteration(ge->getMaximumIteration() + 10);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->setMaximumIteration(ge->getMaximumIteration() - 10);
  } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Y)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->setMaximumIteration(ge->getMaximumIteration() + 100);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->setMaximumIteration(ge->getMaximumIteration() - 100);
  } else {
    // Change the box position.
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
      ge->addToCenter(-0.01, 0);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
      ge->addToCenter(0.01, 0);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->addToCenter(0, 0.01);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->addToCenter(0, -0.01);
  }
}

/**
    \brief Method that takes in the integer mouse position coordinates from a
   mouse event and converts them into screen coordinates.

    It is assumed that the array screenBounds holds the bounds to the screen in
   the form (l, r, b, t).

    \param mousePosition --- A sf::Vector2i holding the x and y positions taken
   from the mouse position coordinates of a mouse event.

    \return A sf::Vector2f holding the screen (x, y) position of the mouse.

*/

sf::Vector2f UI::MouseToScreenConversion(sf::Vector2i mousePosition) {
  sf::Vector2f sc;
  float *screenBounds = ge->getScreenBounds();

  sc.x = (float)mousePosition.x / ge->getSize().x *
             (screenBounds[1] - screenBounds[0]) +
         screenBounds[0];
  sc.y = screenBounds[3] - (float)mousePosition.y / ge->getSize().y *
                               (screenBounds[3] - screenBounds[2]);

  return sc;
}

/**
    \brief The method handles mouse movement events.

    - Wheel movement zooms the image in and out.

    \param mouseWheelEvent --- The SFML mouse wheel event structure.

*/

void UI::processMouseWheelMoved(sf::Event::MouseWheelEvent mouseWheelEvent) {
  int delta = mouseWheelEvent.delta;
  ge->multScaleFactor(1 + delta / 10.0);
}

/**
    \brief The method handles mouse movement events.

    - Z Key is Down: Zoom mode: Click and drag vertically zooms the image in and
   out maintaining the current center.

    \param mouseMoveEvent --- The SFML mouse move event structure.

*/

void UI::processMouseMoved(sf::Event::MouseMoveEvent mouseMoveEvent) {
  bool altdown = sf::Keyboard::isKeyPressed(sf::Keyboard::LAlt) ||
                 sf::Keyboard::isKeyPressed(sf::Keyboard::RAlt);
  bool ctrldown = sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) ||
                  sf::Keyboard::isKeyPressed(sf::Keyboard::RControl);
  bool shiftdown = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) ||
                   sf::Keyboard::isKeyPressed(sf::Keyboard::RShift);

  sf::Vector2f sc =
      MouseToScreenConversion(sf::Vector2i(mouseMoveEvent.x, mouseMoveEvent.y));

  if (mouseDown) {
    sf::Vector2f dxy = sc - currentPosition;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z)) {
      ge->multScaleFactor(1 + dxy.y);
      currentPosition = sc;
    } else {
      ge->addToCenter(dxy.x, dxy.y);
      currentPosition = sc;
    }
  }
}

/**
    \brief The method handles the button events.

    - Q Key is Down: Quick zoom mode: Left click zooms in by a factor of 2 and
   right click zooms out by a factor of 2. It will also recenter the image at
   the click position.
    - Right click alone with recenter the image to the click position.

    \param mouseButtonEvent --- The SFML mouse button event structure.

*/

void UI::processMouseButtonPressed(
    sf::Event::MouseButtonEvent mouseButtonEvent) {
  sf::Vector2f sc = MouseToScreenConversion(
      sf::Vector2i(mouseButtonEvent.x, mouseButtonEvent.y));

  if (mouseButtonEvent.button == sf::Mouse::Left) {
    currentPosition = sc;
    mouseDown = true;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q)) {
      ge->setCenterBySC(sc.x, sc.y);
      ge->multScaleFactor(0.5);
    }
  }

  if (mouseButtonEvent.button == sf::Mouse::Right) {

    ge->setCenterBySC(sc.x, sc.y);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q)) {
      ge->multScaleFactor(2);
    }
  }
}

/**
    \brief The method simply outputs the position and the button released of the
   mouse on a button event.

    \param mouseButtonEvent --- The SFML mouse button event structure.

*/

void UI::processMouseButtonReleased(
    sf::Event::MouseButtonEvent mouseButtonEvent) {
  sf::Vector2f sc = MouseToScreenConversion(
      sf::Vector2i(mouseButtonEvent.x, mouseButtonEvent.y));

  if (mouseButtonEvent.button == sf::Mouse::Left)
    mouseDown = false;
}
