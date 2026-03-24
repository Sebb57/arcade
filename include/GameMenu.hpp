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
#include <string>
#include <vector>

    #define GRAPHIC 0
    #define GRAPHIC_TERM 1
    #define GAME 2

    #define SELECTION_GAME false
    #define SELECTION_GRAPHIC true

namespace arcade {
    class GameMenu : public AGame {
        bool _selection = SELECTION_GAME;

        std::size_t _gameIndex = 0;
        std::size_t _graphicIndex = 0;
        std::vector<std::string> _gamePaths;
        std::vector<std::string> _graphicPaths;
        std::string _gamePath;
        std::string _graphicPath;
        std::string _username = "John Doe";

        public:
            GameMenu(Engine& engine);
            ~GameMenu() = default;

            void update() final;
            void draw() final;

            std::string const getSelectedGraphic() const noexcept
            {
                return this->_graphicPath;
            }
            std::string const getSelectedGame() const noexcept
            {
                return this->_gamePath;
            }
    };
}

#endif /* GAMEMENU_HPP_ */
