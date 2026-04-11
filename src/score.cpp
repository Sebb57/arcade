/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** score.cpp
*/

#include "score.hpp"
#include <string>
#include <algorithm>
#include <cctype>

std::string arcade::selectUsername()
{
    std::string line;

    while (true) {
        std::cout << "Select your username for this session: ";
        if (!std::getline(std::cin, line))
            return "John Doe";
        if (!line.empty() && std::all_of(line.begin(), line.end(), [](unsigned char c) { return std::isalpha(c); })) {
            if (line.length() > 3)
                line = line.substr(0, 3);
            return line;
        }
        std::cout << "Invalid username. Use letters only." << std::endl;
    }
}
