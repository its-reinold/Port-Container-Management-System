#ifndef INPUT_HPP
#define INPUT_HPP

#include <cstddef>
#include <string>

bool readRequiredText(const std::string& prompt,
                      std::string& output,
                      std::size_t maximumLength = 120U);
bool readIntInRange(const std::string& prompt, int minimum, int maximum, int& output);
bool readPositiveDouble(const std::string& prompt,
                        double& output,
                        double maximum = 30.0);
bool readYesNo(const std::string& prompt, bool& output);

#endif
