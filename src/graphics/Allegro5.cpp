/*
** EPITECH PROJECT, 2026
** arcade
** File description:
** Allegro5.cpp
*/

#include "Allegro5.hpp"
#include "IGraphic.hpp"
#include <algorithm>
#include <queue>
#include <thread>
#include "constants.hpp"
#include <cmath>

static ALLEGRO_COLOR toAllegroColor(const arcade::rgb &color)
{
    return al_map_rgba(color.r, color.g, color.b, color.a);
}

static float toRadians(float degrees)
{
    return degrees * static_cast<float>(ALLEGRO_PI) / 180.0f;
}

void arcade::Allegro5::open(const std::size_t width, const std::size_t height, std::string title)
{
    if (this->_isOpen)
        return;
    if (!al_is_system_installed()) {
        if (!al_init())
            return;
        _ownsAllegro = true;
    }
    if (!al_is_keyboard_installed()) {
        if (!al_install_keyboard())
            return;
    }
    if (!al_init_primitives_addon())
        return;
    if (!al_init_image_addon())
        return;
    al_init_font_addon();
    al_init_ttf_addon();
    al_set_new_display_flags(ALLEGRO_WINDOWED | ALLEGRO_RESIZABLE);
    _display = al_create_display(static_cast<int>(width), static_cast<int>(height));
    if (!_display)
        return;
    al_set_window_title(_display, title.c_str());
    _eventQueue = al_create_event_queue();
    if (!_eventQueue)
        return;
    al_register_event_source(_eventQueue, al_get_display_event_source(_display));
    al_register_event_source(_eventQueue, al_get_keyboard_event_source());
    this->_nextFrameTime = std::chrono::steady_clock::now();
    this->_isOpen = true;
    this->_height = height;
    this->_width = width;
}

void arcade::Allegro5::close()
{
    if (!_isOpen && !_display && !_eventQueue)
        return;
    if (_defaultFont) {
        al_destroy_font(_defaultFont);
        _defaultFont = nullptr;
    }
    if (_eventQueue) {
        al_destroy_event_queue(_eventQueue);
        _eventQueue = nullptr;
    }
    if (_display) {
        al_destroy_display(_display);
        _display = nullptr;
    }
    if (al_is_keyboard_installed())
        al_uninstall_keyboard();
    if (_ownsAllegro && al_is_system_installed()) {
        al_uninstall_system();
        _ownsAllegro = false;
    }
    _isOpen = false;
}

std::queue<arcade::Event> arcade::Allegro5::listen() const
{
    std::queue<arcade::Event> events;
    ALLEGRO_EVENT ev{};

    if (!this->_isOpen || !this->_eventQueue)
        return events;
    while (al_get_next_event(this->_eventQueue, &ev)) {
        arcade::Event currentEvent{};
        switch (ev.type) {
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                currentEvent.type = arcade::EventType::Quit;
                events.push(currentEvent);
                break;
            case ALLEGRO_EVENT_KEY_DOWN:
                currentEvent.type = arcade::EventType::Key;
                currentEvent.status = true;
                switch (ev.keyboard.keycode) {
                    case ALLEGRO_KEY_LEFT:
                        currentEvent.key = ARCADE_KEY_LEFT;
                        events.push(currentEvent);
                        break;
                    case ALLEGRO_KEY_RIGHT:
                        currentEvent.key = ARCADE_KEY_RIGHT;
                        events.push(currentEvent);
                        break;
                    case ALLEGRO_KEY_UP:
                        currentEvent.key = ARCADE_KEY_UP;
                        events.push(currentEvent);
                        break;
                    case ALLEGRO_KEY_DOWN:
                        currentEvent.key = ARCADE_KEY_DOWN;
                        events.push(currentEvent);
                        break;
                    case ALLEGRO_KEY_ENTER:
                    case ALLEGRO_KEY_PAD_ENTER:
                        currentEvent.key = ARCADE_KEY_ENTER;
                        events.push(currentEvent);
                        break;
                    case ALLEGRO_KEY_SPACE:
                        currentEvent.key = ARCADE_KEY_SPACE;
                        events.push(currentEvent);
                        break;
                    case ALLEGRO_KEY_ESCAPE:
                        currentEvent.type = arcade::EventType::Quit;
                        events.push(currentEvent);
                        break;
                    default:
                        break;
                }
                break;
            case ALLEGRO_EVENT_KEY_UP:
                currentEvent.type = arcade::EventType::Key;
                currentEvent.status = false;
                switch (ev.keyboard.keycode) {
                    case ALLEGRO_KEY_LEFT:
                        currentEvent.key = ARCADE_KEY_LEFT;
                        events.push(currentEvent);
                        break;
                    case ALLEGRO_KEY_RIGHT:
                        currentEvent.key = ARCADE_KEY_RIGHT;
                        events.push(currentEvent);
                        break;
                    case ALLEGRO_KEY_UP:
                        currentEvent.key = ARCADE_KEY_UP;
                        events.push(currentEvent);
                        break;
                    case ALLEGRO_KEY_DOWN:
                        currentEvent.key = ARCADE_KEY_DOWN;
                        events.push(currentEvent);
                        break;
                    case ALLEGRO_KEY_ENTER:
                    case ALLEGRO_KEY_PAD_ENTER:
                        currentEvent.key = ARCADE_KEY_ENTER;
                        events.push(currentEvent);
                        break;
                    case ALLEGRO_KEY_SPACE:
                        currentEvent.key = ARCADE_KEY_SPACE;
                        events.push(currentEvent);
                        break;
                    default:
                        break;
                }
                break;
            case ALLEGRO_EVENT_KEY_CHAR:
                if (ev.keyboard.unichar > 0 && ev.keyboard.unichar < 128) {
                    currentEvent.type = arcade::EventType::Key;
                    currentEvent.status = true;
                    currentEvent.key = static_cast<char>(ev.keyboard.unichar);

                    if (currentEvent.key == 'q' || currentEvent.key == 'Q') {
                        currentEvent.type = arcade::EventType::Quit;
                    }
                    events.push(currentEvent);
                }
                break;
            default:
                break;
        }
    }
    return events;
}

void arcade::Allegro5::clear() const
{
    if (!this->_isOpen)
        return;
    al_clear_to_color(al_map_rgb(0, 0, 0));
}

void arcade::Allegro5::update()
{
    if (!this->_isOpen)
        return;
    std::this_thread::sleep_until(this->_nextFrameTime);
    al_flip_display();
    this->_nextFrameTime = std::chrono::steady_clock::now() + std::chrono::milliseconds(1000 / FPS_LIMIT);
}

void arcade::Allegro5::drawLine(arcade::vector2f pos, float length, arcade::rgb color, float angle) const
{
    if (!this->_isOpen)
        return;
    const float rad = toRadians(angle);
    const float endX = pos.x + length * std::cos(rad);
    const float endY = pos.y + length * std::sin(rad);
    const float x1 = static_cast<float>(this->_width) * pos.x;
    const float y1 = static_cast<float>(this->_height) * pos.y;
    const float x2 = static_cast<float>(this->_width) * endX;
    const float y2 = static_cast<float>(this->_height) * endY;
    al_draw_line(x1, y1, x2, y2, toAllegroColor(color), 1.0f);
}

void arcade::Allegro5::drawRectangle(arcade::vector2f pos, arcade::vector2f size,
    arcade::rgb bcolor, arcade::rgb color, bool fill, float angle) const
{
    if (!this->_isOpen)
        return;
    const float x1 = static_cast<float>(this->_width) * pos.x;
    const float y1 = static_cast<float>(this->_height) * pos.y;
    const float x2 = static_cast<float>(this->_width) * (pos.x + size.x);
    const float y2 = static_cast<float>(this->_height) * (pos.y + size.y);
    if (fill)
        al_draw_filled_rectangle(x1, y1, x2, y2, toAllegroColor(color));
    al_draw_rectangle(x1, y1, x2, y2, toAllegroColor(bcolor), 1.0f);
}

void arcade::Allegro5::drawSprite(std::string path, float scale, arcade::vector2f origin, float angle) const
{
    if (!this->_isOpen)
        return;
    ALLEGRO_BITMAP *bitmap = al_load_bitmap(path.c_str());
    if (!bitmap)
        return;
    const float x = static_cast<float>(this->_width) * origin.x;
    const float y = static_cast<float>(this->_height) * origin.y;
    const float bmpWidth = static_cast<float>(al_get_bitmap_width(bitmap));
    const float bmpHeight = static_cast<float>(al_get_bitmap_height(bitmap));
    al_draw_scaled_rotated_bitmap(
        bitmap,
        bmpWidth / 2.0f, bmpHeight / 2.0f,
        x + (bmpWidth * scale) / 2.0f,
        y + (bmpHeight * scale) / 2.0f,
        scale, scale,
        toRadians(angle),
        0
    );
    al_destroy_bitmap(bitmap);
}

void arcade::Allegro5::drawText(std::string text, arcade::vector2f origin,
    arcade::rgb color, arcade::rgb fcolor, float scale, std::string font) const
{
    if (!this->_isOpen)
        return;
    const int fontSize = std::max(1, static_cast<int>(24.0f * scale));
    ALLEGRO_FONT *alFont = nullptr;
    if (!font.empty())
        alFont = al_load_ttf_font(font.c_str(), fontSize, 0);
    if (!alFont)
        alFont = al_create_builtin_font();
    if (!alFont)
        return;
    const float x = static_cast<float>(this->_width) * origin.x;
    const float y = static_cast<float>(this->_height) * origin.y;
    al_draw_text(alFont, toAllegroColor(color), x, y, 0, text.c_str());
    al_destroy_font(alFont);
}

extern "C" {
    std::size_t type()
    {
        return TYPE_GRAPHIC;
    }

    arcade::IGraphic *factory(arcade::Engine& engine)
    {
        return new arcade::Allegro5(engine);
    }
}
