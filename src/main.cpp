#include "application.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        Application application;
        application.run();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Kesalahan fatal yang ditangani: " << error.what() << '\n';
        std::cerr << "Program dihentikan dengan aman. Periksa input dan lingkungan build.\n";
        return 1;
    } catch (...) {
        std::cerr << "Kesalahan fatal tidak dikenal. Program dihentikan.\n";
        return 1;
    }
}
