/*
** EPITECH PROJECT, 2026
** arcade
** File description:
** SDL2.hpp
*/

#ifndef SDL2_HPP_
    #define SDL2_HPP_

#include <iostream>
#include "IGraphic.hpp"
#include "AGraphic.hpp"
#include <SDL2/SDL.h>
#include <chrono>
#include <memory>
#include <queue>

namespace arcade {
    class SDL2 : public AGraphic {
        private:
            std::chrono::steady_clock::time_point _nextFrameTime = std::chrono::steady_clock::now();
            SDL_Renderer *_renderer = nullptr;
            SDL_Window *_window = nullptr;

        public:
            SDL2(Engine& engine) noexcept : AGraphic(engine) {}
            ~SDL2() override = default;

            void open(const std::size_t width = 800, const std::size_t height = 600, std::string title = "Arcade") final;
            void close() final;
            std::queue<arcade::Event> listen() const final;
            void clear() const final;
            void update() final;

            void drawLine(std::vector<arcade::vector2f> point, arcade::rgb color = {0, 0, 0, 0}, 
                          arcade::vector2f origin = {0.0f, 0.0f}, float angle = 0.0f) const final;
            void drawRectangle(std::vector<arcade::vector2f> point, arcade::rgb bcolor = {0, 0, 0, 0}, 
                               arcade::rgb color = {0, 0, 0, 0}, bool fill = false, arcade::vector2f origin = {0.0f, 0.0f}, float angle = 0.0f) const final;
            virtual void drawSprite(std::string path, float scale = 1.0f, arcade::vector2f origin = {0.0f, 0.0f}, float angle = 0.0f) const final;
            void drawText(std::string text, arcade::vector2f origin = {0.0f, 0.0f},
                arcade::rgb color = {0, 0, 0, 0}, arcade::rgb fcolor = {0, 0, 0, 0},
                float scale = 1.0f,
                std::string font = "../assets/0xProtoNerdFont-Regular.ttf") const final;
    };
}

#endif /* SDL2_HPP_ */
