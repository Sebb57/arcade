#pragma once
#ifndef SNAKE_HPP_
#define SNAKE_HPP_

#include "AGame.hpp"
#include <deque>

namespace arcade {
    class Snake : public AGame {
        enum Direction { UP, DOWN, LEFT, RIGHT };

        private:
            std::deque<arcade::vector2f> _body;
            arcade::vector2f _food;
            Direction _direction;
            bool _alive;

            void handleInput();
            void move();
            void checkCollision();
            void eat();

        public:
            Snake(Engine& engine);
            ~Snake() override = default;

            void update() override;
            void draw() override;
    };
}

#endif /* SNAKE_HPP_ */