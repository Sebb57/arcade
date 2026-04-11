/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** GameMenu.cpp
*/

#include "IGraphic.hpp"
#include "constants.hpp"
#include "DynamicLibrary.hpp"
#include "Engine.hpp"
#include "GameMenu.hpp"
#include <algorithm>
#include <cstdlib>
#include <dirent.h>
#include <exception>
#include <memory>
#include <string>
#include <random>

static bool endsWith(const std::string& value, const std::string& suffix)
{
    if (value.size() < suffix.size())
        return false;
    return value.compare(value.size() - suffix.size(), suffix.size(), suffix) == 0;
}

static std::string getFileName(const std::string& path)
{
    std::size_t pos = path.find_last_of('/');

    if (pos == std::string::npos)
        return path;
    return path.substr(pos + 1);
}

static bool isGraphicLibrary(const std::string& path)
{
    DynamicLibrary library(path);

    if (!library.type)
        return false;
    return library.type() == TYPE_GRAPHIC;
}

static bool isGameLibrary(const std::string& path)
{
    DynamicLibrary library(path);

    if (!library.type)
        return false;
    return library.type() == TYPE_GAME;
}

arcade::GameMenu::GameMenu(Engine& engine) : AGame(engine)
{
    DIR *directory = opendir("./lib");

    if (!directory)
        return;
    for (dirent *entry = readdir(directory); entry != nullptr; entry = readdir(directory)) {
        std::string path = "./lib/" + std::string(entry->d_name);
        std::string fileName = getFileName(path);

        if (!endsWith(fileName, ".so"))
            continue;
        if (fileName.find("arcade_") != 0)
            continue;
        try {
            if (isGraphicLibrary(path))
                this->_graphicPaths.push_back(path);
            if (isGameLibrary(path))
                this->_gamePaths.push_back(path);
        } catch (const std::exception&) {
        }
    }
    closedir(directory);
    std::sort(this->_gamePaths.begin(), this->_gamePaths.end());
    std::sort(this->_graphicPaths.begin(), this->_graphicPaths.end());
    if (!this->_gamePaths.empty())
        this->_gamePath = this->_gamePaths[0];
    if (!this->_graphicPaths.empty())
        this->_graphicPath = this->_graphicPaths[0];
}

void arcade::GameMenu::update(long deltaTime)
{
    (void) deltaTime;
    std::cout << deltaTime << std::endl;

    std::shared_ptr<arcade::IGraphic> graphic = this->_graphic.lock();
    std::queue<arcade::Event> event;

    if (!graphic || !graphic->isOpen())
        return;
    event = graphic->listen();
    if (event.empty())
        return;
    for(; !event.empty(); event.pop()) {
        if (event.front().type == arcade::EventType::Quit)
            this->_engine.switchToMenu();
        if (event.front().type == arcade::EventType::Key && event.front().status) {
            if (event.front().key == ARCADE_KEY_RESTART) {
                this->_engine.restartGame();
                return;
            }
            switch (event.front().key) {
                case 79:
                case 80:
                    this->_selection = !this->_selection;
                    break;
                case 81:
                    if (this->_selection && this->_graphicIndex + 1 < this->_graphicPaths.size())
                        this->_graphicIndex += 1;
                    if (!this->_selection && this->_gameIndex + 1 < this->_gamePaths.size())
                        this->_gameIndex += 1;
                    break;
                case 82:
                    if (this->_selection && this->_graphicIndex > 0)
                        this->_graphicIndex -= 1;
                    if (!this->_selection && this->_gameIndex > 0)
                        this->_gameIndex -= 1;
                    break;
                case 13:
                    break;
                default:
                    break;
            }
        }
    }
}

void arcade::GameMenu::draw()
{
    std::shared_ptr<arcade::IGraphic> graphic = this->_graphic.lock();
    arcade::rgb color = {255, 255, 255};
    float x = 0.0f;
    float y = 0.0f;
    std::size_t i = 0;

    if (!graphic || !graphic->isOpen())
        return;

    graphic->clear();
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<int> dist(1, 255);
    static std::uniform_int_distribution<int> scaleR(1, 1);
    static std::uniform_int_distribution<int> scaleR1(1, 1);
    static std::uniform_int_distribution<int> scaleR2(1, 1);
    int scaleRo = static_cast<int>(scaleR(gen));
    int scaleR1o = static_cast<int>(scaleR1(gen));
    int scaleR2o = static_cast<int>(scaleR2(gen));
    arcade::rgb randomColor = {
    static_cast<std::uint8_t>(dist(gen)),
    static_cast<std::uint8_t>(dist(gen)),
    static_cast<std::uint8_t>(dist(gen)),
    static_cast<std::uint8_t>(dist(gen))
    };
    std::vector<arcade::vector2f> test;
    test.push_back(arcade::vector2f{0.1, 0.5});
    static int angle = 0;
    static int velocity = 0;
    graphic->drawLine({0.7,0.5}, 0.2, randomColor, angle);
    graphic->drawRectangle({0.1,0.5}, {50, 20}, randomColor, randomColor, true, angle);
    graphic->drawSprite("assets/thanks.png", scaleRo, arcade::vector2f{0,0}, angle);
    // graphic->drawSprite("assets/thanks.png", scaleR1o, arcade::vector2f{0.3,0.6}, angle);
    // graphic->drawSprite("assets/thanks.png", scaleR2o, arcade::vector2f{0.4,0.3}, angle);
    // angle = (angle + velocity) % 360;
    angle += 1;
    velocity++;
    graphic->drawText("Debug game", {0.4f, 0.05f}, {255, 255, 255});
    graphic->drawText("Press ENTER to validate your choice", {0.28f, 0.95f}, {255, 255, 255});

    x = 0.1f;
    y = 0.2f;
    i = 0;
    color = this->_selection == SELECTION_GAME ? arcade::rgb{255, 255, 50} : arcade::rgb{255, 255, 255};
    graphic->drawText("Games:", {x, y - 0.05f}, color);
    for (const std::string& path : this->_gamePaths) {
        if (i == this->_gameIndex) {
            color = {255, 0, 0};
            this->_gamePath = path;
        } else {
            color = {255, 255, 255};
        }
        graphic->drawText(path, {x, y}, color);
        y += 0.05f;
        i += 1;
    }
    if (this->_gamePaths.empty())
        graphic->drawText("No game library", {x, y}, {255, 255, 255});

    x = 0.6f;
    y = 0.2f;
    i = 0;
    color = this->_selection == SELECTION_GRAPHIC ? arcade::rgb{255, 255, 50} : arcade::rgb{255, 255, 255};
    graphic->drawText("Graphics:", {x, y - 0.05f}, color);
    for (const std::string& path : this->_graphicPaths) {
        if (i == this->_graphicIndex) {
            color = {255, 0, 0};
            this->_graphicPath = path;
        } else {
            color = {255, 255, 255};
        }
        graphic->drawText(path, {x, y}, color);
        y += 0.05f;
        i += 1;
    }
    if (this->_graphicPaths.empty())
        graphic->drawText("No graphic library", {x, y}, {255, 255, 255});

    graphic->drawText("Scores:", {0.1f, 0.7f}, {255, 255, 50});
    graphic->drawText("No score yet", {0.1f, 0.75f}, {255, 255, 255});
    graphic->drawText("Player:", {0.6f, 0.7f}, {255, 255, 50});
    graphic->drawText(this->_username, {0.6f, 0.75f}, {255, 255, 255});
    graphic->update();
}

extern "C" {
    std::size_t type()
    {
        return TYPE_GAME;
    }

    arcade::IGame *factory(arcade::Engine& engine)
    {
        return new arcade::GameMenu(engine);
    }
}
