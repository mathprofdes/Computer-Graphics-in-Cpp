#include "SupportFunctions.h"

/**
\file SupportFunctions.cpp
\brief Implementation od support functions.

\author    Don Spickler
\date      3/15/2023
*/

using namespace std;

/**
\brief Returns the number of nanoseconds since January 1, 1970 as a string.

\param r --- the number of rightmost digits of the time. If r <= 0 (or not
given) the full number of digits is returned.
*/
string getEpochTimeString(int r) {
  string str =
      to_string(chrono::system_clock::now().time_since_epoch().count());
  if (r > 0)
    str = str.substr(str.length() - r);
  return str;
}

/**
\brief Returns a string of the current date and time.
*/
string getTimeString() {
  time_t t = time(nullptr);
  char mbstr[100];
  strftime(mbstr, sizeof(mbstr), "%a_%m_%d_%Y_%H_%M_%S", localtime(&t));
  return mbstr;
}

/**
\brief Returns a string of the current date and time using only numbers.
*/
string getTimeStringNumeric() {
  time_t t = time(nullptr);
  char mbstr[100];
  strftime(mbstr, sizeof(mbstr), "%Y_%m_%d_%H_%M_%S", localtime(&t));
  return mbstr;
}

/**
\brief Returns a string of the current date and time with the end being the
number of nanoseconds since January 1, 1970.

\param r --- the number of rightmost digits of the time. If r <= 0 (or not
given) the full number of digits is returned.
*/
string getTimeStringWStamp(int r) {
  return getTimeString() + "_" + getEpochTimeString(r);
}

/**
\brief Returns a string of the current date and time in numeric form with the
end being the number of nanoseconds since January 1, 1970.

\param r --- the number of rightmost digits of the time. If r <= 0 (or not
given) the full number of digits is returned.
*/
string getTimeStringNumericWStamp(int r) {
  return getTimeStringNumeric() + "_" + getEpochTimeString(r);
}

/**
\brief Returns a string for the filename of a screenshot.

The format of the string is the word "ScreenShot" followed by the numeric date
and time with the last 10 digits of the nanosecond time (seconds and fractions
of a second). The png extension is appended for the system to save the image as
a png file.
*/
string getScreenShotFilename() {
  string str = "ScreenShot_";
  return str + getTimeStringNumeric() + "_" + getEpochTimeString(10) + ".png";
}
