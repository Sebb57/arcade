/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** AGame.hpp
*/

#pragma once
#ifndef AGAME_HPP_
    #define AGAME_HPP_

#include "IGame.hpp"
#include <memory>

    #define TYPE_GAME 2

namespace arcade {
    class Engine;

    class AGame : public IGame {
        protected:
            std::weak_ptr<IGraphic> _graphic;
            Engine& _engine;

        public:
            AGame(Engine& engine) noexcept : _engine(engine) {}
            ~AGame() = default;

            void setGraphic(std::shared_ptr<IGraphic> graphic) final { this->_graphic = graphic; }
    };
}

#endif /* AGAME_HPP_ */
