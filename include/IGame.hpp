/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** IGame.hpp
*/

#ifndef IGAME_H
    #define IGAME_H

#include "IGraphic.hpp"
#include <cstddef>
#include <memory>

namespace arcade {

    class IGame {
        public:
            virtual void update(long deltaTime) = 0;
            virtual void draw() = 0;
            virtual void setGraphic(std::shared_ptr<arcade::IGraphic> graphic) = 0;

            IGame& operator=(const IGame& object) = delete;
            IGame& operator=(IGame&& object) = delete;

            IGame() = default;
            IGame(const IGame& object) = delete;
            IGame(IGame&& object) = delete;

            virtual ~IGame() = default;
    };

}

#endif /* IGAME_H */
