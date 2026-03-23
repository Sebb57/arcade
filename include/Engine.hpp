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
#include <memory>

namespace arcade {
    enum Status {
        Running,
        Stopped
    };

    class Engine {
        Status _status = Status::Running;

        std::shared_ptr<IGame> _game;
        std::shared_ptr<IGraphic> _graphic;
        std::shared_ptr<GameMenu> _menu;

        public:
            void startEngine();
            void stopEngine();

            void tick();

            void switchToMenu();
            void switchGame();
            void switchGraphic();

            bool isAlive() const noexcept { return this->_status != Status::Stopped; }
    };
}

#endif /* ENGINE_HPP_ */
