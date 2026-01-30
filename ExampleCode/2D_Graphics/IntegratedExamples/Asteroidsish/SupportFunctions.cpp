#include "SupportFunctions.h"

/**
\file SupportFunctions.cpp

\brief A set of support function for the program.

\author    Don Spickler
\version   1.1
\date      Written: 2/17/2016  <BR> Revised: 2/20/2016

*/

/**
\brief Returns a random integer in the range [min, max].

\param min --- Smallest number in the range.

\param max --- Largest number in the range.

\return Random integer in the range [min, max].

*/

int rand(int min, int max)
{
    if (min > max)
    {
        int temp = min;
        min = max;
        max = temp;
    }

    return min + rand() % (max - min + 1);
}

/**
\brief Returns a random float in the range [0, 1).

\return Random float in the range [0, 1).

*/

float frand()
{
    return (float)rand()/RAND_MAX;
}

/**
\brief Returns a random float in the range [min, max).

\param min --- Smallest number in the range.

\param max --- Largest number in the range.

\return Random float in the range [min, max].

*/

float frand(float min, float max)
{
    if (min > max)
    {
        float temp = min;
        min = max;
        max = temp;
    }

    return min + (float)rand()/RAND_MAX*(max - min);
}
