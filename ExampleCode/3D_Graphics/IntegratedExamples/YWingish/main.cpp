#ifdef __APPLE__
#include <OpenGL/gl3.h>
#include <OpenGL/glu.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

#include <SFML/Graphics.hpp>
#include <SFML/OpenGL.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <string>

#include "GraphicsEngine.h"
#include "UI.h"

/**
\mainpage Y-Wing-ish

\tableofcontents

\section intro Introduction

This program is a first person shooter game with a Star Wars theme, that is, the
original Star Wars.  Back in 1993, LucasArts brought out a DOS computer game
called X-Wing.  X-Wing was revolutionary in several ways, most prominently,
LucasArts developed their own 3D rendering system to display the graphics.
Graphics API's did not exist at that point.  Furthermore, the graphics engine
was written primarily in Assembly language to gain enough speed to do real-time
rendering.  Anyone who has programmed in an Assembly language realizes
immediately the effort involved in such a venture.  This game, Y-Wing-ish, does
not come close to original X-Wing but was developed with the style of X-Wing in
mind.  X-Wing sparked an entire series of similar games, one of which was
Y-Wing, that the author never played.  I always liked the Y-Wing ship better
then the X-Wing.  I suppose because the Y-Wing was more Star Trek like, and I
grew up watching the Star Trek reruns on television, yes a black and white
television.

Really this is simply an example of how to combine many of the concepts we have
discussed during our computer graphics class into a single application.
Specifically,

- Two and Three Dimensional Transformations
- Materials and Lighting
- Textures
- Model Loading and Rendering
- Blending
- Multiple Viewports
- Text Rendering
- Combining Two and Three Dimensional Graphics
- Utilizing Change of Basis Transformations
- Real-time Based Animation
- Keyboard and Gamepad Interfaces
- Multiple Shaders
- Flight Simulation: Yaw-Pitch-Roll Cameras Linked to Objects
- Mathematical Models
- Collision Detection: Sphere and Line as well as Sphere and Line Segment


\subsection history History

<IMG SRC="OutputImages/X-Wing_box_cover.jpg" class=ImageRight>
The Star Wars: X-Wing computer game is the first LucasArts PC game set in the
Star Wars universe. Benefiting from the renewed interest in Star Wars sparked by
Timothy Zahn's The Thrawn Trilogy and building on the popularity of flight
simulation software (Lawrence Holland's three previous World War II air combat
games had all been huge successes for LucasArts), X-Wing achieved what few
subsequent Star Wars games could by being critically acclaimed, embraced by fans
and a financial success. Players assumed the role of a young pilot in the Rebel
Alliance and were given the opportunity to pilot the eponymous X-wing, as well
as the Y-wing, the A-wing, and, eventually, the B-wing starfighters.

X-Wing was developed for LucasArts by the team which would later become Totally
Games with the story created by Lawrence Holland, Edward Kilham, David Wessman
and David Maxwell. The original X-Wing game was released on floppy disk for PCs
running DOS in 1993.

A limited edition version was made available with special packaging and a book
titled The Farlander Papers, which gave the background story of Keyan Farlander,
the player's character, who also featured in the strategy guide for the game.

X-Wing operated on a custom-built graphics engine that used 3D polygons instead
of the bitmaps used by the popular Wing Commander games. Totally Games based the
engine on their earlier World War II flight simulators.

You were the pilot of the X-Wing sitting in the cockpit.  The control panel
showed the laser energy remaining, the shield strength remaining, the type of
ship you were aiming at, laser guides, target sights, throttle and speed
indicator, and two sensor screens (upper left and right), one that was what was
in front of you and one that was in back of you.  You could, of course, fly the
ship, control its yaw-pitch-roll, speed up and slow down, fire lasers, and
transfer power between the laser array and shields.   In X-Wing you selected
missions, were given a mission briefing, and then went out on the mission.  In
addition, the missions were grouped into tours.

<IMG src="OutputImages/xwingGame.jpg" WIDTH=50%>


---

\section game Game Play

\subsection levels Levels and Goals

As mentioned above, this program is an example of computer graphics and not a
game anywhere near the sophistication of X-Ying.  The game has three levels that
automatically shift into each other.  So if you clear level 1 you are moved
directly into level 2 and when that level is complete you immediately advance to
the final level, number 3.  The levels are timed, you have 4 minutes to complete
level 1, 5 minutes for level 2, and 6 minutes for level 3.  In this game you are
a lone Y-Wing pilot who's mission is to rid the galaxy of the evil empire.

<CENTER>
<TABLE BORDER=0>
<TR>
<TD>
<IMG SRC="OutputImages/ywing.png" HEIGHT=200>
</TD>
<TD>
<IMG SRC="OutputImages/tie.png" HEIGHT=200>
</TD>
<TD>
<IMG SRC="OutputImages/vader.png" HEIGHT=200>
</TD>
<TD>
<IMG SRC="OutputImages/drone.png" HEIGHT=200>
</TD>
</TR>
</TABLE>
</CENTER>

- Level 1:  In the first level you are surrounded by 10 tie fighters and 10
Imperial Drones (yes, I made that up). The tie fighters fly around but the
drones are fixed in position.  The goal is to destroy 25 Tie Fighters within the
4 minute time limit.  You may destroy as many drones as you would like as well.
When a drone or tie fighter another one is sent for by the empire and drops out
of light speed into the field.  Each drone is worth 100 points plus a bonus
related to the distance it was from the ship.  So the further the drone is from
the ship the more it is worth. Each tie fighter is worth 250 points plus the
same distance bonus.  In this mode neither the tie fighters nor the drones will
fire at you.

- Level 2: In the second level you are surrounded by 15 tie fighters and 15
Imperial Drones.  The goal is to destroy another 25 Tie Fighters within the 5
minute time limit.  You may destroy as many drones as you would like as well.
When a drone or tie fighter another one is sent for by the empire and drops out
of light speed into the field.  Each drone is worth 100 points plus a distance
bonus. Each tie fighter is worth 250 points plus the same distance bonus. In
this level the tie fighters and drones will fire if they are within your close
range sensor, the sensor on the right.  They will also try to evade you if they
detect that you are within the short range and behind them.

- Level 3: In the third and final level you are surrounded by 20 tie fighters,
20 Imperial Drones, and Darth Vader's ship. The goal is to destroy Vader's ship
and all of the tie fighters and drones within the 6 minute time limit.  Before
Vader's ship is destroyed, when a drone or tie fighter another one is sent for
by the empire and drops out of light speed into the field. In this level, as
with level 2, the tie fighters and drones will fire if they are within your
close range sensor, and will also try to evade you if they detect that you are
within the short range and behind them. After Vader's ship is destroyed no new
drones or fighters will enter the field and your goal is to clear all of them
out.  If you do you will end the game and get a 5000 point bonus.  Vader's ship
is worth 500 points along with the distance bonus.  You also get points for the
amount of power you have left and the extra time you had on the clock for each
level.

The game ends when you have completed level 3, or if your time runs out at any
level, or if your power drops to 0.  You can lose power by over firing the
lasers, get hit by a enemy laser, do a light-speed jump to avoid a situation, or
run into another ship.


\subsection scoring Scoring

Points added to score are as follows,

- Destroying a Drone: 100 points plus distance bonus.
- Destroying a Tie Fighter: 250 points plus distance bonus.
- Destroying a Vader's Tie Fighter: 500 points plus distance bonus.
- Finishing Level 3: 5000 points.
- Power Bonus: 10 points for each percent of power remaining.
- Time Bonus: 10 points for each second not used for each level.

Power loss amounts and replenishing,

- Laser fire at enemy: 0.1% loss, that is, one percent for each 10 shots.
- Being hit by an enemy laser: 5% power loss for each laser hit.
- Hitting an enemy ship: 25% power loss.
- Doing a light-speed jump: 10% power loss.


\subsection gamemodes Game Modes

There are 4 game modes, introduction, game play, game over, and gamepad setup.
The user interface for each of the modes

- Introduction:  The introduction screen displays the ship models and allows you
to select to start a game or go into the gamepad setup, if a gamepad is
connected to your computer.  S will start a game, V D Y T will display the
different ships, X will fire the lasers, G will go into the gamepad setup, and I
will toggle the information on the screen.  In addition, the arrow keys and the
control key will move the ship around so you can see the models from different
vantage points.

<CENTER>
<IMG SRC="OutputImages/IntrroMode.png" HEIGHT=400>
</CENTER>

- Game Play: Of course, playing the game as described above.  The complete list
of user interface options are given below, and the description of the visual
interface is in the next section.

<CENTER>
<IMG SRC="OutputImages/GamePlay001.png" HEIGHT=400>
</CENTER>

- Game Over: When the game ends you will see your score and the high score.

<CENTER>
<IMG SRC="OutputImages/GameOver001.png" HEIGHT=400>
</CENTER>

- Gamepad Setup: In the gamepad setup mode the program will ask you to move a
joystick axis for each operation and press Enter to select the axis.  If you
move the wrong axis you can hit the R key and reselect the axis before pressing
Enter.

<CENTER>
<IMG SRC="OutputImages/GamePad001.png" HEIGHT=400>
</CENTER>


\subsection screen Visual Game Interface and Options

The user interface is broken down into three main areas, the top bar displays
the ship information, the bottom bar displays a 360 view of all enemy ship
locations, and the center is the main game play area.

<CENTER>
<IMG SRC="OutputImages/GamePlay001.png" HEIGHT=400>
</CENTER>

<UL>
<LI>The Top Bar

The top bar displays ship functions and game status.

<UL>
<LI>On the left you have the time remaining for the current level and your
current level. <LI>On the right you have your score and the number of tie
fighter kills. <LI>The middle of the top bar is you ship functions indicators.
<UL>
<LI>From the center to the right is your power indicator.
<LI>Firing lasers, being hit by enemy lasers, colliding with enemy ships, and
light speed jumps will deplete your power.  The power will increase as the game
proceeds.  If the power drops to 0 the game is over. <LI>From the center to the
left is the speed indicator. <LI?The proximity alert is an orange light to the
left of the speed indicator. <LI>The laser hit indicator (when you get hit) is a
yellow light above the speed indicator. <LI>The collision indicator is a red
light below the speed indicator.
</UL>
</UL>

<LI>The Bottom Bar

The bottom bar is a 360 view of all enemy ships around you.  The way you read
this is the horizontal gray line in the middle is the divider between th ships
that are in front of you (on the top) and the ships that are behind you (on the
bottom).  The vertical gray line is your current line of sight.  So ships that
are close to this vertical line are either directly in front of you or directly
behind you.  The further to the left and right they are the more they are to the
side.

<UL>
<LI>The yellow squares indicate tie fighters.
<LI>The white squares indicate drones.
<LI>In level 3, the red square indicates Vader's tie fighter.
<LI>When a sip is behind you its color is dimmed, so the drones are gray and the
tie fighters are dark yellow. <LI>The horizontal gray line in the middle is the
divider between th ships that are in front of you (on the top) and the ships
that are behind you (on the bottom). <LI> The vertical gray line is your current
line of sight.  So ships that are close to this vertical line are either
directly in front of you or directly behind you.  The further to the left and
right they are the more they are to the side. <LI>If a ship is too close to you,
which sets off the proximity alert, its color will change to orange.
</UL>


<LI>Main Game Play Area

The main game play area shows the view of the enemy ships as well as the
targeting cross hairs and the sensor grids in the lower left and right of the
screen.

<UL>
<LI>The cross hairs show where the laser shots will go.  In addition, if either
one of the laser cannons are in line with a ship the cross hairs will change
from blue to red. <LI>The sensor grids are in the lower left and lower right of
the screen.  The long-range grid is on the left and the short-range grid is on
the right.  For both grids, the indicators are the distance the enemy ship is
from the Y-Wing, so ships close to the edge of the circle are far from the ship
and those close to the center of the circle are close to the Y-Wing.  As with
the bottom indicator, the ships above the horizontal gray line are in front of
the ship and those below are behind the ship.  With the sensor arrays, there is
no change in color for ships that are behind you.

<UL>
<LI>The yellow squares indicate tie fighters.
<LI>The white squares indicate drones.
<LI>In level 3, the red square indicates Vader's tie fighter.
<LI>The horizontal gray line in the middle is the divider between th ships that
are in front of you (on the top) and the ships that are behind you (on the
bottom). <LI> The vertical gray line is your current line of sight.  So ships
that are close to this vertical line are either directly in front of you or
directly behind you.  The further to the left and right they are the more they
are to the side. <LI>If a ship is too close to you, which sets off the proximity
alert, its color will change to orange. <LI>The long-range sensor grid is on the
left.  The outside circle contains the entire playing area.  The inside circle
is the range of the short-range sensor. So when a ship in inside the smaller
circle it will show up on the short-range sensor on the right. <LI>The
short-range sensor grid is on the right.  The outside circle contains all the
ships that are close to the Y-Wing.  The inside red circle contains all of the
ships that are too close to the Y-Wing and hence set off the proximity alert.
When a ship is too close it will be displayed in orange on the sensor grid.
</UL>
</UL>
</UL>

The following screen shows a proximity alert.

<CENTER>
<IMG SRC="OutputImages/Prox.png" HEIGHT=400>
</CENTER>

The collision alert is shown below,

<CENTER>
<IMG SRC="OutputImages/Collision.png">
</CENTER>

The laser hit alert and proximity alert are shown below,

<CENTER>
<IMG SRC="OutputImages/LaserHit.png">
</CENTER>

The user interface options for game play are listed in the next section as well
but here we will go into a little more detail.

<UL>
<LI>Ship View Modes
<UL>
<LI> 1: Sets the camera to the cockpit camera with no viewing of the front of
the ship.  This is the view that is displayed above.  The entire game area is
clear to view the enemy ships. <LI> 2: Sets the camera to the cockpit camera
with a view of the front of the ship.  This view places the front of the ship in
the viewing area.  It is a more realistic view as if you are really in the
cockpit of the Y-Wing. <LI> 3: Sets the camera to the outside camera, front part
of the ship is visible.  This is one of two outside views where you are
positioned outside the Y-Wing fighter. <LI> 4: Sets the camera to the far
outside camera, most of the ship is visible.  This is the second of two outside
views where you are positioned outside the Y-Wing fighter.  This one is further
over and behind the ship.
</UL>
<LI>Keyboard Navigation
<UL>
<LI>The left and right arrow keys adjust the yaw, left and right flight.
<LI>The up and down arrow keys adjust the pitch, climb and descend.
<LI>The A and D keys adjust the roll, left and right rotation of the ship.
<LI>The W and S keys adjust the speed, increasing and decreasing the throttle.
<LI>If either the Shift or Z keys are down the movement, both angular and liner,
are reduced to 1/5 their value.  This helps with more precision flight
adjustments. <LI>L: Does a light-speed jump.  If you get into a lot of trouble
you can do a light speed jump out of the situation. The enemy ships will follow
you but they will drop out of light speed at a safe distance from the Y-Wing,
outside your short-range sensor. <LI>P: Reverses the user interface direction of
the pitch control.  As with a flight simulator, pulling back on the stick (the
down arrow) will adjust the pitch to climb and pushing forward on the stick (up
arrow key) will adjust the pitch to descend.  This option will reverse the pitch
controls.
</UL>
<LI>Keyboard Options
<UL>
<LI>The Space bar or X key will fire the laser.  Laser fire with the Y-Wing and
the enemy ships is timed with an appropriate delay. <LI>M: Toggles the mute of
the sound. <LI>T: Toggles the display of the targeting spheres around the enemy
ships.  Each ship has a sphere around them that determines if they are hit by a
laser or collide with the Y-Wing.  This option will show and hide these
targeting spheres. <LI>Y: Toggles the cross-hairs. <LI>V: Toggles the vertical
synchronization of the display.  This option has nothing to do with playing the
game. When this is enabled, the default, the system will drop the frame rate to
the refresh rate of your system, most likely 60 frames per second.  When this
option is disabled the system will run at its maximum graphical speed. Some
systems will respond better to a higher frame rate and others will respond
better in a synchronized mode.
</UL>
<LI>Gamepad Navigation:
The user can alter the controls for the gamepad using the Gamepad Setup from the
information screen.  In default mode, the pad works as follows. <UL> <LI>The
right joystick controls the yaw (side to side) and pitch (up and down). <LI>The
left joystick controls the roll (side to side) and the ship speed (up and down).
<LI>Any button that is pressed will fire the laser.
<LI>If the POV axes are moved at all the angular and linear movement amounts
drop to 1/5 their value, so to give the user the ability for more precision
flying.
</UL>
</UL>


---

\section options User Interface

\subsection keyboard Keyboard Interface

\subsubsection keyboardintro Introduction Mode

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
- The Space or X keys fire the laser for the displayed ship.

If no modifier keys are pressed:

- Left: Increases the camera's theta value.
- Right: Decreases the camera's theta value.
- Up: Increases the camera's psi value.
- Down: Decreases the camera's psi value.

If the control or Z key is down:

- Up: Decreases the camera's radius.
- Down: Increases the camera's radius.

\subsubsection keyboardgameplay Game Play Mode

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
- If either the Shift or Z keys are down the angular speed is increased.  This
helps to quickly position the ship.
- The left and right arrow keys adjust the yaw.
- The up and down arrow keys adjust the pitch.
- The A and D keys adjust the roll,
- The W and S keys adjust the speed.
- The Space or X keys fire the laser.

\subsubsection keyboardgameover Game Over Mode

If the game state is in game over mode.

- Escape: Closes the program.
- F10: Saves a screen shot of the graphics window to a png file.
- V: Toggles the vertical synchronization of the display.  Some systems will
respond better to a higher frame rate.
- S: Starts the game.

\subsubsection keyboardgamepadsetup Gamepad Setup Mode

If the game state is in gamepad setup mode.

- F10: Saves a screen shot of the graphics window to a png file.
- R: Resets the selection of the current axis.
- Enter: Selects the current axis for the current option.


\subsection gamepad Gamepad Interface

Although the user can change the operation of the joysticks on the gamepad, the
normal mode of operation is the right joystick controls the yaw (side to side)
and pitch (up and down).  The left joystick controls the roll (side to side) and
the ship speed (up and down).  Any button that is pressed will fire the laser.
Angular movement amounts are determined by the joystick axes positions.  The
further these are to the extremes the faster the angular movement.


---

\section credits Model Credits

All of the models used in this program were taken from https://free3d.com.  The
copyrights for the Y-Wing, Tie Fighter, and Vader's Tie Fighter are owned by
Disney/LucasFilm.  The contributors of the models were,

- Tie Fighter: Glenn Campbell (ideastudio)
- Y-Wing: Glenn Campbell (ideastudio)
- Vader's Tie Fighter: (storque12) No real name was given.
- Imperial Drone (really a satellite): Alican Saygın  (alicansaygin)

All licenses are personal use only licenses.


---

\section copyright Copyright

\author    Don Spickler
\version   1.1
\date      6/18/2018
\copyright 2018


---

\section license License

GNU Public License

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
\brief Main driver for the program.

This is the main program driver that sets up the graphics engine and links it to
the user interface processor.

\author    Don Spickler
\version   1.1
\date      6/18/2018

*/

/**
\brief The Main function, program entry point.

\return Standard EXIT_SUCCESS return on successful run.

The main function, responsible for initializing OpenGL and setting up the SFML
interface for OpenGL.

*/

int main() {
  //  Program setup variables.
  std::string programTitle = "Y-Wing-ish";
  GLint MinMajor = 3;
  GLint MinMinor = 3;
  GLint WindowWidth = 1200;
  GLint WindowHeight = 800;
  bool DisplayInfo = true;

  //  Other variables
  GLint major;
  GLint minor;
  sf::Clock clock;
  sf::Time time = clock.restart();
  long framecount = 0;

  // Try core context of 10.10 (too advanced) and see what card will resort to.
  // For setting up OpenGL, GLEW, and check versions.
  sf::RenderWindow window(
      sf::VideoMode(WindowWidth, WindowHeight), "OpenGL Setup",
      sf::Style::Default,
      sf::ContextSettings(24, 8, 4, 10, 10, sf::ContextSettings::Core));

  window.setVisible(false);

#ifndef __APPLE__
  // Turn on GLEW for Windows and Linux.
  glewExperimental = true;
  if (glewInit()) {
    std::cerr << "\nUnable to initialize GLEW ... exiting. \n";
    exit(EXIT_FAILURE);
  }
#endif // __APPLE__

  //  Get major and minor OpenGL version from graphics card.
  glGetIntegerv(GL_MAJOR_VERSION, &major);
  glGetIntegerv(GL_MINOR_VERSION, &minor);

  //  Check card version to minimum required version.
  bool versionOK = true;
  if (major < MinMajor)
    versionOK = false;
  else if (major == MinMajor && minor < MinMinor)
    versionOK = false;

  if (!versionOK) {
    std::cerr << "\nGraphics card OpenGL version is " << major << "." << minor
              << std::endl;
    std::cerr << "Program required OpenGL version is " << MinMajor << "."
              << MinMinor << std::endl;
    std::cerr << "Exiting\n";
    exit(EXIT_FAILURE);
  }

  //  Output OpenGL version to the console window.
  if (DisplayInfo) {
    std::cout << "\n";
    std::cout << "Version  = " << glGetString(GL_VERSION) << "\n";
    std::cout << "Major    = " << major << "\n";
    std::cout << "Minor    = " << minor << "\n";
    std::cout << "Vendor   = " << glGetString(GL_VENDOR) << "\n";
    std::cout << "Renderer = " << glGetString(GL_RENDERER) << "\n";
    std::cout << "\n";
  }
  //  Close setup window and context.
  window.close();

  //  Create graphics engine.
  GraphicsEngine ge(programTitle, major, minor, WindowWidth, WindowHeight);
  UI ui(&ge);

  // Start the Game/GUI loop
  while (ge.isOpen()) {
    // Call the display function to do the OpenGL rendering.
    ge.display();

    // Process any events.
    ui.processEvents();

    //  Increment frame counts
    framecount++;

    //  Get Elapsed Time
    float timesec = clock.getElapsedTime().asSeconds();
    char titlebar[1000];

    //  If another second has elapsed, display the FPS and total FPS.
    if (timesec > 1.0) {
      float fps = framecount / timesec;
      sprintf(titlebar, "%s     FPS: %.2f", programTitle.c_str(), fps);
      ge.setTitle(titlebar);
      time = clock.restart();
      framecount = 0;
    }
  }

  return EXIT_SUCCESS;
}
