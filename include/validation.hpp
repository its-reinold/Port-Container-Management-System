#ifndef VALIDATION_HPP
#define VALIDATION_HPP

#include <string>

std::string trimText(const std::string& value);
std::string toUpperAscii(const std::string& value);
std::string normalizeDisplayText(const std::string& value);
std::string normalizeGroupingKey(const std::string& value);
bool validateContainerNumber(const std::string& rawNumber, std::string& normalized, std::string& reason);
bool validateShipCode(const std::string& rawCode, std::string& normalized, std::string& reason);
int kebutuhanTEU(int ukuranKaki);
bool isPositiveFinite(double value);
bool hampirSama(double left, double right, double epsilon = 0.0001);
std::string formatBeratTon(double value);

#endif
