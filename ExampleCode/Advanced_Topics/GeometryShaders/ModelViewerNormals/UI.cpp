#include "UI.h"

/**
    \file UI.cpp
    \brief User interface processor for the program.

    \author    Don Spickler
    \version   1.3
    \date      11/19/2020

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
    \brief The method handles the SFML event processing and calls the keyboard
   state processor method.

    This method processes all events in the current SFML event queue and calls
   the corresponding processing method.  At the end it calls the keyboard state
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

    if (event.type == sf::Event::MouseMoved)
      processMouseMoved(event.mouseMove);

    if (event.type == sf::Event::MouseButtonPressed)
      processMouseButtonPressed(event.mouseButton);

    if (event.type == sf::Event::MouseButtonReleased)
      processMouseButtonReleased(event.mouseButton);
  }

  // Process the state of the keyboard outside of event firing,
  keyboardStateProcessing();
}

/**
    \brief The method updates the theta and psi values of the spherical camera
    on a click and drag.  If the control key is down the vertical movement will
    alter the radius of the camera.

    \param mouseMoveEvent --- The SFML mouse move event structure.

*/

void UI::processMouseMoved(sf::Event::MouseMoveEvent mouseMoveEvent) {
  bool ctrldown = sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) ||
                  sf::Keyboard::isKeyPressed(sf::Keyboard::RControl);

  if (ge->isSphericalCameraOn() && mouseDown) {
    if (ctrldown) {
      ge->getSphericalCamera()->addR((LastPosition.y - mouseMoveEvent.y) *
                                     0.25);
    } else {
      ge->getSphericalCamera()->addTheta((mouseMoveEvent.x - LastPosition.x) *
                                         degf * 10);
      ge->getSphericalCamera()->addPsi((mouseMoveEvent.y - LastPosition.y) *
                                       degf * 10);
    }

    LastPosition.x = mouseMoveEvent.x;
    LastPosition.y = mouseMoveEvent.y;
  }
}

/**
    \brief On a left mouse click it will track the mouse down and tag the
   current position of the mouse as the last position the mouse was at.

    \param mouseButtonEvent --- The SFML mouse button event structure.

*/

void UI::processMouseButtonPressed(
    sf::Event::MouseButtonEvent mouseButtonEvent) {
  if (mouseButtonEvent.button == sf::Mouse::Left) {
    mouseDown = true;
    LastPosition.x = mouseButtonEvent.x;
    LastPosition.y = mouseButtonEvent.y;
  }
}

/**
    \brief If the left mouse button is released this method will track the
   release and exit any drag movement.

    \param mouseButtonEvent --- The SFML mouse button event structure.

*/

void UI::processMouseButtonReleased(
    sf::Event::MouseButtonEvent mouseButtonEvent) {
  if (mouseButtonEvent.button == sf::Mouse::Left) {
    mouseDown = false;
  }
}

/**
    \brief The function handles the keyboard input events from the user.

    \param keyevent --- The SFML key code for the key pressed.

    \remark

    - M: Toggles between fill mode and line mode to draw the triangles.
    - F10: Saves a screen shot of the graphics window to a png file.
    - F11 or S: Turns on the spherical camera.
    - F12 or Y: Turns on the yaw-pitch-roll camera.
    - I: Turns on the ship camera.
    - R: Reverses the ship camera.
    - A: Toggles the graphing of the axes.
    - L: Toggles the graphing of the light spheres.
    - N: Toggles drawing the normals.
    - O: Opens a file open dialog box that allows the loading of a model.
    - 0: Sets the background to the starfield.
    - 1: Sets the background to black.
    - 2: Sets the background to white.
    - 3: Opens a color selection dialog for the user to select a background
   color.

*/

void UI::keyPressed(sf::Event::KeyEvent keyevent) {
  int key = keyevent.code;

  switch (key) {
  case sf::Keyboard::F10:
    ge->screenshot();
    break;

  case sf::Keyboard::F11:
  case sf::Keyboard::S:
    ge->setSphericalCameraOn();
    break;

  case sf::Keyboard::F12:
  case sf::Keyboard::Y:
    ge->setYPRCameraOn();
    break;

  case sf::Keyboard::I:
    ge->setShipCameraOn();
    break;

  case sf::Keyboard::R:
    if (ge->isShipCameraOn()) {
      if (ge->getModelCameraReverse())
        ge->setModelCameraReverse(false);
      else
        ge->setModelCameraReverse(true);
    }
    break;

  case sf::Keyboard::M:
    ge->changeMode();
    break;

  case sf::Keyboard::V:
    ge->toggleVerticalSync();
    break;

  case sf::Keyboard::A:
    ge->toggleAxes();
    break;

  case sf::Keyboard::L:
    ge->toggleLights();
    break;

  case sf::Keyboard::O:
    ge->loadModel();
    break;

  case sf::Keyboard::N:
    ge->toggleDrawNormals();
    break;

  case sf::Keyboard::Num0:
  case sf::Keyboard::Numpad0:
    ge->setBackground(0);
    break;

  case sf::Keyboard::Num1:
  case sf::Keyboard::Numpad1:
    ge->setBackground(1);
    break;

  case sf::Keyboard::Num2:
  case sf::Keyboard::Numpad2:
    ge->setBackground(2);
    break;

  case sf::Keyboard::Num3:
  case sf::Keyboard::Numpad3:
    ge->setBackground(3);
    break;

    /*
        case sf::Keyboard::Num4:
        case sf::Keyboard::Numpad4:
        ge->setBackground(4);
        break;

        case sf::Keyboard::Num5:
        case sf::Keyboard::Numpad5:
        ge->setBackground(5);
        break;

        case sf::Keyboard::Num6:
        case sf::Keyboard::Numpad6:
        ge->setBackground(6);
        break;

        case sf::Keyboard::Num7:
        case sf::Keyboard::Numpad7:
        ge->setBackground(7);
        break;

        case sf::Keyboard::Num8:
        case sf::Keyboard::Numpad8:
        ge->setBackground(8);
        break;

        case sf::Keyboard::Num9:
        case sf::Keyboard::Numpad9:
        ge->setBackground(9);
        break;
    */

  default:
    break;
  }
}

/**
    \brief Calls the respective method for key processing depending on
    which camera, spherical or yaw-pitch-roll, is currently selected.
    If Alt or X is pressed the arrow control goes to the light and if
    not the arrow control goes to the camera.

*/

void UI::keyboardStateProcessing() {
  bool altdown = sf::Keyboard::isKeyPressed(sf::Keyboard::LAlt) ||
                 sf::Keyboard::isKeyPressed(sf::Keyboard::RAlt);

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->setNormalScale(ge->getNormalScale() + 0.01);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->setNormalScale(ge->getNormalScale() - 0.01);
  } else if (altdown || sf::Keyboard::isKeyPressed(sf::Keyboard::X))
    keyboardStateProcessingLight();
  else {
    if (ge->isSphericalCameraOn())
      keyboardStateProcessingSphericalCamera();
    else if (ge->isYPRCameraOn())
      keyboardStateProcessingYPRCamera();
    else
      keyboardStateProcessingShipCamera();
  }

  keyboardStateProcessingObject();
}

/**
    \brief The method processes the keyboard state if the spherical camera is
   the one currently being used.

    \remark

    If no modifier keys are pressed:

    - Left: Increases the camera's theta value.
    - Right: Decreases the camera's theta value.
    - Up: Increases the camera's psi value.
    - Down: Decreases the camera's psi value.

    If the control or Z key is down:

    - Up: Decreases the camera's radius.
    - Down: Increases the camera's radius.

*/

void UI::keyboardStateProcessingSphericalCamera() {
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q))
    return;

  bool ctrldown = sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) ||
                  sf::Keyboard::isKeyPressed(sf::Keyboard::RControl);

  if (ctrldown || sf::Keyboard::isKeyPressed(sf::Keyboard::Z)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->getSphericalCamera()->addR(-0.1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->getSphericalCamera()->addR(0.1);
  } else {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
      ge->getSphericalCamera()->addTheta(1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
      ge->getSphericalCamera()->addTheta(-1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->getSphericalCamera()->addPsi(1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->getSphericalCamera()->addPsi(-1);
  }
}

/**
    \brief The method processes the keyboard state if the ship camera is the one
   currently being used.

    \remark

    - Left: Moves the camera down the model.
    - Right: Moves the camera up the model.
    - Up: Increases the camera's height above the model.
    - Down: Decreases the camera's height above the model.

*/

void UI::keyboardStateProcessingShipCamera() {
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q))
    return;

  float upscale = ge->getModelCameraupscale();
  float viewscale = ge->getModelCameraviewscale();

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
    upscale += 0.1;

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
    upscale -= 0.1;

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
    viewscale += 0.1;

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
    viewscale -= 0.1;

  ge->setModelCameraupscale(upscale);
  ge->setModelCameraviewscale(viewscale);
}

/**
    \brief The method processes the keyboard state for the moveable light.

    \remark

    The Alt or X key needs to be pressed to process light movements.

    - Left: Increases the light's theta value.
    - Right: Decreases the light's theta value.
    - Up: Increases the light's psi value.
    - Down: Decreases the light's psi value.

    If the control or Z key is also down:

    - Up: Decreases the light's radius.
    - Down: Increases the light's radius.

*/

void UI::keyboardStateProcessingLight() {
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q))
    return;

  bool ctrldown = sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) ||
                  sf::Keyboard::isKeyPressed(sf::Keyboard::RControl);

  if (ctrldown || sf::Keyboard::isKeyPressed(sf::Keyboard::Z)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->getLtPos()->addR(-0.1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->getLtPos()->addR(0.1);
  } else {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
      ge->getLtPos()->addTheta(1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
      ge->getLtPos()->addTheta(-1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->getLtPos()->addPsi(1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->getLtPos()->addPsi(-1);
  }
}

/**
    \brief The method processes the keyboard state if the yaw-pitch-roll camera
   is the one currently being used.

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

*/

void UI::keyboardStateProcessingYPRCamera() {
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q))
    return;

  bool ctrldown = sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) ||
                  sf::Keyboard::isKeyPressed(sf::Keyboard::RControl);
  bool shiftdown = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) ||
                   sf::Keyboard::isKeyPressed(sf::Keyboard::RShift);

  if (shiftdown || sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
      ge->getYPRCamera()->moveRight(-0.1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
      ge->getYPRCamera()->moveRight(0.1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->getYPRCamera()->moveUp(0.1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->getYPRCamera()->moveUp(-0.1);
  } else if (ctrldown || sf::Keyboard::isKeyPressed(sf::Keyboard::Z)) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
      ge->getYPRCamera()->addRoll(1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
      ge->getYPRCamera()->addRoll(-1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->getYPRCamera()->moveForward(0.1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->getYPRCamera()->moveForward(-0.1);
  } else {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
      ge->getYPRCamera()->addYaw(1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
      ge->getYPRCamera()->addYaw(-1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->getYPRCamera()->addPitch(1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->getYPRCamera()->addPitch(-1);
  }
}

/**
    \brief The method processes the keyboard state of the model controls. The Q
   key must be pressed for all of the following transformations.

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

    If the alt or X key is down:

    - Left: Decreases the texture ratio.
    - Right: Increases the texture ratio.
    - Up: Increases the model scale factor.
    - Down: Decreases the model scale factor.

*/

void UI::keyboardStateProcessingObject() {
  bool ctrldown = sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) ||
                  sf::Keyboard::isKeyPressed(sf::Keyboard::RControl);
  bool shiftdown = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) ||
                   sf::Keyboard::isKeyPressed(sf::Keyboard::RShift);
  bool altdown = sf::Keyboard::isKeyPressed(sf::Keyboard::LAlt) ||
                 sf::Keyboard::isKeyPressed(sf::Keyboard::RAlt);

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q)) {
    if (shiftdown || sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        ge->getYPRObjPos()->moveRight(-0.1);

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        ge->getYPRObjPos()->moveRight(0.1);

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
        ge->getYPRObjPos()->moveUp(0.1);

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
        ge->getYPRObjPos()->moveUp(-0.1);
    } else if (ctrldown || sf::Keyboard::isKeyPressed(sf::Keyboard::Z)) {
      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        ge->getYPRObjPos()->addRoll(1);

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        ge->getYPRObjPos()->addRoll(-1);

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
        ge->getYPRObjPos()->moveForward(0.1);

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
        ge->getYPRObjPos()->moveForward(-0.1);
    } else if (altdown || sf::Keyboard::isKeyPressed(sf::Keyboard::X)) {
      float sf = ge->getModelScaleFactor();
      float tr = ge->getModelTextureRatio();

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        tr -= 0.01;

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        tr += 0.01;

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
        sf += 0.01;

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
        sf -= 0.01;

      if (tr < 0)
        tr = 0.01;
      if (tr > 1)
        tr = .99;

      if (sf < 0)
        sf = 0.01;
      if (sf > 1000)
        sf = 999.99;

      ge->setModelScaleFactor(sf);
      ge->setModelTextureRatio(tr);
    } else {
      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        ge->getYPRObjPos()->addYaw(1);

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        ge->getYPRObjPos()->addYaw(-1);

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
        ge->getYPRObjPos()->addPitch(1);

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
        ge->getYPRObjPos()->addPitch(-1);
    }
  }
}
