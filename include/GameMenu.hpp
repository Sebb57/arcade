/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** GameMenu.hpp
*/

#pragma once
#ifndef GAMEMENU_HPP_
    #define GAMEMENU_HPP_

#include "AGame.hpp"
#include <vector>

    #define SELECTION_GAME false
    #define SELECTION_GRAPHIC true

namespace arcade {
    class GameMenu : public AGame {
        bool _selection = SELECTION_GAME;

        std::size_t _gameIndex = 0;
        std::size_t _graphicIndex = 0;
        std::vector<std::string> _gamePaths;
        std::vector<std::string> _graphicPaths;

        public:
            GameMenu(Engine& engine);
            ~GameMenu() = default;

            void update() final;
            void draw() final;

            std::string const getSelectedGraphic() const noexcept { return this->_graphicPaths[this->_graphicIndex]; }
            std::string const getSelectedGame() const noexcept { return this->_gamePaths[this->_gameIndex]; }
    };
}

#endif /* GAMEMENU_HPP_ */
