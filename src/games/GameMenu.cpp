/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** GameMenu.cpp
*/

#include "constants.hpp"
#include "DynamicLibrary.hpp"
#include "Engine.hpp"
#include "GameMenu.hpp"
#include "score.hpp"
#include <algorithm>
#include <dirent.h>
#include <exception>
#include <memory>
#include <string>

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

static bool isGameMenuLibrary(arcade::Engine& engine, const std::string& path)
{
    arcade::IGame *(*factory)(arcade::Engine&) = nullptr;

    try {
        DynamicLibrary library(path);

        if (!library.type || library.type() != TYPE_GAME)
            return false;
        factory = library.loadFunction<arcade::IGame *(*)(arcade::Engine&)>("factory");
        std::shared_ptr<arcade::IGame> game(factory(engine));

        return std::dynamic_pointer_cast<arcade::GameMenu>(game) != nullptr;
    } catch (const std::exception&) {
        return false;
    }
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

std::string arcade::GameMenu::getNextGame(const std::string& currentGame) const noexcept
{
    if (this->_gamePaths.empty())
        return "";

    std::size_t startIndex = 0;

    for (std::size_t i = 0; i < this->_gamePaths.size(); i++) {
        if (this->_gamePaths[i] == currentGame) {
            startIndex = (i + 1) % this->_gamePaths.size();
            break;
        }
    }

    for (std::size_t offset = 0; offset < this->_gamePaths.size(); offset++) {
        const std::string& gamePath = this->_gamePaths[(startIndex + offset) % this->_gamePaths.size()];

        if (gamePath == this->getSelectedGame())
            continue;
        if (isGameMenuLibrary(this->_engine, gamePath))
            continue;
        return gamePath;
    }
    return "";
}

std::string arcade::GameMenu::getNextGraphic(const std::string& currentGraphic) const noexcept
{
    if (this->_graphicPaths.empty())
        return "";

    for (std::size_t i = 0; i < this->_graphicPaths.size(); i++) {
        if (this->_graphicPaths[i] == currentGraphic)
            return this->_graphicPaths[(i + 1) % this->_graphicPaths.size()];
    }
    return this->_graphicPaths[0];
}

void arcade::GameMenu::selectGame(const std::string& gamePath) noexcept
{
    for (std::size_t i = 0; i < this->_gamePaths.size(); i++) {
        if (this->_gamePaths[i] != gamePath)
            continue;
        this->_gameIndex = i;
        this->_gamePath = gamePath;
        return;
    }
}

void arcade::GameMenu::selectGraphic(const std::string& graphicPath) noexcept
{
    for (std::size_t i = 0; i < this->_graphicPaths.size(); i++) {
        if (this->_graphicPaths[i] != graphicPath)
            continue;
        this->_graphicIndex = i;
        this->_graphicPath = graphicPath;
        return;
    }
}

void arcade::GameMenu::update(long deltaTime)
{
    (void) deltaTime;

    std::shared_ptr<arcade::IGraphic> graphic = this->_graphic.lock();
    std::queue<arcade::Event> event;

    if (!graphic || !graphic->isOpen())
        return;
    event = graphic->listen();
    if (event.empty())
        return;
    for(; !event.empty(); event.pop()) {
        if (event.front().type == arcade::EventType::Quit) {
            this->_engine.stopEngine();
            return;
        }
        if (event.front().type == arcade::EventType::Key && event.front().status) {
            if (event.front().key == ARCADE_KEY_ESCAPE) {
                this->_engine.stopEngine();
                return;
            }
            if (event.front().key == ARCADE_KEY_NEXT_GRAPHIC) {
                this->_engine.nextGraphic();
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
                    if (this->_selection)
                        this->_engine.switchGraphic();
                    else
                        this->_engine.switchGame();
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
    graphic->drawText("Arcade Menu", {0.4f, 0.05f}, {255, 255, 255});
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

    x = 0.6;
    y = 0.2;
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

    std::vector<arcade::ScoreEntry> topScores = arcade::ScoreUtils::readTopScores(this->_gamePath, N_HIGHSCORES_SHOWN);

    graphic->drawText("Scores:", {0.1f, 0.7f}, {255, 255, 50});
    if (topScores.empty()) {
        graphic->drawText("No score yet", {0.1f, 0.75f}, {255, 255, 255});
    } else {
        for (std::size_t scoreIndex = 0; scoreIndex < topScores.size(); scoreIndex++) {
            const arcade::ScoreEntry& scoreEntry = topScores[scoreIndex];
            std::string scoreText = std::to_string(scoreIndex + 1) + ". " + scoreEntry.player + ": " + std::to_string(scoreEntry.score);

            graphic->drawText(scoreText, {0.1f, 0.75f + (0.05f * scoreIndex)}, {255, 255, 255});
        }
    }
    graphic->drawText("Player:", {0.6f, 0.7f}, {255, 255, 50});
    graphic->drawText(this->_engine.getUsername(), {0.6f, 0.75f}, {255, 255, 255});
    graphic->update();
}
