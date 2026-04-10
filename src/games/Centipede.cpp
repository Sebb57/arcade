#include "Centipede.hpp"
#include "Engine.hpp"
#include "constants.hpp"
#include <cstdlib>
#include <ctime>
#include <ctime>
#include <iostream>

arcade::Centipede::Centipede(Engine& engine) : AGame(engine)
{
    _alive = true;
    _score = 0;
    _timer = 0.0f;
    _bulletActive = false;
    _cols = 20;
    _rows = 20;
    _cell_size = 2.5f;
    _player.x = (_cols / 2) * _cell_size;
    _player.y = (_rows * 0.9f) * _cell_size;
}

void arcade::Centipede::handleInput()
{
    std::shared_ptr<arcade::IGraphic> g = _graphic.lock();
    if (!g) {
        return;
    }


    std::queue<arcade::Event> events = _pendingEvents;
    _pendingEvents = {};

    while (!events.empty()) {
        arcade::Event event = events.front();
        events.pop();

        if (event.type != arcade::EventType::Key)
            continue;
        if (event.key == 79)
            _player.x -= _cell_size;
        if (event.key == 80)
            _player.x += _cell_size;
        if (event.key == 81)
            _player.y += _cell_size;
        if (event.key == 82)
            _player.y -= _cell_size;
        if (event.key == 'm')
            _engine.switchToMenu();
    }
    if (_player.x < 0)
        _player.x = 0;
    if (_player.x > (_cols - 1) * _cell_size)
        _player.x = (_cols - 1) * _cell_size;
    if (_player.y < _rows * 0.8f * _cell_size)
        _player.y = _rows * 0.8f * _cell_size;
    if (_player.y > (_rows - 1) * _cell_size)
        _player.y = (_rows - 1) * _cell_size;
}

void arcade::Centipede::show_cell()
{
    std::shared_ptr<arcade::IGraphic> g = _graphic.lock();
    if (!g) return;

    g->clear();

    float gridW = _cols * _cell_size / 100.0f;
    float gridH = _rows * _cell_size / 100.0f;
    float originX = (1.0f - gridW) / 2.0f;
    float originY = (1.0f - gridH) / 2.0f;

    g->drawLine({originX, originY}, gridW, {255,255,255,255}, 0.0f);
    g->drawLine({originX, originY + gridH}, gridW, {255,255,255,255}, 0.0f);
    g->drawLine({originX, originY}, gridH, {255,255,255,255}, 90.0f);
    g->drawLine({originX + gridW, originY}, gridH, {255,255,255,255}, 90.0f);
}

void arcade::Centipede::draw_player()
{
    std::shared_ptr<arcade::IGraphic> g = _graphic.lock();

    if (!g)
        return;

    float gridW = _cols * _cell_size / 100.0f;
    float gridH = _rows * _cell_size / 100.0f;
    float originX = (1.0f - gridW) / 2.0f;
    float originY = (1.0f - gridH) / 2.0f;
    float cell = _cell_size / 100.0f;

    arcade::vector2f PlayerPos = {originX + _player.x / 100.0f, originY + _player.y / 100.0f};
    arcade::vector2f PlayerSize = {cell, cell};
    g->drawRectangle(PlayerPos, PlayerSize, {220, 60, 60, 255}, {200, 40, 40, 255}, true);
}

void arcade::Centipede::update(long deltaTime)
{    
    if (!_alive)
        return;

    _timer += 1.0f / FPS_LIMIT;

    handleInput();

}

void arcade::Centipede::draw()
{
    std::shared_ptr<arcade::IGraphic> g = _graphic.lock();
    if (!g) return;

    show_cell();
    draw_player();
    g->update();
    _pendingEvents = g->listen();
}

extern "C" {
    __attribute__((visibility("default"))) arcade::IGame* factory(arcade::Engine& engine)
    {
        return new arcade::Centipede(engine);
    }

    __attribute__((visibility("default"))) std::size_t type()
    {
        return TYPE_GAME;
    }
}