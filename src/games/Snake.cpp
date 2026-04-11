/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Snake.cpp
*/

#include "Snake.hpp"
#include "Engine.hpp"
#include "score.hpp"
#include "constants.hpp"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iostream>

namespace {
    constexpr float NANOSECONDS_TO_SECONDS = 1000000000.0f;
}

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
    _cellSize = 2.0f;
    _won = false;

    float centerX = (_cols / 2) * _cellSize;
    float centerY = (_rows / 2) * _cellSize;

    for (int i = 0; i <= 3; i++)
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
        for (std::deque<arcade::vector2f>::iterator it = _body.begin(); it != _body.end(); ++it)
            if (it->x == pos.x && it->y == pos.y)
                valid = false;
        if (valid) {
            _food = pos;
            return;
        }
        attempts++;
    }
    _alive = false;
    _won = true;
}

void arcade::Snake::handleInput()
{
    std::shared_ptr<arcade::IGraphic> g = _graphic.lock();
    if (!g || !g->isOpen())
        return;

    std::queue<arcade::Event> events = _pendingEvents;
    _pendingEvents = {};

    while (!events.empty()) {
        arcade::Event event = events.front();
        events.pop();

        if (event.type == arcade::EventType::Quit) {
            _engine.switchToMenu();
            return;
        }
        if (event.type != arcade::EventType::Key || !event.status)
            continue;

        if (event.key == ARCADE_KEY_ESCAPE) {
            _engine.stopEngine();
            return;
        }
        if (event.key == ARCADE_KEY_RESTART) {
            _engine.restartGame();
            return;
        }
        if (event.key == ARCADE_KEY_NEXT_GAME) {
            _engine.nextGame();
            return;
        }
        if (event.key == ARCADE_KEY_NEXT_GRAPHIC) {
            _engine.nextGraphic();
            return;
        }

        if (event.key == ARCADE_KEY_DOWN && _direction != DOWN)
            _direction = DOWN;
        if (event.key == ARCADE_KEY_UP && _direction != UP)
            _direction = UP;
        if (event.key == ARCADE_KEY_RIGHT && _direction != RIGHT)
            _direction = RIGHT;
        if (event.key == ARCADE_KEY_LEFT && _direction != LEFT)
            _direction = LEFT;
    }
}

void arcade::Snake::move()
{
    arcade::vector2f head = _body.front();

    if (_direction == UP)
        head.y -= _cellSize;
    if (_direction == DOWN)
        head.y += _cellSize;
    if (_direction == LEFT)
        head.x -= _cellSize;
    if (_direction == RIGHT)
        head.x += _cellSize;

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

    for (std::deque<arcade::vector2f>::iterator it = _body.begin() + 1; it != _body.end(); ++it) {
        if (head.x == it->x && head.y == it->y) {
            _alive = false;
            return;
        }
    }
}

int arcade::Snake::getScore() const
{
    const int initialSnakeLength = 4;
    const int maxFoodCount = (this->_cols * this->_rows) - initialSnakeLength;

    if (maxFoodCount <= 0)
        return 0;
    return std::clamp((this->_score * 1000) / maxFoodCount, 0, 1000);
}

void arcade::Snake::saveScoreIfNeeded()
{
    if (this->_scoreSaved || this->_alive)
        return;
    arcade::ScoreUtils::saveScore("snake", this->_engine.getUsername(), this->getScore());
    this->_scoreSaved = true;
}

void arcade::Snake::update(long deltaTime)
{    
    handleInput();

    if (!_alive) {
        saveScoreIfNeeded();
        return;
    }

    _timer += static_cast<float>(deltaTime) / NANOSECONDS_TO_SECONDS;

    while (_timer >= _speed && _alive) {
        _timer -= _speed;
        move();
        checkCollision();
    }
    saveScoreIfNeeded();
}

void arcade::Snake::draw()
{
    std::shared_ptr<arcade::IGraphic> g = _graphic.lock();
    if (!g)
        return;
    g->clear(); 

    float gridW = _cols * _cellSize / 100.0f;
    float gridH = _rows * _cellSize / 100.0f;
    float originX = (1.0f - gridW) / 2.0f;
    float originY = (1.0f - gridH) / 2.0f;
    float cell = _cellSize / 100.0f;
    std::string scoreText = "Score: " + std::to_string(getScore());

    g->drawLine({originX, originY}, gridW, {255,255,255,255}, 0.0f);
    g->drawLine({originX, originY + gridH}, gridW, {255,255,255,255}, 0.0f);
    g->drawLine({originX, originY}, gridH, {255,255,255,255}, 90.0f);
    g->drawLine({originX + gridW, originY}, gridH, {255,255,255,255}, 90.0f);
    g->drawText(scoreText, {originX, std::max(0.02f, originY - 0.05f)}, {255, 255, 255, 255});

    for (std::deque<arcade::vector2f>::iterator it = _body.begin(); it != _body.end(); ++it) {
        arcade::vector2f pos = {originX + it->x / 100.0f, originY + it->y / 100.0f};
        arcade::vector2f size = {_cellSize / 100.0f, _cellSize / 100.0f};
        g->drawRectangle(pos, size, {80, 180, 80, 255}, {60, 160, 60, 255}, true);
    }

    arcade::vector2f foodPos  = {originX + _food.x / 100.0f, originY + _food.y / 100.0f};
    arcade::vector2f foodSize = {cell, cell};

    g->drawRectangle(foodPos, foodSize, {220, 60, 60, 255}, {200, 40, 40, 255}, true);

    if (!_alive && _won)
        g->drawText("YOU WIN!", {originX + gridW / 2.0f, originY + gridH / 2.0f}, {255,255,80,255});
    else if (!_alive)
        g->drawText("GAME OVER", {originX + gridW / 2.0f, originY + gridH / 2.0f}, {255,80,80,255});
    saveScoreIfNeeded();

    g->update();

    _pendingEvents = g->listen();
}

extern "C" {
    __attribute__((visibility("default"))) arcade::IGame* factory(arcade::Engine& engine)
    {
        return new arcade::Snake(engine);
    }

    __attribute__((visibility("default"))) std::size_t type()
    {
        return TYPE_GAME;
    }
}
