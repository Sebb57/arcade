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

            void update(long deltaTime) final;
            void draw() final;

            std::string const getSelectedGraphic() const noexcept
            {
                return this->_graphicPath;
            }
            std::string const getSelectedGame() const noexcept
            {
                return this->_gamePath;
            }
            std::string getNextGame(const std::string& currentGame) const noexcept;
            std::string getNextGraphic(const std::string& currentGraphic) const noexcept;
            void selectGame(const std::string& gamePath) noexcept;
            void selectGraphic(const std::string& graphicPath) noexcept;
    };
}

#endif /* GAMEMENU_HPP_ */
