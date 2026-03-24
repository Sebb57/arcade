/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Ncurses.cpp
*/

#include "Ncurses.hpp"
#include "constants.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <map>
#include <memory>
#include <ncurses.h>
#include <thread>

static short rgbToNcursesColor(const arcade::rgb& color)
{
    if (color.r > 200 && color.g > 200 && color.b > 200)
        return COLOR_WHITE;
    if (color.r > 200 && color.g > 200)
        return COLOR_YELLOW;
    if (color.r > 200 && color.b > 200)
        return COLOR_MAGENTA;
    if (color.g > 200 && color.b > 200)
        return COLOR_CYAN;
    if (color.r > 200)
        return COLOR_RED;
    if (color.g > 200)
        return COLOR_GREEN;
    if (color.b > 200)
        return COLOR_BLUE;
    return COLOR_WHITE;
}

static short getColorPair(const arcade::rgb& color)
{
    static std::map<short, short> pairs;
    static short nextPair = 1;
    short foreground = rgbToNcursesColor(color);

    if (pairs.find(foreground) != pairs.end())
        return pairs[foreground];
    init_pair(nextPair, foreground, COLOR_BLACK);
    pairs[foreground] = nextPair;
    nextPair += 1;
    return pairs[foreground];
}

static int toScreenX(float x, std::size_t width)
{
    int value = static_cast<int>(x * static_cast<float>(width));

    if (value < 0)
        return 0;
    return value;
}

static int toScreenY(float y, std::size_t height)
{
    int value = static_cast<int>(y * static_cast<float>(height));

    if (value < 0)
        return 0;
    return value;
}

void arcade::Ncurses::open(const std::size_t width, const std::size_t height, std::string title)
{
    (void)title;
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);
    start_color();
    use_default_colors();
    this->_width = width;
    this->_height = height;
    this->_nextFrameTime = std::chrono::steady_clock::now();
    this->_isOpen = true;
}

void arcade::Ncurses::close()
{
    if (!this->_isOpen)
        return;
    endwin();
    this->_isOpen = false;
}

std::shared_ptr<arcade::Event> arcade::Ncurses::listen() const
{
    std::shared_ptr<arcade::Event> event = std::make_shared<arcade::Event>();
    int key = ERR;

    if (!this->_isOpen)
        return event;
    key = getch();
    if (key == ERR)
        return event;
    if (key == 'q') {
        event->type = arcade::EventType::Quit;
        return event;
    }
    event->type = arcade::EventType::Key;
    event->status = true;
    switch (key) {
        case KEY_LEFT:
            event->key = 79;
            break;
        case KEY_RIGHT:
            event->key = 80;
            break;
        case KEY_DOWN:
            event->key = 81;
            break;
        case KEY_UP:
            event->key = 82;
            break;
        case '\n':
        case KEY_ENTER:
            event->key = 13;
            break;
        default:
            event->key = static_cast<char>(key);
            break;
    }
    return event;
}

void arcade::Ncurses::clear() const
{
    if (!this->_isOpen)
        return;
    ::clear();
}

void arcade::Ncurses::update()
{
    if (!this->_isOpen)
        return;
    std::this_thread::sleep_until(this->_nextFrameTime);
    this->_width = COLS;
    this->_height = LINES;
    refresh();
    this->_nextFrameTime = std::chrono::steady_clock::now() + std::chrono::milliseconds(1000 / NCURSES_FPS_LIMIT);
}

void arcade::Ncurses::drawShape(std::vector<arcade::vector2f> point, arcade::rgb bcolor,
    arcade::rgb color, bool fill, arcade::vector2f origin, float angle) const
{
    int minX = 0;
    int minY = 0;
    int maxX = 0;
    int maxY = 0;
    short ncursesColor = rgbToNcursesColor(fill ? color : bcolor);

    (void)angle;
    if (!this->_isOpen || point.empty())
        return;
    attron(COLOR_PAIR(getColorPair(fill ? color : bcolor)));
    minX = toScreenX(point[0].x + origin.x, this->_width);
    maxX = minX;
    minY = toScreenY(point[0].y + origin.y, this->_height);
    maxY = minY;
    for (const arcade::vector2f& current : point) {
        minX = std::min(minX, toScreenX(current.x + origin.x, this->_width));
        maxX = std::max(maxX, toScreenX(current.x + origin.x, this->_width));
        minY = std::min(minY, toScreenY(current.y + origin.y, this->_height));
        maxY = std::max(maxY, toScreenY(current.y + origin.y, this->_height));
    }
    for (int y = minY; y <= maxY; ++y) {
        for (int x = minX; x <= maxX; ++x) {
            if (fill || y == minY || y == maxY || x == minX || x == maxX)
                mvaddch(y, x, ' ');
        }
    }
    attroff(COLOR_PAIR(getColorPair(fill ? color : bcolor)));
}

void arcade::Ncurses::drawSprite(std::string path, arcade::vector2f sheetOrigin,
    arcade::vector2f spriteSize, float scale, arcade::vector2f origin, float angle) const
{
    (void)path;
    (void)sheetOrigin;
    (void)spriteSize;
    (void)scale;
    (void)angle;
    this->drawText("[sprite]", origin, {255, 255, 255});
}

void arcade::Ncurses::drawText(std::string text, arcade::vector2f origin, arcade::rgb color,
    arcade::rgb fcolor, float scale, std::string font) const
{
    int x = 0;
    int y = 0;

    (void)fcolor;
    (void)scale;
    (void)font;
    if (!this->_isOpen)
        return;
    attron(COLOR_PAIR(getColorPair(color)) | A_BOLD);
    x = toScreenX(origin.x, this->_width);
    y = toScreenY(origin.y, this->_height);
    mvprintw(y, x, "%s", text.c_str());
    attroff(COLOR_PAIR(getColorPair(color)) | A_BOLD);
}

extern "C" {
    std::size_t type()
    {
        return TYPE_GRAPHIC;
    }

    arcade::IGraphic *factory(arcade::Engine& engine)
    {
        return new arcade::Ncurses(engine);
    }
}
