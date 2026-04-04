/*
** EPITECH PROJECT, 2026
** arcade
** File description:
** Qix.hpp
*/

#ifndef QIX_HPP_
    #define QIX_HPP_

#define QIX_LENGHT 0.10f

#include "AGame.hpp"
#include "Engine.hpp"
#include "IGraphic.hpp"
#include <array>
#include <chrono>
#include <cstdlib>
#include <queue>
#include <random>
#include <math.h>
#include <algorithm>

namespace arcade {
class Qix : public arcade::AGame {
    int _occupiedArea = 0;
    int _sparxsNumber = 2;
    int _remainingLives = 3;
    std::chrono::steady_clock _fuseTime;
    std::chrono::steady_clock _superSparxTime;
    std::array<arcade::vector2f, 4> _arena {{
        {0.1f, 0.1f},
        {0.9f, 0.1f},
        {0.1f, 0.9f},
        {0.9f, 0.9f}
    }};
    arcade::vector2f _markerCurrentPos = this->_arena[0];
    arcade::vector2f _markerStartLinePos = this->_arena[0];
    bool _dead = false;

    class QixEntity {
        class RandomAngle {
            public:
                static int nextValue() {
                    static std::random_device rd;
                    static std::mt19937 gen(rd());
                    static std::uniform_int_distribution<int> dist(-15, 15);
                    return dist(gen);
                }
        };
        int _qixSize = 6;
        int _timeToNextRGB = 6;
        int _rgbIndex = 0;
        int nextAngle = RandomAngle::nextValue();
        std::tuple<std::queue<arcade::vector2f>, std::queue<int>, std::queue<arcade::rgb>> _qix;
        std::array<arcade::rgb, 3> _colors {{{255, 0, 0}, {0, 255, 0}, {0, 0, 255}}};
        arcade::rgb _currentColor = _colors[_rgbIndex];

        public:
            void updateQix() {
                constexpr float step = 0.01f;
                constexpr float pi = M_PI;

                auto &positions = std::get<0>(_qix);
                auto &angles = std::get<1>(_qix);
                auto &colors = std::get<2>(_qix);

                if (positions.size() >= _qixSize) {
                    positions.pop();
                    angles.pop();
                    colors.pop();
                }

                if (_timeToNextRGB == 0) {
                    _rgbIndex = (_rgbIndex + 1) % 3;
                    _timeToNextRGB = 6;
                    _currentColor = _colors[_rgbIndex];
                }

                arcade::vector2f lastPos;
                if (positions.empty()) {
                    lastPos = {0.5f, 0.5f};
                } else {
                    lastPos = positions.back();
                }

                nextAngle += RandomAngle::nextValue();
                if (nextAngle < 0)
                    nextAngle += 360;
                if (nextAngle >= 360)
                    nextAngle -= 360;

                float rad = nextAngle * pi / 180.0f;
                float dx = std::cos(rad) * step;
                float dy = std::sin(rad) * step;

                arcade::vector2f newPos = {
                    lastPos.x + dx,
                    lastPos.y + dy
                };

                constexpr float minX = 0.1f + QIX_LENGHT / 2;
                constexpr float maxX = 0.9f - QIX_LENGHT / 2;
                constexpr float minY = 0.1f + QIX_LENGHT / 2;
                constexpr float maxY = 0.9f - QIX_LENGHT / 2;

                if (newPos.x < minX || newPos.x > maxX) {
                    nextAngle = 180 - nextAngle;
                    if (nextAngle < 0)
                        nextAngle += 360;
                    if (nextAngle >= 360)
                        nextAngle -= 360;

                    rad = nextAngle * pi / 180.0f;
                    dx = std::cos(rad) * step;
                    dy = std::sin(rad) * step;
                    newPos = {
                        lastPos.x + dx,
                        lastPos.y + dy
                    };
                }

                if (newPos.y < minY || newPos.y > maxY) {
                    nextAngle = 360 - nextAngle;
                    if (nextAngle >= 360)
                        nextAngle -= 360;

                    rad = nextAngle * pi / 180.0f;
                    dx = std::cos(rad) * step;
                    dy = std::sin(rad) * step;
                    newPos = {
                        lastPos.x + dx,
                        lastPos.y + dy
                    };
                }

                if (newPos.x < minX)
                    newPos.x = minX;
                if (newPos.x > maxX)
                    newPos.x = maxX;
                if (newPos.y < minY)
                    newPos.y = minY;
                if (newPos.y > maxY)
                    newPos.y = maxY;

                positions.push(newPos);
                angles.push(nextAngle);
                colors.push(_currentColor);

                _timeToNextRGB -= 1;
            }

            std::tuple<std::queue<arcade::vector2f>, std::queue<int>, std::queue<arcade::rgb>> getQix() {
                return _qix;
            }
    };
    QixEntity _qix;

    float distance(arcade::vector2f a, arcade::vector2f b)
    {
        return std::hypot(b.x - a.x, b.y - a.y);
    }

    float pointSegmentDistance(arcade::vector2f p, arcade::vector2f a, arcade::vector2f b)
    {
        float abx = b.x - a.x;
        float aby = b.y - a.y;
        float apx = p.x - a.x;
        float apy = p.y - a.y;
        float abLenSq = abx * abx + aby * aby;

        if (abLenSq == 0.0f)
            return distance(p, a);
        float t = (apx * abx + apy * aby) / abLenSq;
        t = std::clamp(t, 0.0f, 1.0f);
        arcade::vector2f closest = {
            a.x + t * abx,
            a.y + t * aby
        };
        return distance(p, closest);
    }

    bool qixCollision(arcade::vector2f start, float angleDeg)
    {
        float rad = angleDeg * M_PI / 180.0f;

        arcade::vector2f end = {
            start.x + std::cos(rad) * QIX_LENGHT,
            start.y + std::sin(rad) * QIX_LENGHT
        };
        return pointSegmentDistance(this->_markerCurrentPos, start, end) <= QIX_LENGHT / 2;
    }

    public:
        Qix(Engine& engine) : arcade::AGame(engine) {} 
        ~Qix() = default;

        void update(long deltaTime) final;
        void draw() final;
        std::tuple<std::queue<arcade::vector2f>, std::queue<int>, std::queue<arcade::rgb>> getQix() {
                return this->_qix.getQix();
        }
};
}

#endif /* QIX_HPP_ */

