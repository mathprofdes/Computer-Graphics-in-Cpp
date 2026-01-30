#include <SFML/Graphics.hpp>
#include <SFML/OpenGL.hpp>
#include <iostream>

using namespace std;

/**
\mainpage OpenGL Version Information

\tableofcontents

\section intro Introduction

This program simply queries the graphics device of the machine and displays
the graphics card OpenGL version, vendor, and renderer.

\author    Don Spickler
\version   1.1
\date      12/18/2017
\copyright GNU Public License.


---

\copyright

GNU Public License.

This software is provided as-is, without warranty of ANY KIND, either expressed
or implied, including but not limited to the implied warranties of merchant
ability and/or fitness for a particular purpose. The authors shall NOT be held
liable for ANY damage to you, your computer, or to anyone or anything else, that
may result from its use, or misuse. All trademarks and other registered names
contained in this package are the property of their respective owners.  USE OF
THIS SOFTWARE INDICATES THAT YOU AGREE TO THE ABOVE CONDITIONS.


 */

/**
\file main.cpp
\brief OpenGL version console program.

This is the main program that prints out the graphics card OpenGL version,
vendor, and renderer.

*/

/**
\brief Main function.

\return Standard EXIT_SUCCESS return on successful run.

Sets up the SFML interface for OpenGL and calls version reports.
*/

int main() {
  // Create the main window, try core context of 10.10 (too advanced) and see
  // what card will resort to.
  sf::RenderWindow window(
      sf::VideoMode(100, 100), "OpenGL Version Information", sf::Style::Default,
      sf::ContextSettings(24, 8, 4, 10, 10, sf::ContextSettings::Core));

  // Make it the active window for OpenGL calls
  window.setActive();

  //  Output OpenGL version to the console window.
  cout << "\n";
  cout << "Version  = " << glGetString(GL_VERSION) << "\n";
  cout << "Vendor   = " << glGetString(GL_VENDOR) << "\n";
  cout << "Renderer = " << glGetString(GL_RENDERER) << "\n";
  cout << "\n";

  // Close window
  window.close();
  return EXIT_SUCCESS;
}
