/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** SFML.hpp
*/

#pragma once
#ifndef SFML_HPP_
    #define SFML_HPP_

#include "AGraphic.hpp"
#include <chrono>
#include <map>
#include <memory>
#include <queue>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

namespace arcade {
    class SFML : public AGraphic {
        private:
            std::chrono::steady_clock::time_point _nextFrameTime = std::chrono::steady_clock::now();

            std::unique_ptr<sf::RenderWindow> _window;

        public:
            SFML(Engine& engine) noexcept : AGraphic(engine) {}
            ~SFML() override = default;

            void open(const std::size_t width = 800, const std::size_t height = 600, std::string title = "Arcade") final;
            void close() final;
            std::queue<arcade::Event> listen() const final;
            void clear() const final;
            void update() final;

            void drawShape(std::vector<arcade::vector2f> point, arcade::rgb bcolor = {0, 0, 0, 0},
                arcade::rgb color = {0, 0, 0, 0}, bool fill = false,
                arcade::vector2f origin = {0.0f, 0.0f}, float angle = 0.0f) const final;
            void drawSprite(std::string path, arcade::vector2f sheetOrigin = {0.0f, 0.0f},
                arcade::vector2f spriteSize = {16.0f, 16.0f}, float scale = 1.0f,
                arcade::vector2f origin = {0.0f, 0.0f}, float angle = 0.0f) const final;
            void drawText(std::string text, arcade::vector2f origin = {0.0f, 0.0f},
                arcade::rgb color = {0, 0, 0, 0}, arcade::rgb fcolor = {0, 0, 0, 0},
                float scale = 1.0f,
                std::string font = "./assets/Arial Regular.ttf") const final;
    };
}

#endif /* SFML_HPP_ */
