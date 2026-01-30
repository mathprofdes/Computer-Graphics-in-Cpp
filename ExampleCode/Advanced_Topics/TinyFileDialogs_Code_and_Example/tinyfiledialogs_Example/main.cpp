#include "tinyfiledialogs.h"
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string>

using namespace std;

int main(void) {
  tinyfd_beep();

  tinyfd_messageBox("Notification About to Happen...",
                    "After this a a notification will pop up.", "ok", "info",
                    1);

  tinyfd_notifyPopup("tinyfiledialogs", "You have been notified.", "info");

  tinyfd_messageBox("Notification Over", "Moving on...", "ok", "info", 1);

  char *result = tinyfd_inputBox(
      "Input a message...", "Input: ", "In case you need something to say.");

  if (result)
    tinyfd_messageBox("Input", result, "ok", "info", 1);
  else
    tinyfd_messageBox("Input Canceled", "You canceled the input.", "ok", "info",
                      1);

  result = tinyfd_inputBox("Input Password", "Password: ", NULL);

  if (result)
    tinyfd_messageBox("Input", result, "ok", "info", 1);
  else
    tinyfd_messageBox("Input Canceled", "You canceled the input.", "ok", "info",
                      1);

  char const *lFilterPatterns[3] = {"*.png", "*.jpg", "*.txt"};
  result = tinyfd_openFileDialog("Open a File", NULL, 3, lFilterPatterns,
                                 "PNG Files, JPG Files, Text Files", 0);

  if (result)
    tinyfd_messageBox("Input", result, "ok", "info", 1);
  else
    tinyfd_messageBox("Input Canceled", "You canceled the input.", "ok", "info",
                      1);

  result = tinyfd_selectFolderDialog("Select a Folder", NULL);

  if (result)
    tinyfd_messageBox("Input", result, "ok", "info", 1);
  else
    tinyfd_messageBox("Input Canceled", "You canceled the input.", "ok", "info",
                      1);

  char const *SaveFilterPatterns[1] = {"*.cpp"};
  result = tinyfd_saveFileDialog("Save File", NULL, 1, SaveFilterPatterns,
                                 "C++ Files");

  if (result)
    tinyfd_messageBox("Input", result, "ok", "info", 1);
  else
    tinyfd_messageBox("Input Canceled", "You canceled the input.", "ok", "info",
                      1);

  unsigned char lDefaultRGB[3] = {0, 128, 255};
  unsigned char SelectedColor[3];

  result =
      tinyfd_colorChooser("Choose a Color", NULL, lDefaultRGB, SelectedColor);

  if (result) {
    tinyfd_messageBox("Input", result, "ok", "info", 1);

    int r = (int)SelectedColor[0];
    int g = (int)SelectedColor[1];
    int b = (int)SelectedColor[2];

    sprintf(result, "%d %d %d", r, g, b);

    tinyfd_messageBox("Input", result, "ok", "info", 1);
  } else
    tinyfd_messageBox("Input Canceled", "You canceled the input.", "ok", "info",
                      1);

  return 0;
}

/*
Documentation

void tinyfd_beep();

int tinyfd_notifyPopup(
    char const * aTitle , // NULL or ""
    char const * aMessage , // NULL or "" may contain \n \t
    char const * aIconType ); // "info" "warning" "error"

int tinyfd_messageBox(
    char const * aTitle , // NULL or ""
    char const * aMessage , // NULL or "" may contain \n \t
    char const * aDialogType , // "ok" "okcancel" "yesno" "yesnocancel"
    char const * aIconType , // "info" "warning" "error" "question"
    int aDefaultButton );
        // 0 for cancel/no , 1 for ok/yes , 2 for no in yesnocancel

char const * tinyfd_inputBox(
    char const * aTitle , // NULL or ""
    char const * aMessage , // NULL or "" (\n and \t have no effect)
    char const * aDefaultInput ); // NULL for a passwordBox, "" for an inputbox
        // returns NULL on cancel

char const * tinyfd_saveFileDialog(
    char const * aTitle , // NULL or ""
    char const * aDefaultPathAndFile , // NULL or ""
    int aNumOfFilterPatterns , // 0 (1 in the following example)
    char const * const * aFilterPatterns , // NULL or char const *
lFilterPatterns[1]={"*.txt"}; char const * aSingleFilterDescription ); // NULL
or "text files"
        // returns NULL on cancel

char const * tinyfd_openFileDialog(
    char const * aTitle , // NULL or ""
    char const * aDefaultPathAndFile , // NULL or ""
    int aNumOfFilterPatterns , // 0 (2 in the following example)
    char const * const * aFilterPatterns , // NULL or char const *
lFilterPatterns[2]={"*.png","*.jpg"}; char const * aSingleFilterDescription , //
NULL or "image files" int aAllowMultipleSelects ); // 0
        // in case of multiple files, the separator is |
        // returns NULL on cancel

char const * tinyfd_selectFolderDialog(
    char const * aTitle , // NULL or ""
    char const * aDefaultPath ); // NULL or ""
        // returns NULL on cancel

char const * tinyfd_colorChooser(
    char const * aTitle , // NULL or ""
    char const * aDefaultHexRGB , // NULL or "#FF0000”
    unsigned char const aDefaultRGB[3] , // unsigned char lDefaultRGB[3] = { 0 ,
128 , 255 }; unsigned char aoResultRGB[3] ); // unsigned char lResultRGB[3];
        // returns the hexcolor as a string "#FF0000"
        // aoResultRGB also contains the result
        // aDefaultRGB is used only if aDefaultHexRGB is NULL
        // aDefaultRGB and aoResultRGB can be the same array
        // returns NULL on cancel
*/
