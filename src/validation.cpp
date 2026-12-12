#include "validation.hpp"

#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

std::string trimText(const std::string& value) {
    std::size_t first = 0;
    while (first < value.size() && std::isspace(static_cast<unsigned char>(value[first])) != 0) {
        ++first;
    }

    std::size_t last = value.size();
    while (last > first && std::isspace(static_cast<unsigned char>(value[last - 1])) != 0) {
        --last;
    }

    return value.substr(first, last - first);
}

std::string toUpperAscii(const std::string& value) {
    std::string result = value;
    for (char& character : result) {
        character = static_cast<char>(std::toupper(static_cast<unsigned char>(character)));
    }
    return result;
}

static bool isAsciiWhitespace(unsigned char character) {
    return character == ' ' || character == '\t' || character == '\n' ||
           character == '\r' || character == '\f' || character == '\v';
}

std::string normalizeDisplayText(const std::string& value) {
    std::string result;
    bool pendingSpace = false;
    for (unsigned char character : value) {
        if (isAsciiWhitespace(character)) {
            pendingSpace = !result.empty();
        } else {
            if (pendingSpace) {
                result.push_back(' ');
            }
            pendingSpace = false;
            result.push_back(static_cast<char>(character));
        }
    }
    return result;
}

std::string normalizeGroupingKey(const std::string& value) {
    std::string result = normalizeDisplayText(value);
    for (char& character : result) {
        if (character >= 'a' && character <= 'z') {
            character = static_cast<char>(character - 'a' + 'A');
        }
    }
    return result;
}

static int isoLetterValue(char target) {
    int currentValue = 10;
    int result = -1;
    bool found = false;

    for (char letter = 'A'; letter <= 'Z' && !found; ++letter) {
        if (currentValue % 11 == 0) {
            ++currentValue;
        }
        if (letter == target) {
            result = currentValue;
            found = true;
        } else {
            ++currentValue;
        }
    }

    return result;
}

bool validateShipCode(const std::string& rawCode, std::string& normalized, std::string& reason) {
    normalized = toUpperAscii(trimText(rawCode));
    reason.clear();

    if (normalized.size() < 3U || normalized.size() > 20U) {
        reason = "Kode kapal harus memiliki 3 sampai 20 karakter.";
        return false;
    }

    bool valid = true;
    for (char character : normalized) {
        const bool letter = character >= 'A' && character <= 'Z';
        const bool digit = character >= '0' && character <= '9';
        const bool hyphen = character == '-';
        if (!letter && !digit && !hyphen) {
            valid = false;
        }
    }

    if (!valid || normalized.front() < 'A' || normalized.front() > 'Z' ||
        normalized.back() == '-') {
        reason = "Kode kapal hanya boleh berisi A-Z, 0-9, dan tanda hubung; diawali huruf.";
        return false;
    }
    return true;
}

bool validateContainerNumber(const std::string& rawNumber, std::string& normalized, std::string& reason) {
    normalized = toUpperAscii(trimText(rawNumber));
    reason.clear();

    if (normalized.size() != 11U) {
        reason = "Nomor kontainer harus tepat 11 karakter.";
        return false;
    }

    bool validPrefix = true;
    for (std::size_t index = 0; index < 3U; ++index) {
        if (normalized[index] < 'A' || normalized[index] > 'Z') {
            validPrefix = false;
        }
    }
    if (!validPrefix) {
        reason = "Tiga karakter pertama harus berupa huruf A-Z.";
        return false;
    }

    const char equipmentCategory = normalized[3];
    if (equipmentCategory != 'U' && equipmentCategory != 'J' && equipmentCategory != 'Z') {
        reason = "Karakter keempat harus kategori peralatan U, J, atau Z.";
        return false;
    }

    bool validDigits = true;
    for (std::size_t index = 4U; index < 11U; ++index) {
        if (normalized[index] < '0' || normalized[index] > '9') {
            validDigits = false;
        }
    }
    if (!validDigits) {
        reason = "Enam digit seri dan satu check digit harus berupa angka.";
        return false;
    }

    int weightedSum = 0;
    int weight = 1;
    for (std::size_t index = 0; index < 10U; ++index) {
        int characterValue = 0;
        const char current = normalized[index];
        if (current >= 'A' && current <= 'Z') {
            characterValue = isoLetterValue(current);
        } else {
            characterValue = current - '0';
        }
        weightedSum += characterValue * weight;
        weight *= 2;
    }

    int expectedCheckDigit = weightedSum % 11;
    if (expectedCheckDigit == 10) {
        expectedCheckDigit = 0;
    }

    const int actualCheckDigit = normalized[10] - '0';
    if (actualCheckDigit != expectedCheckDigit) {
        reason = "Check digit tidak cocok. Check digit hasil perhitungan adalah " +
                 std::to_string(expectedCheckDigit) + ".";
        return false;
    }

    return true;
}

int kebutuhanTEU(int ukuranKaki) {
    int result = -1;
    if (ukuranKaki == 20) {
        result = 1;
    } else if (ukuranKaki == 40) {
        result = 2;
    }
    return result;
}

bool isPositiveFinite(double value) {
    return std::isfinite(value) && value > 0.0;
}

bool hampirSama(double left, double right, double epsilon) {
    return std::fabs(left - right) <= epsilon;
}

std::string formatBeratTon(double value) {
    std::ostringstream formatted;
    if (value == 0.0) formatted << "0.00";
    else if (std::isfinite(value) && std::fabs(value) < 0.01)
        formatted << std::setprecision(12) << std::defaultfloat << value;
    else formatted << std::fixed << std::setprecision(2) << value;
    return formatted.str();
}
