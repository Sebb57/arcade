/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** SFML.cpp
*/

#include "constants.hpp"
#include "SFML.hpp"
#include <iostream>
#include <cmath>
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
    if (this->_isOpen)
        return;
    this->_window = std::make_unique<sf::RenderWindow>(sf::VideoMode(width, height, 32), title, sf::Style::Default);
    this->_window->setFramerateLimit(FPS_LIMIT);

    this->_width = width;
    this->_height = height;
    this->_nextFrameTime = std::chrono::steady_clock::now();

    this->_isOpen = true;
}

void arcade::SFML::close()
{
    if (!this->_isOpen)
        return;
    this->_window->close();
    this->_window.reset();
    this->_isOpen = false;
}

std::queue<arcade::Event> arcade::SFML::listen() const
{
    std::queue<arcade::Event> events;
    sf::Event sfmlEvent;

    if (!this->_isOpen || !this->_window)
        return events;
    while (this->_window->pollEvent(sfmlEvent)) {
        arcade::Event event;

        if (sfmlEvent.type == sf::Event::Closed || (sfmlEvent.type == sf::Event::KeyPressed && sfmlEvent.key.code == sf::Keyboard::Q)) {
            event.type = arcade::EventType::Quit;
            events.push(event);
            continue;
        }
        if (sfmlEvent.type == sf::Event::KeyPressed) {
            event.status = true;
            event.type = arcade::EventType::Key;
            switch (sfmlEvent.key.code) {
                case sf::Keyboard::Left:
                    event.key = ARCADE_KEY_LEFT;
                    break;
                case sf::Keyboard::Right:
                    event.key = ARCADE_KEY_RIGHT;
                    break;
                case sf::Keyboard::Down:
                    event.key = ARCADE_KEY_DOWN;
                    break;
                case sf::Keyboard::Up:
                    event.key = ARCADE_KEY_UP;
                    break;
                case sf::Keyboard::Enter:
                    event.key = ARCADE_KEY_ENTER;
                    break;
                case sf::Keyboard::Escape:
                    event.key = ARCADE_KEY_ESCAPE;
                    break;
                case sf::Keyboard::Space:
                    event.key = ARCADE_KEY_SPACE;
                    break;
                case sf::Keyboard::A:
                    event.key = ARCADE_KEY_NEXT_GAME;
                    break;
                case sf::Keyboard::Z:
                    event.key = ARCADE_KEY_NEXT_GRAPHIC;
                    break;
                case sf::Keyboard::R:
                    event.key = ARCADE_KEY_RESTART;
                    break;
                default:
                    event.key = static_cast<char>(sfmlEvent.key.code);
                    break;
            }
            events.push(event);
        }
    }

    return events;
}

void arcade::SFML::clear() const
{
    if (!this->_isOpen || !this->_window)
        return;
    this->_window->clear(sf::Color::Black);
}

void arcade::SFML::update()
{
    if (!this->_isOpen || !this->_window)
        return;
    std::this_thread::sleep_until(this->_nextFrameTime);
    sf::Vector2u windowSize = this->_window->getSize();
    this->_width = windowSize.x;
    this->_height = windowSize.y;
    this->_window->display();
    this->_nextFrameTime = std::chrono::steady_clock::now() + std::chrono::milliseconds(1000 / FPS_LIMIT);
}

void arcade::SFML::drawLine(arcade::vector2f pos, float length, arcade::rgb color,
    float angle) const
{
    sf::VertexArray array(sf::PrimitiveType::Lines, 2);
    float rad = angle * static_cast<float>(M_PI) / 180.0f;
    arcade::vector2f end = {
        pos.x + length * std::cos(rad),
        pos.y + length * std::sin(rad)
    };

    if (!this->_isOpen || !this->_window)
        return;
    array[0].position = vectorNormalize(pos, this->_width, this->_height);
    array[0].color = colorNormalize(color);
    array[1].position = vectorNormalize(end, this->_width, this->_height);
    array[1].color = colorNormalize(color);
    this->_window->draw(array);
}

void arcade::SFML::drawRectangle(arcade::vector2f pos, arcade::vector2f size, arcade::rgb bcolor,
    arcade::rgb color, bool fill, float angle) const
{
    sf::RectangleShape rectangle;

    if (!this->_isOpen || !this->_window)
        return;
    rectangle.setPosition(vectorNormalize(pos, this->_width, this->_height));
    rectangle.setSize({size.x, size.y});
    rectangle.setRotation(angle);
    rectangle.setOutlineColor(colorNormalize(bcolor));
    rectangle.setOutlineThickness(1.0f);
    if (fill)
        rectangle.setFillColor(colorNormalize(color));
    else
        rectangle.setFillColor(sf::Color::Transparent);
    this->_window->draw(rectangle);
}

void arcade::SFML::drawSprite(std::string path, float scale, arcade::vector2f origin, float angle) const
{
    sf::Texture texture;

    if (!this->_isOpen || !this->_window)
        return;
    if (!texture.loadFromFile(path))
        return;

    sf::Vector2f normalizedOrigin = vectorNormalize(origin, this->_width, this->_height);
    sf::Vector2u textureSize = texture.getSize();

    normalizedOrigin.x += textureSize.x * scale / 2;
    normalizedOrigin.y += textureSize.y * scale / 2;

    sf::Sprite sprite;
    sprite.setTexture(texture);
    sprite.setPosition(normalizedOrigin);
    sprite.setOrigin({textureSize.x / 2.0f, textureSize.y / 2.0f});
    sprite.setRotation(angle);
    sprite.setScale({scale, scale});

    this->_window->draw(sprite);
}

void arcade::SFML::drawText(std::string text, arcade::vector2f origin, arcade::rgb color,
    arcade::rgb fcolor, float scale, std::string font) const
{
    sf::Font sfmlFont;

    if (!this->_isOpen || !this->_window)
        return;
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
