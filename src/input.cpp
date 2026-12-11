#include "input.hpp"
#include "validation.hpp"

#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

namespace {

enum class LineReadStatus {
    OK,
    TOO_LONG,
    END_OF_INPUT
};

LineReadStatus readBoundedLine(const std::string& prompt,
                               std::string& line,
                               std::size_t maximumLength) {
    std::cout << prompt;
    line.clear();
    bool consumedCharacter = false;
    bool tooLong = false;
    char character = '\0';

    while (std::cin.get(character)) {
        if (character == '\n') {
            break;
        }
        consumedCharacter = true;
        if (line.size() < maximumLength + 1U) {
            line.push_back(character);
        } else {
            tooLong = true;
        }
    }

    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    if (tooLong || line.size() > maximumLength) {
        return LineReadStatus::TOO_LONG;
    }
    if (!consumedCharacter && std::cin.eof()) {
        return LineReadStatus::END_OF_INPUT;
    }
    return LineReadStatus::OK;
}

bool containsTerminalControl(const std::string& value) {
    bool found = false;
    for (unsigned char character : value) {
        if (character < 0x20U || character == 0x7FU) {
            found = true;
        }
    }
    return found;
}

}

bool readRequiredText(const std::string& prompt,
                      std::string& output,
                      std::size_t maximumLength) {
    bool valid = false;
    bool inputClosed = false;
    const std::size_t safeMaximum = (maximumLength > 256U) ? 256U : maximumLength;

    while (!valid && !inputClosed) {
        std::string line;
        const LineReadStatus status = readBoundedLine(prompt, line, safeMaximum);
        if (status == LineReadStatus::END_OF_INPUT) {
            inputClosed = true;
        } else if (status == LineReadStatus::TOO_LONG) {
            std::cout << "Input terlalu panjang. Maksimal " << safeMaximum << " karakter.\n";
        } else {
            line = trimText(line);
            if (line.empty()) {
                std::cout << "Input wajib diisi dan tidak boleh hanya spasi.\n";
            } else if (containsTerminalControl(line)) {
                std::cout << "Input mengandung karakter kontrol yang tidak diizinkan.\n";
            } else {
                output = line;
                valid = true;
            }
        }
    }
    return valid;
}

bool readIntInRange(const std::string& prompt, int minimum, int maximum, int& output) {
    bool valid = false;
    bool inputClosed = false;
    while (!valid && !inputClosed) {
        std::string line;
        const LineReadStatus status = readBoundedLine(prompt, line, 64U);
        if (status == LineReadStatus::END_OF_INPUT) {
            inputClosed = true;
        } else if (status == LineReadStatus::TOO_LONG || containsTerminalControl(line)) {
            std::cout << "Input angka terlalu panjang atau mengandung karakter tidak valid.\n";
        } else {
            std::istringstream stream(line);
            int value = 0;
            char extra = '\0';
            if ((stream >> value) && !(stream >> extra) && value >= minimum && value <= maximum) {
                output = value;
                valid = true;
            } else {
                std::cout << "Masukkan bilangan bulat antara " << minimum << " dan " << maximum << ".\n";
            }
        }
    }
    return valid;
}

bool readPositiveFloat(const std::string& prompt, float& output, double maximum) {
    bool valid = false;
    bool inputClosed = false;
    while (!valid && !inputClosed) {
        std::string line;
        const LineReadStatus status = readBoundedLine(prompt, line, 64U);
        if (status == LineReadStatus::END_OF_INPUT) {
            inputClosed = true;
        } else if (status == LineReadStatus::TOO_LONG || containsTerminalControl(line)) {
            std::cout << "Input angka terlalu panjang atau mengandung karakter tidak valid.\n";
        } else {
            std::istringstream stream(line);
            double value = 0.0;
            char extra = '\0';
            if ((stream >> value) && !(stream >> extra) && std::isfinite(value) &&
                value > 0.0 && value <= maximum) {
                const float converted = static_cast<float>(value);
                if (std::isfinite(converted) && converted > 0.0F) {
                    output = converted;
                    valid = true;
                } else {
                    std::cout << "Angka terlalu kecil untuk direpresentasikan sebagai berat positif.\n";
                }
            } else {
                std::cout << "Masukkan angka desimal lebih besar dari 0 dan maksimal "
                          << maximum << ". Gunakan titik untuk desimal.\n";
            }
        }
    }
    return valid;
}

bool readYesNo(const std::string& prompt, bool& output) {
    bool valid = false;
    bool inputClosed = false;
    while (!valid && !inputClosed) {
        std::string line;
        const LineReadStatus status = readBoundedLine(prompt, line, 16U);
        if (status == LineReadStatus::END_OF_INPUT) {
            inputClosed = true;
        } else if (status == LineReadStatus::TOO_LONG || containsTerminalControl(line)) {
            std::cout << "Jawaban terlalu panjang atau tidak valid. Gunakan Y/Ya atau T/Tidak.\n";
        } else {
            const std::string answer = toUpperAscii(trimText(line));
            if (answer == "Y" || answer == "YA" || answer == "YES") {
                output = true;
                valid = true;
            } else if (answer == "T" || answer == "TIDAK" || answer == "NO" || answer == "N") {
                output = false;
                valid = true;
            } else {
                std::cout << "Jawab Y/Ya atau T/Tidak.\n";
            }
        }
    }
    return valid;
}
