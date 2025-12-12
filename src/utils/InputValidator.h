#ifndef INPUT_VALIDATOR_H
#define INPUT_VALIDATOR_H

#include <string>
#include <iostream>
#include <limits>
#include <climits>

class InputValidator
{
public:
  // Validate and get integer input
  static int getIntInput(const std::string &prompt, int min = INT_MIN, int max = INT_MAX);

  // Validate and get double input
  static double getDoubleInput(const std::string &prompt, double min = 0.0);

  // Validate and get string input (non-empty)
  static std::string getStringInput(const std::string &prompt);

  // Get yes/no confirmation
  static bool getConfirmation(const std::string &prompt);

  // Clear input buffer
  static void clearInputBuffer();
};

#endif
