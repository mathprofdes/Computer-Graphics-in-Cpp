#ifndef GRAPHICSENGINE_H_INCLUDED
#define GRAPHICSENGINE_H_INCLUDED

#ifdef __APPLE__
#include <OpenGL/gl3.h>
#include <OpenGL/glu.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/OpenGL.hpp>
#include <SFML/System.hpp>

#include <fstream>
#include <iostream>
#include <stdio.h>
#include <string>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Box.h"
#include "Explosion.h"
#include "ExplosionInfo.h"
#include "Laser.h"
#include "LaserInfo.h"
#include "Light.h"
#include "Line2D.h"
#include "LoadShaders.h"
#include "Material.h"
#include "MaterialPresets.h"
#include "Models.h"
#include "ObjModel.h"
#include "Polygon.h"
#include "ShipNavInfo.h"
#include "SphericalCamera.h"
#include "SupportFunctions.h"
#include "TextRendererTTF.h"
#include "YPRCamera.h"

/**
\file GraphicsEngine.h
\brief Header file for GraphicsEngine.cpp

\author    Don Spickler
\version   1.1
\date      6/18/2018

*/

/**
\class EnemyShipRelativeLocation

\brief The EnemyShipRelativeLocation struct holds the position and distance from
the YWing (player) in the coordinates relative to the view, up, and right
vectors for the YWing.

*/

struct EnemyShipRelativeLocation {
  glm::vec4 position;
  float distance;
};

/**
\class GraphicsEngine

\brief The GraphicsEngine class is an extension of sf::RenderWindow which
handles all of the graphics rendering in the program.

*/

class GraphicsEngine : public sf::RenderWindow {
private:
  int sscount; ///< Screenshot count to be appended to the screenshot filename.
  bool TargetingSpheresOn; ///< Determines if the program will draw the
                           ///< targeting spheres.
  bool CrossHairsOn; ///< Determines if the program will draw the targeting
                     ///< cross hairs on the screen.
  bool OnTarget;  ///< Determines if there is a ship in the line of fire.  Used
                  ///< for the color of the cross hairs.
  bool proxalarm; ///< Determines if the program will display the proximity
                  ///< alarm.
  bool collision; ///< True if a collision has occurred.
  bool laserHit;  ///< True if the YWing was hit by a laser.
  float collisionTime;  ///< Used for the timer of the collision alarm.
  float laserHitTime;   ///< Used for the timer of the laser hit alarm.
  float levelStartTime; ///< Start time for each level, used for the countdown
                        ///< timer.

  bool displayInfoOn;  ///< During the introductory screen, determines if the
                       ///< ship information is displayed.
  bool EnteringLevel3; ///< Flag for doing the level 3 transition only once.
  bool EnteringLevel2; ///< Flag for doing the level 2 transition only once.

  int extraTime; ///< Accumulator for the amount of time not used.  Added to the
                 ///< final score.
  bool SetVS;    ///< Toggle for using the vertical synchronization.
  int HighScore; ///< High score read from the high score file.
  bool newHighScore; ///< True if the player earns a new high score.  Used i the
                     ///< display at the end of the game.

  float ywingMaxVel; ///< Maximum velocity of the YWing fighter.
  int GameState;     ///< Game state, intro, playing, game over, game pad setup.
  int tiekills;      ///< Number of tie fighter kills.
  int GameLevel;     ///< Game play level.

  GLuint program;           ///< ID of the shader program.
  GLuint CMprogram;         ///< ID of the cube map shader program.
  GLuint program2DPass;     ///< ID of the 2D pass-through shader program.
  GLuint explosionProgram;  ///< ID of the explosion shader program.
  GLuint YwingPlansProgram; ///< ID of the plans shader program for the YWing.
  GLuint
      TiePlansProgram; ///< ID of the plans shader program for the Tie Fighter.
  GLuint VaderPlansProgram; ///< ID of the plans shader program for the Vader
                            ///< Tie Fighter.
  GLuint LaserProgram;      ///< ID of the shader program for the laser.

  float YwingPlansAspectRatio; ///< Aspect ratio for the plans plane for the
                               ///< YWing.
  float TiePlansAspectRatio;   ///< Aspect ratio for the plans plane for the Tie
                               ///< Fighter.
  float VaderPlansAspectRatio; ///< Aspect ratio for the plans plane for the
                               ///< Vader Tie Fighter.

  sf::Clock
      GameClock; ///< Clock tracking the amount of time the game is in progress.
  int score;     ///< Score for the game.
  int drawShipDisplay; ///< The number of the ship to be displayed in the intro
                       ///< screen.

  SphericalCamera sphcamera; ///< Spherical Camera
  int CameraNumber; ///< Camera number 1 = spherical, 2 = yaw-pitch-roll, 3 =
                    ///< ship.
  SphericalCamera
      LtPos[10]; ///< Spherical "Camera" to control position of the light.
  Light lt[10];  ///< Light object.

  ObjModel ywingShip; ///< Object wrapper for Wavefront obj file data for YWing.
  ObjModel vaderShip; ///< Object wrapper for Wavefront obj file data for Vaders
                      ///< ship.
  ObjModel probe; ///< Object wrapper for Wavefront obj file data for the Drone.
  ObjModel
      tieShip; ///< Object wrapper for Wavefront obj file data for Tie Fighter.
  ObjModel ywingShipFront; ///< Object wrapper for Wavefront obj file data for
                           ///< front of the YWing.

  Explosion explosion; ///< Explosion object for displaying an explosion.

  Models ProbeTargetSphere; ///< Model for the targeting sphere of the drones.
  Models VaderTargetSphere; ///< Model for the targeting sphere of Vader's ship.
  Models
      TieTargetSphere; ///< Model for the targeting sphere of the Tie Fighter.

  float TieTargetSphereRadius;   ///< Radius of the Tie Fighter target;
  float ProbeTargetSphereRadius; ///< Radius of the drone target;
  float VaderTargetSphereRadius; ///< Radius of the Vader's ship target;

  GLuint CubeMapTexId; ///< Cube Map Texture ID.
  Models CMSphere;     ///< Sphere Object for Cube Map
  Models PlansPlane;   ///< Plane that is used to display the ship plans in the
                       ///< introductory screen.

  Line2D topLine;     ///< Line for the division of the game area and the
                      ///< information panels.
  Line2D bottomLine;  ///< Line for the division of the game area and the
                      ///< information panels.
  Line2D horizonLine; ///< Line for the division between front and back on
                      ///< bottom ship position display.
  Line2D viewLine; ///< Line for the division between left and right on bottom
                   ///< ship position display.
  Line2D crossVertLine; ///< Vertical cross hair line.
  Line2D crossHorzLine; ///< Horizontal cross hair line.
  Box borderBox;        ///< Box outline for the left and right sensor displays.
  Polygon circle; ///< Circle outline for the left and right sensor displays.
  Polygon proxcircle; ///< Circle outline for the proximity sensor displays.
  Polygon proxcirclecomplete; ///< Circle outline for the proximity sensor
                              ///< display in the long-range sensor.

  std::string fragShader;     ///< General fragment shader.
  std::string vertShader;     ///< General vertex shader.
  std::string fragShaderCube; ///< Fragment shader for the cube map.
  std::string vertShaderCube; ///< Vertex shader for the cube map.
  std::string
      fragShader2DPass; ///< Fragment shader for the 2D pass-through shader.
  std::string
      vertShader2DPass; ///< Vertex shader for the 2D pass-through shader.
  std::string LaserFragShader;     ///< Fragment shader for the laser fire.
  std::string LaserVertShader;     ///< Vertex shader for the laser fire.
  std::string ExplosionFragShader; ///< Fragment shader for the explosion.
  std::string ExplosionVertShader; ///< Vertex shader for the explosion.
  std::string ShipPlansFragShader; ///< Fragment shader for the ship plans.
  std::string ShipPlansVertShader; ///< Vertex shader for the ship plans.

  Laser laser;         ///< Laser object for graphing laser fire.
  float PowerLevel;    ///< Ship power level.
  float YWingVelocity; ///< Current velocity of the YWing fighter, as a ratio of
                       ///< the maximum velocity.

  ShipNavInfo ywingInfo;        ///< Navigation information for the YWing.
  ShipNavInfo vaderInfo;        ///< Navigation information for Vader's ship
  ShipNavInfo displayYWingInfo; ///< Navigation information for the YWing in the
                                ///< introductory screen.
  ShipNavInfo displayVaderInfo; ///< Navigation information for the Vader's ship
                                ///< in the introductory screen.
  ShipNavInfo displayTieInfo; ///< Navigation information for the Tie Fighter in
                              ///< the introductory screen.
  ShipNavInfo displayProbeInfo; ///< Navigation information for the Drone in the
                                ///< introductory screen.

  bool
      showVaderShip; ///< Determines if the program should display Vader's ship.

  std::vector<ShipNavInfo>
      probeInfo; ///< Vector of the navigation information for each drone.
  std::vector<ShipNavInfo>
      tieInfo; ///< Vector of the navigation information for each Tie Fighter.
  std::vector<LaserInfo> lasers; ///< Vector of laser information for each laser
                                 ///< blast from the YWing fighter.
  std::vector<LaserInfo> enemylasers; ///< Vector of laser information for each
                                      ///< laser blast from the enemy ships.
  std::vector<ExplosionInfo>
      explosions; ///< Vector of explosion information for each explosion.

  TextRendererTTF text; ///< TextRendererTTF object for graphical text display.

  sf::Sound YWingLaserSound; ///< Laser blast from YWing sound to be played.
  sf::SoundBuffer YWingLaserSoundBuffer; ///< Sound buffer for YWing sound.
  sf::Sound TieLaserSound; ///< Laser blast from Tie Fighter sound to be played.
  sf::SoundBuffer TieLaserSoundBuffer;  ///< Sound buffer for Tie Fighter sound.
  sf::Sound ExplosionSound;             ///< Explosion sound to be played.
  sf::SoundBuffer ExplosionSoundBuffer; ///< Sound buffer for explosion sound.
  sf::Sound WarningSound;               ///< Warning alarm sound to be played.
  sf::SoundBuffer WarningSoundBuffer;   ///< Sound buffer for alarm sound.

  bool muteSound; ///< Determines if sounds are to be played.

  float minAxesValues[6];      ///< Minimum of axis values, for gamepad setup.
  float maxAxesValues[6];      ///< Maximum of axis values, for gamepad setup.
  std::string selectedAxes[4]; ///< Axes selected for gamepad setup.
  int axisSelectionNumber;     ///< Number o the axis selected.
  int selectedJoystick;        ///< Selected axis for gamepad setup.
  std::string AxisLetter; ///< Letter of the selected axis for gamepad setup.

  float Random(float min, float max);
  void printOpenGLErrors();
  void print_GLM_Matrix(glm::mat4 m);
  void print_GLM_Matrix(glm::mat3 m);

public:
  GraphicsEngine(std::string title = "OpenGL Window", GLint MajorVer = 3,
                 GLint MinorVer = 3, int width = 600, int height = 600);
  ~GraphicsEngine();

  void display();
  void displayGamePLay();
  void displayIntro();
  void displayGameOver();
  void displayGamepadSetup();

  void screenshot();
  void resize();
  void setSize(unsigned int, unsigned int);

  GLboolean isSphericalCameraOn();
  void setSphericalCameraOn();
  GLboolean isYPRCameraOn();
  void setYPRCameraOn();
  void setShipCameraOn();
  void setShipOutsideCameraOn();
  void setShipFurtherOutsideCameraOn();
  void setShipCameraWithFrontOn();

  void toggleTargetingSpheres();
  void toggleCrossHairs();
  void toggleSound();

  void loadLight(Light Lt);
  void loadMaterial(Material Mat);

  void turnLightOn();
  void turnLightOff();
  void turnLightOn(std::string name, int i);
  void turnLightOff(std::string name, int i);
  void turnLightsOn(std::string name, int num);
  void turnLightsOff(std::string name, int num);
  void LoadLights(Light Lt[], std::string name, int num);
  void LoadLight(Light Lt, std::string name, int i);

  void addYWingLaser();
  void LightSpeedJump();

  void addEnemyLaser(ShipNavInfo &shipinfo);
  void addDisplayVaderLaser();
  void addTieDisplayLaser();
  void addProbeDisplayLaser();

  void UpdateGame();
  void UpdateDisplay();
  void UpdateGamepadSetup();

  void addYWingVelocity(float amt);
  void addExplosion(glm::vec3 Center, float ScaleStart, float ScaleMax,
                    float Duration, float time);

  void addProbe();
  void addTie();

  int getGameState();
  void setGameState(int gs);

  void StartGame();
  void StartDisplay();
  void StartGamepadSetup();

  void ResetGamepadMaxMin();
  void SelectAxis();

  float TimeLeft();

  void resetShipPosition(ShipNavInfo &ship);

  void setShipDisplay(int sd);
  int getShipDisplay();

  void setVerticalSync();
  void toggleVerticalSync();
  void toggleDisplayInformation();

  SphericalCamera *getLtPos();
  SphericalCamera *getSphericalCamera();
  YPRCamera *getYwingYPR();

  bool updateJoystickAxes; ///< Communicates to the user interface to update the
                           ///< gamepad axes.
  sf::Joystick::Axis
      jaxes[4]; ///< New gamepad axes to use for the user interface.
};

#endif // GRAPHICSENGINE_H_INCLUDED
