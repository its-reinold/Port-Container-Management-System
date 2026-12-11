#ifndef INPUT_HPP
#define INPUT_HPP

#include <cstddef>
#include <string>

bool readRequiredText(const std::string& prompt,
                      std::string& output,
                      std::size_t maximumLength = 120U);
bool readIntInRange(const std::string& prompt, int minimum, int maximum, int& output);
bool readPositiveFloat(const std::string& prompt,
                       float& output,
                       double maximum = 1000000.0);
bool readYesNo(const std::string& prompt, bool& output);

#endif
