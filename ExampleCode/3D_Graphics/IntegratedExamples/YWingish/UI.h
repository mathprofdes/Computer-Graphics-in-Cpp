#ifndef UI_H_INCLUDED
#define UI_H_INCLUDED

#include "GraphicsEngine.h"

/**
\file UI.h

\brief Header file for UI.cpp

\author    Don Spickler
\version   1.4
\date      11/4/2020

*/

/**
\class JoystickAxes

\brief Joystick axis correspondence, allows the user to set the desired axes to
control, yaw, pitch, roll, and speed.

*/
struct JoystickAxes {
  sf::Joystick::Axis yawAxis;   ///< Yaw axes.
  sf::Joystick::Axis pitchAxis; ///< Pitch axes.
  sf::Joystick::Axis rollAxis;  ///< Roll axes.
  sf::Joystick::Axis speedAxis; ///< Speed control axes.
};

/**
\class UI

\brief The UI class handles the user interface event processing for the program.
It contains a pointer to the graphics engine as the communication link to the
graphics and scene objects.

*/
class UI {
private:
  GraphicsEngine
      *ge; ///< Pointer to the GraphicsEngine that this processor is attached.
  bool mouseDown;     ///< Boolean tracking of the left mouse button.
  bool pitchReversed; ///< Reversed direction on the pitch for both the keyboard
                      ///< and joysticks.

  sf::Clock
      UIGameClock;  ///< SFML clock to control the speed of the user interface.
  float UItime;     ///< Current timestamp of the user interface.
  float LastUItime; ///< Last timestamp of the user interface.
  float etime; ///< Elapsed time for the user interface, adjusted to respond at
               ///< a rate of 60 times per second.

  sf::Vector2i LastPosition; ///< Last position of the mouse on the screen.
  JoystickAxes sticks;       ///< Joystick axes correspondence.

  float AngularMovement; ///< Base amount of angular movement in the user
                         ///< interface.
  float
      LinearMovement; ///< Base amount of linear movement in the user interface.

  void keyPressed(sf::Event::KeyEvent keyevent);
  void keyboardStateProcessing();
  void keyboardStateProcessingSphericalCamera();
  void keyboardStateProcessingObject();
  void keyboardStateProcessingObjectDisplay();
  float joystickAdjust(float a);
  float joystickUserAdjust(float a);
  void joystickStateProcessing();
  void joystickStateProcessing(int i);

public:
  UI(GraphicsEngine *graph);
  ~UI();

  void processEvents();
};

#endif // UI_H_INCLUDED
