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
    #define MINESWEEPER_MINE_COUNT 10
    #define MINESWEEPER_MINE_VALUE -1
    #define MINESWEEPER_TIME_LIMIT_SECONDS 60

    #define MINESWEEPER_HIDDEN_CHAR "#"
    #define MINESWEEPER_FLAG_CHAR "D"
    #define MINESWEEPER_MINE_CHAR "*"
    #define MINESWEEPER_SAFE_CHAR "."

    #define NANOSECONDS_PER_SECOND 1000000000ll

namespace arcade {
    class Minesweeper : public AGame {
        enum GameState {
            PLAYING,
            WIN,
            LOSE
        };

        std::vector<std::vector<int>> _map;
        std::vector<std::vector<bool>> _revealed;
        std::vector<std::vector<bool>> _flagged;
        std::size_t _cursorRow = 0;
        std::size_t _cursorCol = 0;
        bool _firstMove = true;
        GameState _gameState = GameState::PLAYING;
        long long _remainingTimeNs = NANOSECONDS_PER_SECOND * MINESWEEPER_TIME_LIMIT_SECONDS;
        bool _scoreSaved = false;

        void initializeMap();
        void placeMines(std::size_t safeRow, std::size_t safeCol);
        void computeHints();
        void revealCell(std::size_t row, std::size_t col);
        void toggleFlag(std::size_t row, std::size_t col);
        GameState getGameState() const;
        std::size_t countRevealedSafeCells() const;
        std::size_t countFlaggedCells() const;
        int getScore() const;
        bool isInside(const int row, const int col) const;
        bool isProtectedCell(std::size_t row, std::size_t col, std::size_t safeRow, std::size_t safeCol) const;
        void saveScoreIfNeeded();

        public:
            Minesweeper(Engine& engine);
            ~Minesweeper() = default;

            void update(long deltaTime) final;
            void draw() final;
    };
}

#endif /* MINESWEEPER_HPP_ */
