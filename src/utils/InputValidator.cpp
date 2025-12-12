#include "InputValidator.h"

int InputValidator::getIntInput(const std::string &prompt, int min, int max)
{
  int value;
  while (true)
  {
    std::cout << prompt;
    std::cin >> value;

    // check if input valid
    if (std::cin.fail())
    {
      std::cin.clear();
      clearInputBuffer();
      std::cout << "Invalid input! Please enter a number.\n";
      continue;
    }

    // check range
    if (value < min || value > max)
    {
      std::cout << "Input out of range! Please enter a value between "
                << min << " and " << max << ".\n";
      continue;
    }

    clearInputBuffer();
    return value;
  }
}

double InputValidator::getDoubleInput(const std::string &prompt, double min)
{
  double value;
  while (true)
  {
    std::cout << prompt;
    std::cin >> value;

    if (std::cin.fail())
    {
      std::cin.clear();
      clearInputBuffer();
      std::cout << "Invalid input! Please enter a number.\n";
      continue;
    }

    if (value < min)
    {
      std::cout << "Input must be at least " << min << ".\n";
      continue;
    }

    clearInputBuffer();
    return value;
  }
}

std::string InputValidator::getStringInput(const std::string &prompt)
{
  std::string value;
  while (true)
  {
    std::cout << prompt;
    std::getline(std::cin, value);

    // cek kalo string kosong
    if (!value.empty())
    {
      return value;
    }

    std::cout << "Input cannot be empty!\n";
  }
}

bool InputValidator::getConfirmation(const std::string &prompt)
{
  char response;
  std::cout << prompt << " (y/n): ";
  std::cin >> response;
  clearInputBuffer();
  return (response == 'y' || response == 'Y');
}

void InputValidator::clearInputBuffer()
{
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
