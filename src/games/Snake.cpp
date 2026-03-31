#include "Snake.hpp"
#include "Engine.hpp"
#include "constants.hpp"
#include <cstdlib>
#include <ctime>

arcade::Snake::Snake(Engine& engine) : AGame(engine)
{
    std::srand(std::time(nullptr));
    _direction = RIGHT;
    _alive = true;
    _score = 0;
    _timer = 0.0f;
    _speed = 0.15f;
    _cols = 20;
    _rows = 20;
    _cellSize = 2.5f;

    float centerX = (_cols / 2) * _cellSize;
    float centerY = (_rows / 2) * _cellSize;

    for (int i = 3; i >= 0; i--)
        _body.push_back({centerX - i * _cellSize, centerY});

    _placeFood();
}

void arcade::Snake::_placeFood()
{
    arcade::vector2f pos;
    int attempts = 0;

    while (attempts < _cols * _rows) {
        pos.x = (std::rand() % _cols) * _cellSize;
        pos.y = (std::rand() % _rows) * _cellSize;
        bool valid = true;
        for (auto& seg : _body)
            if (seg.x == pos.x && seg.y == pos.y)
                valid = false;
        if (valid) {
            _food = pos;
            return;
        }
        attempts++;
    }
    _alive = false;
}

void arcade::Snake::handleInput()
{
    auto events = _graphic.lock()->listen();

    while (!events.empty()) {
        auto event = events.front();
        events.pop();

        if (event.type != arcade::EventType::Key || !event.status)
            continue;

        if (event.key == 'w' && _direction != DOWN)  _direction = UP;
        if (event.key == 's' && _direction != UP)    _direction = DOWN;
        if (event.key == 'a' && _direction != RIGHT) _direction = LEFT;
        if (event.key == 'd' && _direction != LEFT)  _direction = RIGHT;
    }
}

void arcade::Snake::move()
{
    arcade::vector2f head = _body.front();

    if (_direction == UP)    head.y -= _cellSize;
    if (_direction == DOWN)  head.y += _cellSize;
    if (_direction == LEFT)  head.x -= _cellSize;
    if (_direction == RIGHT) head.x += _cellSize;

    _body.push_front(head);

    if (head.x == _food.x && head.y == _food.y) {
        _score++;
        _placeFood();
    } else {
        _body.pop_back();
    }
}

void arcade::Snake::checkCollision()
{
    arcade::vector2f head = _body.front();

    if (head.x < 0 || head.y < 0
        || head.x >= _cols * _cellSize
        || head.y >= _rows * _cellSize) {
        _alive = false;
        return;
    }

    for (auto it = _body.begin() + 1; it != _body.end(); ++it) {
        if (head.x == it->x && head.y == it->y) {
            _alive = false;
            return;
        }
    }
}

void arcade::Snake::update()
{
        auto g = _graphic.lock();
    if (g) g->drawText("Snake update called", {0.4f, 0.4f}, {255, 0, 0});
    if (g) g->update();
    
    if (!_alive)
        return;

    _timer += 1.0f / FPS_LIMIT;

    if (_timer >= _speed) {
        _timer = 0.0f;
        handleInput();
        move();
        checkCollision();
    }
}

void arcade::Snake::draw()
{
    auto g = _graphic.lock();
    if (!g)
        return;

    g->clear(); 

    float gridW = _cols * _cellSize;
    float gridH = _rows * _cellSize;
    float originX = (100.0f - gridW) / 2.0f;
    float originY = (100.0f - gridH) / 2.0f;

    g->drawLine({originX, originY}, gridW, {255,255,255,255}, 0.0f);
    g->drawLine({originX, originY + gridH}, gridW, {255,255,255,255}, 0.0f);
    g->drawLine({originX, originY}, gridH, {255,255,255,255}, 90.0f);
    g->drawLine({originX + gridW, originY}, gridH, {255,255,255,255}, 90.0f);

    for (auto& seg : _body)
        g->drawRectangle(
            {originX + seg.x, originY + seg.y},
            {_cellSize, _cellSize},
            {80, 180, 80, 255}, {60, 160, 60, 255}, true
        );

    g->drawRectangle(
        {originX + _food.x, originY + _food.y},
        {_cellSize, _cellSize},
        {220, 60, 60, 255}, {200, 40, 40, 255}, true
    );

    if (!_alive)
        g->drawText("GAME OVER", {originX + gridW / 2.0f, originY + gridH / 2.0f}, {255,80,80,255});

    g->update();
}

extern "C" arcade::IGame* factory(arcade::Engine& engine)
{
    return new arcade::Snake(engine);
}

extern "C" std::size_t type()
{
    return TYPE_GAME;
}