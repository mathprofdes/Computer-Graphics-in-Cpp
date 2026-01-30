#include "UI.h"

/**
\file UI.cpp
\brief User interface processor for the program.

\author    Don Spickler
\version   1.4
\date      11/4/2020

*/

/**
\brief Constructor

\param graph --- Pointer to the GraphicsEngine that this interface processor is
attached.

Simply stores the pointer of the GraphicsEngine, resets the clock, and sets the
other attributes to default values.

*/

UI::UI(GraphicsEngine *graph) {
  ge = graph;
  mouseDown = false;

  AngularMovement = 1;
  LinearMovement = 1;

  UIGameClock.restart();
  UItime = UIGameClock.getElapsedTime().asSeconds();
  LastUItime = UItime;

  pitchReversed = false;

  sticks.yawAxis = sf::Joystick::U;
  sticks.pitchAxis = sf::Joystick::V;
  sticks.rollAxis = sf::Joystick::X;
  sticks.speedAxis = sf::Joystick::Y;
}

/**
\brief Destructor

No implementation needed at this point.

*/

UI::~UI() {}

/**
\brief The method handles the SFML event processing and calls the keyboard and
joystick state processor methods.

This method processes all events in the current SFML event queue and calls the
corresponding processing method.  At the end it calls the keyboard and joystick
state processor methods, outside the event loop.

*/

void UI::processEvents() {
  int gamestate = ge->getGameState();

  UItime = UIGameClock.getElapsedTime().asSeconds();
  etime = (UItime - LastUItime) * 60; //  adjust to 60 fps response times.

  // Process user events
  sf::Event event;
  while (ge->pollEvent(event)) {
    bool keyclose = (event.type == sf::Event::KeyPressed &&
                     event.key.code == sf::Keyboard::Escape) &&
                    (gamestate != 1);

    // Close Window or Escape Key Pressed: exit
    if (event.type == sf::Event::Closed || keyclose)
      ge->close();

    // Key is pressed.
    if (event.type == sf::Event::KeyPressed)
      keyPressed(event.key);

    // Window is resized.
    if (event.type == sf::Event::Resized)
      ge->resize();
  }

  // Process the state of the keyboard outside of event firing,
  if (gamestate != 2)
    keyboardStateProcessing();

  // Process the state of the joystick(s) outside of event firing,
  if (gamestate == 1)
    joystickStateProcessing();

  // Reset the joystick axes for the game.
  if (ge->updateJoystickAxes) {
    sticks.yawAxis = ge->jaxes[0];
    sticks.pitchAxis = ge->jaxes[1];
    sticks.rollAxis = ge->jaxes[2];
    sticks.speedAxis = ge->jaxes[3];
    ge->updateJoystickAxes = false;
  }

  LastUItime = UItime;
}

/**
\brief Adjusts the joystick axis value from the device to the program ranges.

\param a --- Joystick axis value.

*/
float UI::joystickAdjust(float a) {
  a = a / 100;
  return a;
}

/**
\brief Uses the Joystick axis values to adjust the speed of the user interface.

\param a --- Joystick axis value.

*/
float UI::joystickUserAdjust(float a) {
  a = a / 100;

  //  Adjustment curve.
  // a = sin(a * PI/2);

  a = pow(sin(a * PI / 2), 2);

  return a;
}

/**
\brief The method handles the joystick state processing for joystick number i.
If joystick i is not connected this will not be called.

\param i --- the number of the joystick being processed.

All of the controls correspond to the YWing fighter in the program.

The yaw, pitch, roll, and speed axis values are sent to and stored in the Y-Wing
ship information object. Any button that is pressed will fire the laser. Angular
movement amounts are determined by the joystick axes positions.  The further
these are to the extremes the faster the angular movement.

*/
void UI::joystickStateProcessing(int i) {
  float YawAmt = AngularMovement;
  float PitchAmt = AngularMovement;
  float RollAmt = AngularMovement;
  float VelAmt = LinearMovement;

  float pos = 0;
  pos = sf::Joystick::getAxisPosition(i, sticks.yawAxis);
  YawAmt = AngularMovement * joystickUserAdjust(fabs(pos));
  if (fabs(pos) > 1) {
    ge->getYwingYPR()->addYaw(-YawAmt * joystickAdjust(pos) * etime);
    ge->getYwingYPR()->addRoll(RollAmt / 3 * joystickAdjust(pos) * etime);
  }

  pos = sf::Joystick::getAxisPosition(i, sticks.pitchAxis);
  PitchAmt = AngularMovement * joystickUserAdjust(fabs(pos));
  if (fabs(pos) > 1) {
    if (pitchReversed)
      ge->getYwingYPR()->addPitch(-PitchAmt * joystickAdjust(pos) * etime);
    else
      ge->getYwingYPR()->addPitch(PitchAmt * joystickAdjust(pos) * etime);
  }

  pos = sf::Joystick::getAxisPosition(i, sticks.rollAxis);
  RollAmt = AngularMovement * joystickUserAdjust(fabs(pos));
  if (fabs(pos) > 1)
    ge->getYwingYPR()->addRoll(-RollAmt * joystickAdjust(pos) * etime);

  pos = sf::Joystick::getAxisPosition(i, sticks.speedAxis);
  if (fabs(pos) > 1)
    ge->addYWingVelocity(-VelAmt * joystickAdjust(pos) * etime);

  for (int j = 0; j < sf::Joystick::ButtonCount; j++)
    if (sf::Joystick::isButtonPressed(i, j))
      ge->addYWingLaser();
}

/**
\brief The method polls each of the possible joysticks to see if they are
connected and then if they are, calls the method to process their settings.

*/

void UI::joystickStateProcessing() {
  for (int i = 0; i < sf::Joystick::Count; i++)
    if (sf::Joystick::isConnected(i))
      joystickStateProcessing(i);
}

/**
\brief The function handles the keyboard input events from the user.

\param keyevent --- The SFML key code for the key pressed.

\remark

If the game state is in introduction mode.

- Escape: Closes the program.
- F10: Saves a screen shot of the graphics window to a png file.
- D: Displays the Imperial Drone.
- T: Displays the Tie Fighter.
- V: Displays Vader's Tie Fighter.
- Y: Displays the Y-Wing Fighter.
- S: Starts the game.
- I: Toggles the display of the ship's information.
- M: Toggles the mute of the sound.
- G: Starts the gamepad setup, if a gamepad is currently attached.

If the game state is in game play mode.

- F10: Saves a screen shot of the graphics window to a png file.
- 1: Sets the camera to the cockpit camera with no viewing of the front of the
ship.
- 2: Sets the camera to the cockpit camera with a view of the front of the ship.
- 3: Sets the camera to the outside camera, front part of the ship is visible.
- 4: Sets the camera to the far outside camera, most of the ship is visible.
- T: Toggles the display of the targeting spheres around the enemy ships.
- Y: Toggles the cross-hairs for targeting.
- V: Toggles the vertical synchronization of the display.  Some systems will
respond better to a higher frame rate.
- P: Reverses the user interface direction of the pitch control.
- L: Does a light-speed jump.
- M: Toggles the mute of the sound.

If the game state is in game over mode.

- Escape: Closes the program.
- F10: Saves a screen shot of the graphics window to a png file.
- V: Toggles the vertical synchronization of the display.  Some systems will
respond better to a higher frame rate.
- S: Starts the game.

If the game state is in gamepad setup mode.

- F10: Saves a screen shot of the graphics window to a png file.
- R: Resets the selection of the current axis.
- Enter: Selects the current axis for the current option.

*/
void UI::keyPressed(sf::Event::KeyEvent keyevent) {
  int key = keyevent.code;
  int gamestate = ge->getGameState();

  if (gamestate == 1) {
    switch (key) {
    case sf::Keyboard::F10:
      ge->screenshot();
      break;

    case sf::Keyboard::Num4:
      ge->setShipFurtherOutsideCameraOn();
      break;

    case sf::Keyboard::Num3:
      ge->setShipOutsideCameraOn();
      break;

    case sf::Keyboard::Num2:
      ge->setShipCameraWithFrontOn();
      break;

    case sf::Keyboard::Num1:
      ge->setShipCameraOn();
      break;

    case sf::Keyboard::T:
      ge->toggleTargetingSpheres();
      break;

    case sf::Keyboard::Y:
      ge->toggleCrossHairs();
      break;

    case sf::Keyboard::V:
      ge->toggleVerticalSync();
      break;

    case sf::Keyboard::P:
      pitchReversed = !pitchReversed;
      break;

    case sf::Keyboard::L:
      ge->LightSpeedJump();
      break;

    case sf::Keyboard::M:
      ge->toggleSound();
      break;

    default:
      break;
    }
  }

  if (gamestate == 0) {
    switch (key) {
    case sf::Keyboard::F10:
      ge->screenshot();
      break;

    case sf::Keyboard::D:
      ge->setShipDisplay(3);
      break;

    case sf::Keyboard::T:
      ge->setShipDisplay(2);
      break;

    case sf::Keyboard::V:
      ge->setShipDisplay(1);
      break;

    case sf::Keyboard::Y:
      ge->setShipDisplay(0);
      break;

    case sf::Keyboard::S:
      ge->StartGame();
      break;

    case sf::Keyboard::I:
      ge->toggleDisplayInformation();
      break;

    case sf::Keyboard::M:
      ge->toggleSound();
      break;

    case sf::Keyboard::G:
      ge->StartGamepadSetup();
      break;

    default:
      break;
    }
  }

  if (gamestate == 2) {
    switch (key) {
    case sf::Keyboard::F10:
      ge->screenshot();
      break;

    case sf::Keyboard::V:
      ge->StartDisplay();
      break;

    case sf::Keyboard::S:
      ge->StartGame();
      break;

    default:
      break;
    }
  }

  if (gamestate == 3) {
    switch (key) {
    case sf::Keyboard::F10:
      ge->screenshot();
      break;

    case sf::Keyboard::R:
      ge->ResetGamepadMaxMin();
      break;

    case sf::Keyboard::Return:
      ge->SelectAxis();
      break;

    default:
      break;
    }
  }
}

/**
\brief Calls the respective method for key processing depending on the state of
the game. The keyboard state processing only functions while in either
introduction mode or game play mode.

*/

void UI::keyboardStateProcessing() {
  int gamestate = ge->getGameState();

  if (gamestate == 0) {
    keyboardStateProcessingSphericalCamera();
    keyboardStateProcessingObjectDisplay();
  } else if (gamestate == 1)
    keyboardStateProcessingObject();
}

/**
\brief The method processes the keyboard state of the spherical camera if the
game is in the introduction mode.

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
      ge->getSphericalCamera()->addR(-0.1 * etime);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->getSphericalCamera()->addR(0.1 * etime);
  } else {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
      ge->getSphericalCamera()->addTheta(1 * etime);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
      ge->getSphericalCamera()->addTheta(-1 * etime);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->getSphericalCamera()->addPsi(1 * etime);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->getSphericalCamera()->addPsi(-1 * etime);
  }
}

/**
\brief The method processes the keyboard state for adjusting the Y-Wing
navigation and firing while the program is in game play mode.

\remark

- If either the Shift or Z keys are down the movement, both angular and liner,
are increased.  This helps with quick movements to reposition the ship.
- The left and right arrow keys adjust the yaw.
- The up and down arrow keys adjust the pitch.
- The A and D keys adjust the roll,
- The W and S keys adjust the speed.
- The Space or X keys fire the laser.

*/

void UI::keyboardStateProcessingObject() {
  bool shiftdown = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) ||
                   sf::Keyboard::isKeyPressed(sf::Keyboard::RShift);
  float YawAmt = AngularMovement / 5;
  float PitchAmt = AngularMovement / 5;
  float RollAmt = AngularMovement / 5;
  float VelAmt = LinearMovement;

  if (shiftdown || sf::Keyboard::isKeyPressed(sf::Keyboard::Z)) {
    YawAmt = AngularMovement;
    PitchAmt = AngularMovement;
    RollAmt = AngularMovement;
  }

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
    ge->getYwingYPR()->addYaw(YawAmt * etime);
    ge->getYwingYPR()->addRoll(-RollAmt / 3 * etime);
  }

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
    ge->getYwingYPR()->addYaw(-YawAmt * etime);
    ge->getYwingYPR()->addRoll(RollAmt / 3 * etime);
  }

  if (pitchReversed) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->getYwingYPR()->addPitch(PitchAmt * etime);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->getYwingYPR()->addPitch(-PitchAmt * etime);
  } else {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
      ge->getYwingYPR()->addPitch(-PitchAmt * etime);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
      ge->getYwingYPR()->addPitch(PitchAmt * etime);
  }

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
    ge->getYwingYPR()->addRoll(RollAmt * etime);

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
    ge->getYwingYPR()->addRoll(-RollAmt * etime);

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
    ge->addYWingVelocity(VelAmt * etime);

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
    ge->addYWingVelocity(-VelAmt * etime);

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) ||
      sf::Keyboard::isKeyPressed(sf::Keyboard::X))
    ge->addYWingLaser();
}

/**
\brief The method processes the keyboard state while the program is in
introduction mode.

\remark

- The Space or X keys fire the laser for the displayed ship.

*/

void UI::keyboardStateProcessingObjectDisplay() {
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) ||
      sf::Keyboard::isKeyPressed(sf::Keyboard::X)) {
    if (ge->getShipDisplay() == 0)
      ge->addYWingLaser();
    else if (ge->getShipDisplay() == 1)
      ge->addDisplayVaderLaser();
    else if (ge->getShipDisplay() == 2)
      ge->addTieDisplayLaser();
    else if (ge->getShipDisplay() == 3)
      ge->addProbeDisplayLaser();
  }
}
