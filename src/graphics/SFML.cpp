/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** SFML.cpp
*/

#include "constants.hpp"
#include "SFML.hpp"
#include <iostream>
#include <math.h>
#include <thread>

static sf::Vector2f vectorNormalize(arcade::vector2f vector, std::size_t width, std::size_t height)
{
    return sf::Vector2f(vector.x * width, vector.y * height);
}

static sf::Color colorNormalize(arcade::rgb color)
{
    return sf::Color(color.r, color.g, color.b, color.a);
}

void arcade::SFML::open(const std::size_t width, const std::size_t height, std::string title)
{
    this->_window = std::make_unique<sf::RenderWindow>(sf::VideoMode(width, height, 32), "Arcade", sf::Style::Default);
    this->_window->setFramerateLimit(FPS_LIMIT);

    this->_width = width;
    this->_height = height;

    this->_isOpen = true;
}

void arcade::SFML::close()
{
    if (!this->_isOpen)
        return;
    this->_window->close();
}

std::shared_ptr<arcade::Event> arcade::SFML::listen() const
{
    std::shared_ptr<arcade::Event> event = std::make_shared<arcade::Event>();
    sf::Event sfmlEvent;

    while (this->_window->pollEvent(sfmlEvent)) {
        if (sfmlEvent.type == sf::Event::Closed || (sfmlEvent.type == sf::Event::KeyPressed && sfmlEvent.key.code == sf::Keyboard::Q)) {
            event->type = arcade::EventType::Quit;
            break;
        }
        if (sfmlEvent.type == sf::Event::KeyPressed) {
            event->status = true;
            event->type = arcade::EventType::Key;
            switch (sfmlEvent.key.code) {
                case sf::Keyboard::Left:
                    event->key = 79;
                    break;
                case sf::Keyboard::Right:
                    event->key = 80;
                    break;
                case sf::Keyboard::Down:
                    event->key = 81;
                    break;
                case sf::Keyboard::Up:
                    event->key = 82;
                    break;
                case sf::Keyboard::Enter:
                    event->key = 13;
                    break;
            }
        }
    }

    return event;
}

void arcade::SFML::clear() const
{
    if (!this->_isOpen)
        return;
    this->_window->clear(sf::Color::Black);
}

void arcade::SFML::update()
{
    if (!this->_isOpen)
        return;
    std::this_thread::sleep_until(this->_nextFrameTime);
    sf::Vector2u windowSize = this->_window->getSize();
    this->_width = windowSize.x;
    this->_height = windowSize.y;
    this->_window->display();
    this->_nextFrameTime = std::chrono::steady_clock::now() + std::chrono::milliseconds(1000 / FPS_LIMIT);
}

void arcade::SFML::drawShape(std::vector<arcade::vector2f> point, arcade::rgb bcolor,
    arcade::rgb color, bool fill, arcade::vector2f origin, float angle) const
{
    sf::VertexArray array(fill ? sf::PrimitiveType::TrianglesFan : sf::PrimitiveType::LinesStrip);

    for (std::size_t i = 0; i < point.size(); i++) {
        sf::Vector2f normalizedOrigin = vectorNormalize(origin, this->_width, this->_height);

        sf::Vector2f pos = vectorNormalize(point[i], this->_width, this->_height);
        pos.x -= normalizedOrigin.x;
        pos.y -= normalizedOrigin.y;

        sf::Vector2f rotatedPos;
        rotatedPos.x = pos.x * cos(angle) - pos.y * sin(angle) + normalizedOrigin.x;
        rotatedPos.y = pos.x * sin(angle) + pos.y * cos(angle) + normalizedOrigin.y;

        sf::Vertex vertex(rotatedPos);

        vertex.color = colorNormalize(color);
        array.append(vertex);
    }
    if (!fill)
        array.append(array[0]);

    this->_window->draw(array);
}

void arcade::SFML::drawSprite(std::string path, arcade::vector2f sheetOrigin,
    arcade::vector2f spriteSize, float scale, arcade::vector2f origin, float angle) const
{
    sf::Texture texture;

    if (!texture.loadFromFile(path))
        return;

    sf::Vector2f normalizedOrigin = vectorNormalize(origin, this->_width, this->_height);
    sf::Vector2f normalizedSheetOrigin = vectorNormalize(sheetOrigin, this->_width, this->_height);

    sf::Sprite sprite;
    sprite.setTexture(texture);
    sprite.setTextureRect(sf::IntRect(normalizedSheetOrigin.x, normalizedSheetOrigin.y, spriteSize.x, spriteSize.y));
    sprite.setPosition(normalizedOrigin);
    sprite.setOrigin({spriteSize.x / 2, spriteSize.y / 2});
    sprite.setRotation(angle);
    sprite.setScale({scale, scale});

    this->_window->draw(sprite);
}

void arcade::SFML::drawText(std::string text, arcade::vector2f origin, arcade::rgb color,
    arcade::rgb fcolor, float scale, std::string font) const
{
    sf::Font sfmlFont;
    sfmlFont.loadFromFile(font);

    sf::Text sfmlText;
    sfmlText.setFont(sfmlFont);
    sfmlText.setCharacterSize(20 * scale);
    sfmlText.setFillColor(colorNormalize(color));
    sfmlText.setOutlineColor(colorNormalize(fcolor));
    sfmlText.setOutlineThickness(2 * scale);
    sfmlText.setString(text);

    sfmlText.setPosition(vectorNormalize(origin, this->_width, this->_height));
    this->_window->draw(sfmlText);
}

extern "C" {
    std::size_t type()
    {
        return TYPE_GRAPHIC;
    }

    arcade::IGraphic *factory(arcade::Engine& engine)
    {
        return new arcade::SFML(engine);
    }
}
