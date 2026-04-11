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
    _speed = 0.15f;
    _cell_size = 2.5f;
    _player.x = (_cols / 2) * _cell_size;
    _player.y = (_rows * 0.9f) * _cell_size;

    CentipedeEnemy enemy;
    enemy.dir = RIGHT;
    for (int i = 0; i < 10; i++)
        enemy.body.push_back({i * _cell_size, 0});
    _centipede.push_back(enemy);

    std::srand(std::time(nullptr));
    for (int i = 0; i < 10; i++) {
        Obstacle obs;
        obs.pos.x = (std::rand() % _cols) * _cell_size;
        obs.pos.y = (std::rand() % (int)(_rows * 0.8f)) * _cell_size;
        obs.hits = 0;
        _obstacles.push_back(obs);
    }
}

void arcade::Centipede::draw_bullet()
{
    if (!_bulletActive)
        return;

    std::shared_ptr<arcade::IGraphic> g = _graphic.lock();

    if (!g)
        return;

    float gridW = _cols * _cell_size / 100.0f;
    float gridH = _rows * _cell_size / 100.0f;
    float originX = (1.0f - gridW) / 2.0f;
    float originY = (1.0f - gridH) / 2.0f;
    float cell = _cell_size / 100.0f;

    arcade::vector2f BulletPos = {originX + _bullet.x / 100.0f, originY + _bullet.y / 100.0f};
    arcade::vector2f BulletSize = {cell, cell};
    g->drawRectangle(BulletPos, BulletSize, {255, 255, 255, 255}, {255, 255, 255, 255}, true);
}

void arcade::Centipede::move_bullet()
{
    if (!_bulletActive)
        return;

    _bullet.y -= _cell_size;

    if (_bullet.y < 0)
        _bulletActive = false;
}

void arcade::Centipede::check_collision()
{
    for (std::vector<CentipedeEnemy>::iterator it = _centipede.begin(); it != _centipede.end(); ++it) {
        for (std::deque<arcade::vector2f>::iterator seg = it->body.begin(); seg != it->body.end(); ++seg) {
            if (seg->x == _player.x && seg->y == _player.y)
                _alive = false;
        }
    }
}

void arcade::Centipede::draw_obstacles()
{
        std::shared_ptr<arcade::IGraphic> g = _graphic.lock();
    if (!g) return;

    float gridW = _cols * _cell_size / 100.0f;
    float gridH = _rows * _cell_size / 100.0f;
    float originX = (1.0f - gridW) / 2.0f;
    float originY = (1.0f - gridH) / 2.0f;
    float cell = _cell_size / 100.0f;

    for (std::vector<Obstacle>::iterator it = _obstacles.begin(); it != _obstacles.end(); ++it) {
        arcade::vector2f pos = {originX + it->pos.x / 100.0f, originY + it->pos.y / 100.0f};
        arcade::vector2f size = {cell, cell};
        g->drawRectangle(pos, size, {180, 180, 0, 255}, {160, 160, 0, 255}, true);
    }
}

void arcade::Centipede::move_centipede()
{
    for (std::vector<CentipedeEnemy>::iterator it = _centipede.begin(); it != _centipede.end(); ++it) {
        arcade::vector2f head = it->body.front();
        if (it->dir == RIGHT && head.x + _cell_size >= _cols * _cell_size) {
            head.y += _cell_size;
            it->dir = LEFT;
        } else if (it->dir == LEFT && head.x - _cell_size < 0) {
            head.y += _cell_size;
            it->dir = RIGHT;
        } else {
            if (it->dir == RIGHT)
                head.x += _cell_size;
            if (it->dir == LEFT)
                head.x -= _cell_size;
        }
        for (std::vector<Obstacle>::iterator obs = _obstacles.begin(); obs != _obstacles.end(); ++obs) {
            if (head.x == obs->pos.x && head.y == obs->pos.y) {
                head.y += _cell_size;
                if (it->dir == RIGHT)
                    it->dir = LEFT;
                else
                    it->dir = RIGHT;
            }
        }
        it->body.push_front(head);
        it->body.pop_back();
    }
}

void arcade::Centipede::draw_centipede()
{
    std::shared_ptr<arcade::IGraphic> g = _graphic.lock();
    if (!g) return;

    float gridW = _cols * _cell_size / 100.0f;
    float gridH = _rows * _cell_size / 100.0f;
    float originX = (1.0f - gridW) / 2.0f;
    float originY = (1.0f - gridH) / 2.0f;
    float cell = _cell_size / 100.0f;

    for (std::vector<CentipedeEnemy>::iterator it = _centipede.begin(); it != _centipede.end(); ++it) {
        for (std::deque<arcade::vector2f>::iterator seg = it->body.begin(); seg != it->body.end(); ++seg) {
            arcade::vector2f pos = {originX + seg->x / 100.0f, originY + seg->y / 100.0f};
            arcade::vector2f size = {cell, cell};
            g->drawRectangle(pos, size, {80, 180, 80, 255}, {60, 160, 60, 255}, true);
        }
    }

}

void arcade::Centipede::handleInput()
{
    std::shared_ptr<arcade::IGraphic> g = _graphic.lock();
    if (!g)
        return;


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
        if (event.key == ' ') {
            if (!_alive)
                _engine.switchGame();
            else if (!_bulletActive) {
                _bulletActive = true;
                _bullet.x = _player.x;
                _bullet.y = _player.y;
            }
        }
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
    if (!g)
        return;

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
    handleInput();

    if (!_alive)
        return;

    _timer += 1.0f / FPS_LIMIT;

    if (_timer >= _speed) {
        _timer = 0.0f;
        move_centipede();
        check_collision();
        move_bullet();
    }
}

void arcade::Centipede::draw()
{
    float gridW = _cols * _cell_size / 100.0f;
    float gridH = _rows * _cell_size / 100.0f;
    float originX = (1.0f - gridW) / 2.0f;
    float originY = (1.0f - gridH) / 2.0f;

    std::shared_ptr<arcade::IGraphic> g = _graphic.lock();
    if (!g) return;

    show_cell();
    draw_centipede();
    draw_player();
    draw_obstacles();
    if (!_alive) {
        arcade::vector2f textPos = {originX + gridW / 2.0f, originY + gridH / 2.0f};
        g->drawText("GAME OVER", textPos, {255,80,80,255});
    }
    draw_bullet();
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