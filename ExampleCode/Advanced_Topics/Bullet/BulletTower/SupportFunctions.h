#ifndef SUPPORTFUNCTIONS_H_INCLUDED
#define SUPPORTFUNCTIONS_H_INCLUDED

#include <chrono>
#include <ctime>
#include <iostream>
#include <math.h>
#include <stdlib.h>

using namespace std;

/**
\file SupportFunctions.h

\brief Header file for SupportFunctions.cpp

\author    Don Spickler
\version   1.1
\date      Written: 4/21/2016  <BR> Revised: 4/21/2016

*/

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

void setSeed();
void setSeed(int s);
double randf();
double randfRange(double lb, double ub);
double randGauss(double m, double s);

#endif // SUPPORTFUNCTIONS_H_INCLUDED
