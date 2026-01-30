#ifndef UI_H_INCLUDED
#define UI_H_INCLUDED

#include "GraphicsEngine.h"
#include <SFML/Audio.hpp>

/**
\file UI.h

\brief Header file for UI.cpp

\author    Don Spickler
\version   1.2
\date      12/28/2017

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
  sf::Sound ding; ///< Ding sound to be played.
  sf::SoundBuffer
      buffer; ///< Sound buffer memory holding the sound wav file data.

  void keyPressed(sf::Event::KeyEvent keyevent);

public:
  UI(GraphicsEngine *graph);
  ~UI();

  void processEvents();
};

#endif // UI_H_INCLUDED
