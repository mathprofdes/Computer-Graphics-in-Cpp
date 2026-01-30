#ifndef SUPPORT_FUNCTIONS_H_
#define SUPPORT_FUNCTIONS_H_

#ifdef __APPLE__
#include <OpenGL/gl3.h>
#else
#include <GL/glew.h>
#endif // __APPLE__

/**
\file SupportFunctions.h
\brief Header file for SupportFunctions.cpp

\author    Don Spickler
\date      3/15/2023

*/

#include <chrono>
#include <iostream>

using namespace std;

#define BUFFER_OFFSET(x) ((const void *)(x))
#define PI 3.14159265358979323846264338328
#define PI_DIV_180 0.0174532925199432957692369076849
#define PI_DIV_180f 0.0174532925199432957692369076849f
#define deg PI_DIV_180
#define degf PI_DIV_180f

string getEpochTimeString(int r = 0);
string getTimeString();
string getTimeStringWStamp(int r = 0);
string getTimeStringNumeric();
string getTimeStringNumericWStamp(int r = 0);
string getScreenShotFilename();

/**
\class VertexInfo

\brief Holds position and color data for each vertex.

*/

struct VertexInfo {
  GLfloat color[4];
  GLfloat vertex[4];
};

#endif
