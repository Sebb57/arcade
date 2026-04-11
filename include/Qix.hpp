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
struct CollisionData {
    bool hit = false;
    float t = 1.0f;
    arcade::vector2f point = {0.0f, 0.0f};
    arcade::vector2f edgeStart = {0.0f, 0.0f};
    arcade::vector2f edgeEnd = {0.0f, 0.0f};
};

class Qix : public arcade::AGame {
    int _occupiedArea = 0;
    int _sparxsNumber = 2;
    int _remainingLives = 3;
    float _initialArea = 0.0f;
    float _remainingArea = 0.0f;
    std::chrono::steady_clock::time_point _fuseTime;
    std::chrono::steady_clock::time_point _superSparxTime;
    std::vector<arcade::vector2f> _arena {{
        {0.1f, 0.1f},
        {0.9f, 0.1f},
        {0.9f, 0.9f},
        {0.1f, 0.9f}
    }};
    std::vector<arcade::vector2f> _drawnLine;
    arcade::vector2f _markerCurrentPos = {0.1f, 0.1f};
    arcade::vector2f _markerStartLinePos = {0.1f, 0.1f};
    bool _dead = false;
    bool _isDrawing = false;
    bool _win = false;
    bool _scoreSaved = false;
    std::chrono::steady_clock::time_point _invincibilityEnd;

    class SparxEntity {
        arcade::vector2f _sparxCurrentPos = {0.9f, 0.9f};
        float _offset = 0.0f;
        float _speed = 0.004f;
        int _direction = 1;
        bool _placed = false;

        public:
            SparxEntity() = default;
            SparxEntity(float offset, int direction, float speed = 0.004f) : _offset(offset), _speed(speed), _direction(direction) {}
            void placeOnArena(const std::vector<arcade::vector2f>& arena);
            void tick(const std::vector<arcade::vector2f>& arena);
            arcade::vector2f getCurrentPos() const;
    };
    std::vector<SparxEntity> _sparxs;
    void refreshAreaState();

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
        arcade::vector2f _currentPos = {0.5f, 0.5f};
        std::tuple<std::queue<arcade::vector2f>, std::queue<int>, std::queue<arcade::rgb>> _qix;
        std::array<arcade::rgb, 3> _colors {{{255, 0, 0}, {0, 255, 0}, {0, 0, 255}}};
        arcade::rgb _currentColor = _colors[_rgbIndex];

        public:
            void updateQix(const std::vector<arcade::vector2f>& arena);
            std::tuple<std::queue<arcade::vector2f>, std::queue<int>, std::queue<arcade::rgb>> getQix() const;
            arcade::vector2f getCurrentPos() const;
    };
    QixEntity _qix;

    float distance(arcade::vector2f a, arcade::vector2f b) const;
    float pointSegmentDistance(arcade::vector2f p, arcade::vector2f a, arcade::vector2f b) const;
    bool qixCollision(arcade::vector2f start, float angleDeg) const;
    bool qixTrailCollision(arcade::vector2f start, float angleDeg) const;
    bool isPointInsideArena(arcade::vector2f point) const;
    bool isPointOnArena(arcade::vector2f point) const;
    bool isValidMove(arcade::vector2f from, arcade::vector2f to) const;
    bool isInvincible() const;
    arcade::vector2f snapPointOnArena(arcade::vector2f point) const;
    void moveMarker(arcade::vector2f delta);
    void resetMarker();
    void killMarker();
    void captureArea();
    float computeArenaArea() const;
    int getScore() const;
    void saveScoreIfNeeded();

    public:
        Qix(Engine& engine);
        ~Qix() = default;

        void update(long deltaTime) final;
        void draw() final;
        std::tuple<std::queue<arcade::vector2f>, std::queue<int>, std::queue<arcade::rgb>> getQix() const {
            return this->_qix.getQix();
        }
};
}

#endif /* QIX_HPP_ */
