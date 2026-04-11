/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Engine.cpp
*/

#include "Engine.hpp"
#include "DynamicLibrary.hpp"
#include "constants.hpp"
#include <chrono>
#include <exception>
#include <memory>
#include <string>
#include <thread>

    #define GRAPHIC 0
    #define GAME 2

static std::shared_ptr<arcade::IGraphic> loadGraphic(arcade::Engine& engine, DynamicLibrary& library)
{
    arcade::IGraphic *(*factory)(arcade::Engine&) = library.loadFunction<arcade::IGraphic *(*)(arcade::Engine&)>("factory");

    return std::shared_ptr<arcade::IGraphic>(factory(engine));
}

static std::shared_ptr<arcade::IGame> loadGame(arcade::Engine& engine, DynamicLibrary& library)
{
    arcade::IGame *(*factory)(arcade::Engine&) = library.loadFunction<arcade::IGame *(*)(arcade::Engine&)>("factory");

    return std::shared_ptr<arcade::IGame>(factory(engine));
}

arcade::Engine::Engine(const std::string& graphicPath) : _graphicPath(graphicPath)
{
    this->_menu = std::make_shared<GameMenu>(*this);
    this->_game = this->_menu;

    this->_graphicLib = std::make_shared<DynamicLibrary>(graphicPath);
    if (!this->_graphicLib->type || this->_graphicLib->type() != GRAPHIC)
        throw DynamicLibrary::NotGraphicalLibrary(graphicPath);
    this->_graphic = loadGraphic(*this, *this->_graphicLib);
    this->_game->setGraphic(this->_graphic);
    this->_lastUpdate = std::chrono::steady_clock::now();
}

arcade::Engine::~Engine()
{
    if (this->_graphic && this->_graphic->isOpen())
        this->_graphic->close();
    this->_game.reset();
    this->_menu.reset();
    this->_graphic.reset();
    this->_menuLib.reset();
    this->_gameLib.reset();
    this->_graphicLib.reset();
}

void arcade::Engine::startEngine()
{
    this->_status = Running;
    if (!this->_graphic->isOpen())
        this->_graphic->open();
    while (this->isAlive() && this->_graphic->isOpen())
        this->tick();
}

void arcade::Engine::stopEngine()
{
    this->_status = Stopped;
    if (this->_graphic && this->_graphic->isOpen())
        this->_graphic->close();
}

void arcade::Engine::tick()
{
    if (!this->_game)
        return;
    if ((this->_lastUpdate + std::chrono::milliseconds(1000 / FPS_LIMIT)) > std::chrono::steady_clock::now())
        return;

    this->_game->update((std::chrono::steady_clock::now() - this->_lastUpdate).count());
    this->_lastUpdate = std::chrono::steady_clock::now();
    this->applyPendingSwitches();
    if (!this->_game)
        return;
    this->_game->draw();
}

void arcade::Engine::switchToMenu()
{
    this->_pendingGameSwitch = Menu;
}

void arcade::Engine::switchGame()
{
    this->_pendingGameSwitch = Game;
}

void arcade::Engine::switchGraphic()
{
    this->_pendingGraphicSwitch = true;
}

void arcade::Engine::restartGame()
{
    this->_pendingRestartSwitch = true;
}

void arcade::Engine::nextGame()
{
    this->_pendingNextGameSwitch = true;
}

void arcade::Engine::nextGraphic()
{
    this->_pendingNextGraphicSwitch = true;
}

void arcade::Engine::applyPendingSwitches()
{
    PendingSwitch pendingGameSwitch = this->_pendingGameSwitch;
    bool pendingGraphicSwitch = this->_pendingGraphicSwitch;
    bool pendingRestartSwitch = this->_pendingRestartSwitch;
    bool pendingNextGameSwitch = this->_pendingNextGameSwitch;
    bool pendingNextGraphicSwitch = this->_pendingNextGraphicSwitch;

    this->_pendingGameSwitch = None;
    this->_pendingGraphicSwitch = false;
    this->_pendingRestartSwitch = false;
    this->_pendingNextGameSwitch = false;
    this->_pendingNextGraphicSwitch = false;
    if (pendingGameSwitch == Menu)
        this->performSwitchToMenu();
    else if (pendingGameSwitch == Game)
        this->performSwitchGame();
    if (pendingRestartSwitch)
        this->performRestartGame();
    if (pendingNextGameSwitch)
        this->performNextGame();
    if (pendingNextGraphicSwitch)
        this->performNextGraphic();
    if (pendingGraphicSwitch)
        this->performSwitchGraphic();
}

void arcade::Engine::performSwitchToMenu()
{
    this->_game = this->_menu;
    this->_gameLib = this->_menuLib;
    this->_gamePath = this->_menuPath;
    this->_game->setGraphic(this->_graphic);
}

void arcade::Engine::performSwitchGame()
{
    std::string path = this->_menu->getSelectedGame();

    if (path.empty())
        return;
    this->loadGameFromPath(path);
}

void arcade::Engine::loadGameFromPath(const std::string& path)
{
    std::shared_ptr<DynamicLibrary> library;
    std::shared_ptr<IGame> game;

    try {
        library = std::make_shared<DynamicLibrary>(path);
        if (!library->type || library->type() != GAME)
            return;
        game = loadGame(*this, *library);
        game->setGraphic(this->_graphic);
        if (std::shared_ptr<GameMenu> menu = std::dynamic_pointer_cast<GameMenu>(game)) {
            this->_menu = menu;
            this->_menuLib = library;
            this->_menuPath = path;
        }
        this->_game = game;
        this->_gameLib = library;
        this->_gamePath = path;
    } catch (const std::exception&) {
        this->performSwitchToMenu();
    }
}

void arcade::Engine::performSwitchGraphic()
{
    std::string path = this->_menu->getSelectedGraphic();
    bool wasOpen = this->_graphic && this->_graphic->isOpen();

    if (path.empty() || path == this->_graphicPath)
        return;
    try {
        std::shared_ptr<DynamicLibrary> library = std::make_shared<DynamicLibrary>(path);
        std::shared_ptr<IGraphic> graphic;

        if (!library->type || library->type() != GRAPHIC)
            return;
        graphic = loadGraphic(*this, *library);
        if (wasOpen)
            this->_graphic->close();
        this->_graphic = graphic;
        this->_game->setGraphic(this->_graphic);
        this->_graphicLib = library;
        this->_graphicPath = path;
        if (wasOpen)
            this->_graphic->open();
    } catch (const std::exception&) {
    }
}

void arcade::Engine::performRestartGame()
{
    std::string currentPath = this->_gamePath;

    if (currentPath.empty())
        return;
    if (currentPath == this->_menuPath) {
        this->performSwitchToMenu();
        return;
    }
    this->loadGameFromPath(currentPath);
}

void arcade::Engine::performNextGame()
{
    std::string nextPath;

    if (!this->_menu)
        return;
    nextPath = this->_menu->getNextGame(this->_gamePath);
    if (nextPath.empty())
        return;
    this->_menu->selectGame(nextPath);
    this->loadGameFromPath(nextPath);
}

void arcade::Engine::performNextGraphic()
{
    std::string nextPath;

    if (!this->_menu)
        return;
    nextPath = this->_menu->getNextGraphic(this->_graphicPath);
    if (nextPath.empty())
        return;
    this->_menu->selectGraphic(nextPath);
    this->performSwitchGraphic();
}
