#pragma once
#ifndef CENTIPEDE_HPP_
#define CENTIPEDE_HPP_

#include "AGame.hpp"
#include <deque>
#include <queue>

namespace arcade {
    class Centipede : public AGame {
        enum Direction { UP, DOWN, LEFT, RIGHT };

        private:
            struct CentipedeEnemy {
                std::deque<arcade::vector2f> body;
                Direction dir;
            };
            struct Obstacle {
                arcade::vector2f pos;
                int hits;
            };
            bool _alive;
            int _score;
            float _timer;
            bool _bulletActive;
            int _cols;
            int _rows;
            float _cell_size;
            float _speed;
            std::queue<arcade::Event> _pendingEvents;
            arcade::vector2f _player;
            std::vector<CentipedeEnemy> _centipede;
            arcade::vector2f _bullet;
            std::vector<Obstacle> _obstacles;

            void show_cell();
            void draw_player();
            void handleInput();
            void draw_centipede();
            void move_centipede();
            void draw_obstacles();
            void check_collision();
            void move_bullet();
            void draw_bullet();

        public:
            Centipede(Engine& engine);
            ~Centipede() override = default;

            void update(long deltaTime) override;
            void draw() override;
    };
}

#endif /* CENTIPEDE_HPP_ */