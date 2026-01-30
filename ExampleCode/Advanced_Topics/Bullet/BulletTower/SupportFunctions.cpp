#include "SupportFunctions.h"

/**
\file SupportFunctions.cpp
\brief Functions for easier generation of pseudo-random numbers.

\author    Don Spickler
\version   1.2
\date      3/3/2018

*/

/**
\brief Sets the seed of the random number generator to the clock value.

*/

void setSeed() { setSeed(0); }

/**
\brief Sets the seed of the random number generator.

\param s --- The seed of the generator if non-zero and the clock value if 0;

*/

void setSeed(int s) {
  if (s == 0)
    srand((unsigned)time(0));
  else
    srand(s);
}

/**
\brief Returns a pseudo-random double in the interval [0, 1).

*/

double randf() { return (double)rand() / RAND_MAX; }

/**
\brief Returns a pseudo-random double in the interval [lb, ub).

\param lb --- Lower bound on the interval.
\param ub --- Upper bound on the interval.

*/

double randfRange(double lb, double ub) {
  return lb + (ub - lb) * (double)rand() / (double)RAND_MAX;
}

/**
\brief Returns a pseudo-random double in (-inf, inf) which uses a
normal random variate generator with mean m, standard deviation s.

\param m --- The mean.
\param s --- The standard deviation.

*/

double randGauss(double m, double s) {
  double x1, x2, w, y1;
  static double y2;
  static int use_last = 0;

  if (use_last) {
    y1 = y2;
    use_last = 0;
  } else {
    do {
      x1 = 2.0 * randf() - 1.0;
      x2 = 2.0 * randf() - 1.0;
      w = x1 * x1 + x2 * x2;
    } while (w >= 1.0);

    w = sqrt((-2.0 * log(w)) / w);
    y1 = x1 * w;
    y2 = x2 * w;
    use_last = 1;
  }

  return m + y1 * s;
}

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
