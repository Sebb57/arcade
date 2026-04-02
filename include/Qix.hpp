/*
** EPITECH PROJECT, 2026
** arcade
** File description:
** Qix.hpp
*/

#ifndef QIX_HPP_
    #define QIX_HPP_

#include "AGame.hpp"
#include "Engine.hpp"
#include "IGraphic.hpp"
#include <array>
#include <chrono>

namespace arcade {
class Qix : public arcade::AGame {
    int _occupiedArea = 0;
    int _sparxsNumber = 2;
    int _remainingLives = 3;
    std::chrono::steady_clock _fuseTime;
    std::chrono::steady_clock _superSparxTime;
    arcade::vector2f _markerCurrentPos = {0.0f, 0.0f};
    arcade::vector2f _markerStartLinePos = {0.0f, 0.0f};
    std::array<arcade::vector2f, 4> _arena {{
        {0.1f, 0.1f},
        {0.9f, 0.1f},
        {0.1f, 0.9f},
        {0.9f, 0.9f}
    }};

    public:
        Qix(Engine& engine) : arcade::AGame(engine) {} 
        ~Qix() = default;

        void update(long deltaTime) final;
        void draw() final;

};
}

#endif /* QIX_HPP_ */

