#include "UI.h"

/**
\file UI.cpp
\brief User interface processor for the program.

\author    Don Spickler
\version   1.2
\date      3/3/2018

*/

/**
\brief Constructor

\param graph --- Pointer to the GraphicsEngine that this interface processor is
attached.

Simply stores the pointer of the GraphicsEngine.

*/

UI::UI(GraphicsEngine *graph) {
  ge = graph;
  mouseDown = false;
  bt_clock.reset();
}

/**
\brief Destructor

No implementation needed at this point.

*/

UI::~UI() {}

/**
\brief The method handles the SFML event processing and calls the keyboard state
processor method.

This method processes all events in the current SFML event queue and calls the
corresponding processing method.  At the end it calls the keyboard state
processor method, outside the event loop.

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

  // Process the state of the keyboard outside of event firing,
  keyboardStateProcessing();
}

/**
\brief The function handles the keyboard input events from the user.

\param keyevent --- The SFML key code for the key pressed.

\remark

- M: Toggles between fill mode and line mode to draw the triangles.
- R: Resets the scene.
- C: Resets the camera.
- F10: Saves a screen shot of the graphics window to a png file.

*/

void UI::keyPressed(sf::Event::KeyEvent keyevent) {
  int key = keyevent.code;

  switch (key) {
  case sf::Keyboard::F10:
    ge->screenshot();
    break;

  case sf::Keyboard::M:
    ge->changeMode();
    break;

  case sf::Keyboard::V:
    ge->toggleVerticalSync();
    break;

  case sf::Keyboard::R:
    ge->ResetScene();
    break;

  case sf::Keyboard::C:
    ge->ResetCamera();
    break;

  default:
    break;
  }
}

/**
\brief The method processes the keyboard state if the yaw-pitch-roll camera and
the object firing control.

\remark

If no modifier keys are pressed:

- Left: Increases the yaw.
- Right: Decreases the yaw.
- Up: Increases the pitch.
- Down: Decreases the pitch.

If the control or Z key is down:

- Left: Increases the roll.
- Right: Decreases the roll.
- Up: Moves the camera forward.
- Down: Moves the camera backward.

If the shift or S key is down:

- Left: Moves the camera left.
- Right: Moves the camera right.
- Up: Moves the camera up.
- Down: Moves the camera down.

These options are limited to 5 per second.

- 1: Drops a cube.
- 2: Drops a sphere.
- 3: Drops a teapot.
- 4: Drops a torus.
- 5: Fires a box from the camera.
- 6: Fires a sphere from the camera.
- 7: Fires a sphere from a random point on a circle around the scene.
- 8: Fires a box from a random point on a circle around the scene.
- 9: Fires a teapot from a random point on a circle around the scene.
- 0: Fires a donut (torus) from a random point on a circle around the scene.

If the F is down: These options are not time limited.

- 1: Drops a cube.
- 2: Drops a sphere.
- 3: Drops a teapot.
- 4: Drops a torus.
- 5: Fires a box from the camera.
- 6: Fires a sphere from the camera.
- 7: Fires a sphere from a random point on a circle around the scene.
- 8: Fires a box from a random point on a circle around the scene.
- 9: Fires a teapot from a random point on a circle around the scene.
- 0: Fires a donut (torus) from a random point on a circle around the scene.

*/

void UI::keyboardStateProcessing() {
  bool ctrldown = sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) ||
                  sf::Keyboard::isKeyPressed(sf::Keyboard::RControl);
  bool shiftdown = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) ||
                   sf::Keyboard::isKeyPressed(sf::Keyboard::RShift);
  bool Fdown = sf::Keyboard::isKeyPressed(sf::Keyboard::F);

  float yprfactor = 30;

  if (shiftdown || sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
      ge->getYPRCamera()->moveRight(-50);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
      ge->getYPRCamera()->moveRight(50);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->getYPRCamera()->moveUp(50);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->getYPRCamera()->moveUp(-50);
  } else if (ctrldown || sf::Keyboard::isKeyPressed(sf::Keyboard::Z)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
      ge->getYPRCamera()->addRoll(yprfactor);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
      ge->getYPRCamera()->addRoll(-yprfactor);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->getYPRCamera()->moveForward(50);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->getYPRCamera()->moveForward(-50);
  } else {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
      ge->getYPRCamera()->addYaw(yprfactor);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
      ge->getYPRCamera()->addYaw(-yprfactor);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->getYPRCamera()->addPitch(yprfactor);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->getYPRCamera()->addPitch(-yprfactor);
  }

  if (Fdown || getTimeSeconds() > 0.2) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1))
      ge->addCube();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2))
      ge->addSphere();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3))
      ge->addTeapot();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num4))
      ge->addTorus();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num5))
      ge->FireBox();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num6))
      ge->FireSphere();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num7))
      ge->FireRandomSphere();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num8))
      ge->FireRandomBox();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num9))
      ge->FireRandomTeapot();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num0))
      ge->FireRandomTorus();

    bt_clock.reset();
  }
}

/**
\brief Returns the elapsed time of the bt_clock.

*/

btScalar UI::getTimeSeconds() {
  btScalar dt = (btScalar)bt_clock.getTimeMicroseconds() / 1000000.0;
  return dt;
}
