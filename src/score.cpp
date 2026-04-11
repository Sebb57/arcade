#include "score.hpp"
#include <string>

std::string arcade::selectUsername()
{
    std::string line;
    std::cout << "Select your username for this session: ";
    if (std::getline(std::cin, line))
        return line;
    return "John Doe";
}
