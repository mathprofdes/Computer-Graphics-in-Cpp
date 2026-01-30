#ifndef UI_H_INCLUDED
#define UI_H_INCLUDED

#include <math.h>

#include "GraphicsEngine.h"

/**
\file UI.h

\brief Header file for UI.cpp

\author    Don Spickler
\version   1.2
\date      1/3/2018

*/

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
  bool mouseDown; ///< Boolean tracking of the left mouse button.

  void keyPressed(sf::Event::KeyEvent keyevent);
  void keyboardStateProcessing();
  void processMouseMoved(sf::Event::MouseMoveEvent mouseMoveEvent);
  void processMouseButtonPressed(sf::Event::MouseButtonEvent mouseButtonEvent);
  void processMouseButtonReleased(sf::Event::MouseButtonEvent mouseButtonEvent);
  sf::Vector2f MouseToScreenConversion(sf::Vector2i mousePosition);
  void
  processJoystickConnect(sf::Event::JoystickConnectEvent joystickConnectEvent);
  void processJoystickDisconnect(
      sf::Event::JoystickConnectEvent joystickConnectEvent);
  void joystickStateProcessing();
  void joystickStateProcessing(int i);

public:
  UI(GraphicsEngine *graph);
  ~UI();

  void processEvents();
};

#endif // UI_H_INCLUDED
