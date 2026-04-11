/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** main.cpp
*/

#include <iostream>
#include <string>
#include "constants.hpp"
#include "Engine.hpp"
#include "score.hpp"

static bool isSharedLibraryPath(const std::string& path)
{
    const std::string suffix = ".so";

    if (path.size() < suffix.size())
        return false;
    return path.compare(path.size() - suffix.size(), suffix.size(), suffix) == 0;
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        std::cerr << "Usage: ./arcade ./lib/graphic_lib.so" << std::endl;
        return FAILURE;
    }

    const std::string libraryPath = argv[1];

    if (!isSharedLibraryPath(libraryPath)) {
        std::cerr << "Error: argument must be a path inside ./lib/ ending with .so" << std::endl;
        return FAILURE;
    }

    try {
        arcade::Engine engine(libraryPath);
        
        engine.saveUsername(arcade::selectUsername());
        engine.startEngine();
    } catch (const std::exception& exception) {
        std::cerr << exception.what() << std::endl;
        return FAILURE;
    }

    return SUCCESS;
}
