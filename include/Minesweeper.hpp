/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Minesweeper.hpp
*/

#pragma once
#ifndef MINESWEEPER_HPP_
    #define MINESWEEPER_HPP_

#include "AGame.hpp"
#include <vector>

    #define MINESWEEPER_SIZE 10
    #define MINESWEEPER_CELL_SIZE 10

namespace arcade {
    class Minesweeper : public AGame {
        std::vector<std::vector<int>> _map;
        bool _hidden = true;

        public:
            Minesweeper(Engine& engine);
            ~Minesweeper() = default;

            void update(long deltaTime) final;
            void draw() final;
    };
}

#endif /* MINESWEEPER_HPP_ */
