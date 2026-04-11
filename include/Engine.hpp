/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Engine.hpp
*/

#pragma once
#ifndef ENGINE_HPP_
    #define ENGINE_HPP_

#include "GameMenu.hpp"
#include "IGame.hpp"
#include "IGraphic.hpp"
#include <chrono>
#include <memory>
#include <string>

class DynamicLibrary;

namespace arcade {
    enum Status {
        Running,
        Stopped
    };

    class Engine {
        enum PendingSwitch {
            None,
            Menu,
            Game
        };

        Status _status = Status::Running;
        PendingSwitch _pendingGameSwitch = None;
        bool _pendingGraphicSwitch = false;
        bool _pendingRestartSwitch = false;
        bool _pendingNextGameSwitch = false;
        bool _pendingNextGraphicSwitch = false;
        std::chrono::steady_clock::time_point _lastUpdate;

        std::shared_ptr<IGame> _game;
        std::shared_ptr<IGraphic> _graphic;
        std::shared_ptr<GameMenu> _menu;
        std::shared_ptr<DynamicLibrary> _graphicLib;
        std::shared_ptr<DynamicLibrary> _menuLib;
        std::shared_ptr<DynamicLibrary> _gameLib;
        std::string _graphicPath;
        std::string _menuPath = "./lib/arcade_menu.so";
        std::string _gamePath = "./lib/arcade_menu.so";
        std::string _username = "John Doe";

        void applyPendingSwitches();
        void performSwitchToMenu();
        void performSwitchGame();
        void performSwitchGraphic();
        void performRestartGame();
        void performNextGame();
        void performNextGraphic();
        void loadGameFromPath(const std::string& path);

        public:
            Engine(const std::string& graphicPath);
            ~Engine();

            void startEngine();
            void stopEngine();

            void tick();

            void switchToMenu();
            void switchGame();
            void switchGraphic();
            void restartGame();
            void nextGame();
            void nextGraphic();

            bool isAlive() const noexcept { return this->_status != Status::Stopped; }

            std::string getUsername() { return this->_username; }
            void saveUsername(std::string username) { this->_username = username; }
    };
}

#endif /* ENGINE_HPP_ */
