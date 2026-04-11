/*
** EPITECH PROJECT, 2026
** arcade
** File description:
** Allegro5.hpp
*/

#ifndef ALLEGRO5_HPP_
    #define ALLEGRO5_HPP_

#include <iostream>
#include "IGraphic.hpp"
#include "AGraphic.hpp"
#include <chrono>
#include <memory>
#include <queue>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>

namespace arcade {
class Allegro5 : public AGraphic {
private:
    std::chrono::steady_clock::time_point _nextFrameTime = std::chrono::steady_clock::now();
    ALLEGRO_DISPLAY *_display = nullptr;
    ALLEGRO_EVENT_QUEUE *_eventQueue = nullptr;
    ALLEGRO_FONT *_defaultFont = nullptr;
    bool _ownsAllegro = false;

public:
    Allegro5(Engine& engine) noexcept : AGraphic(engine) {}
    ~Allegro5() override = default;

    void open(const std::size_t width = 800, const std::size_t height = 600, std::string title = "Arcade") final;
    void close() final;
    std::queue<arcade::Event> listen() const final;
    void clear() const final;
    void update() final;

    virtual void drawLine(arcade::vector2f pos, float length, arcade::rgb color = {0, 0, 0, 0}, float angle = 0.0f) const final;
    virtual void drawRectangle(arcade::vector2f pos, arcade::vector2f size, arcade::rgb bcolor = {0, 0, 0, 0}, arcade::rgb color = {0, 0, 0, 0}, bool fill = false, float angle = 0.0f) const final;
    virtual void drawSprite(std::string path, float scale = 1.0f, arcade::vector2f origin = {0.0f, 0.0f}, float angle = 0.0f) const final;
    void drawText(std::string text, arcade::vector2f origin = {0.0f, 0.0f},
                  arcade::rgb color = {0, 0, 0, 0}, arcade::rgb fcolor = {0, 0, 0, 0},
                  float scale = 1.0f,
                  std::string font = "../assets/0xProtoNerdFont-Regular.ttf") const final;
};
}

#endif /* ALLEGRO5_HPP_ */
