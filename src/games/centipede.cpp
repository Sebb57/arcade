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
    
    g->update();
}

void arcade::Centipede::update()
{    
    if (!_alive)
        return;

    _timer += 1.0f / FPS_LIMIT;

}

void arcade::Centipede::draw()
{
    show_cell();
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