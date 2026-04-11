#pragma once
#ifndef SNAKE_HPP_
#define SNAKE_HPP_

#include "AGame.hpp"
#include <deque>
#include <queue>

namespace arcade {
    class Snake : public AGame {
        enum Direction { UP, DOWN, LEFT, RIGHT };

        private:
            std::queue<arcade::Event> _pendingEvents;
            std::deque<arcade::vector2f> _body;
            arcade::vector2f _food;
            Direction _direction;
            bool _alive;
            float _speed;
            float _timer;
            int _score;
            int _cols;
            int _rows;
            float _cellSize;
            bool _won;
            bool _scoreSaved = false;

            void _placeFood();
            void handleInput();
            void move();
            void checkCollision();
            int getScore() const;
            void saveScoreIfNeeded();

        public:
            Snake(Engine& engine);
            ~Snake() override = default;

            void update(long deltaTime) override;
            void draw() override;
    };
}

#endif /* SNAKE_HPP_ */
