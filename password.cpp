#include <iostream>
#include <random>
#include <chrono>
#include <string>
#include <algorithm>
#include <stdexcept>

std::string generateAdvancedPassword(int length, int min_upper = 2, int min_lower = 2, int min_digit = 2, int min_symbol = 2) {
    // Character sets
    const std::string uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const std::string lowercase = "abcdefghijklmnopqrstuvwxyz";
    const std::string digits = "0123456789";
    const std::string symbols = "!@#$%^&*()_+-=[]{}|;:,.<>?";

    // Ensure password length can accommodate minimum required characters
    int min_length = min_upper + min_lower + min_digit + min_symbol;
    if (length < min_length) {
        throw std::invalid_argument("Password length too short for minimum character requirements.");
    }

    std::string password;

    // Seed the random number generator with a high-resolution clock
    std::random_device rd;
    std::mt19937 engine(rd());

    // Randomly select characters from each set to meet the minimum requirements
    auto addRandomChars = [&](const std::string &charset, int count) {
        std::uniform_int_distribution<> dist(0, charset.size() - 1);
        for (int i = 0; i < count; ++i) {
            password += charset[dist(engine)];
        }
    };

    // Add minimum required characters from each set
    addRandomChars(uppercase, min_upper);
    addRandomChars(lowercase, min_lower);
    addRandomChars(digits, min_digit);
    addRandomChars(symbols, min_symbol);

    // Fill the rest of the password with random characters from all sets
    std::string all_chars = uppercase + lowercase + digits + symbols;
    int remaining_chars = length - password.size();
    addRandomChars(all_chars, remaining_chars);

    // Shuffle the password to randomize character positions
    std::shuffle(password.begin(), password.end(), engine);

    return password;
}

int main() {
    int length;
    std::cout << "Enter the desired length for the password: ";
    std::cin >> length;

    try {
        std::string password = generateAdvancedPassword(length);
        std::cout << "Generated Password: " << password << std::endl;
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}
