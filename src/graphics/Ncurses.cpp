/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Ncurses.cpp
*/

#include "Ncurses.hpp"
#include "colors.hpp"
#include "constants.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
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

static short getBackgroundColorPair(const arcade::rgb& color)
{
    static std::map<short, short> pairs;
    static short nextPair = 10;
    short background = rgbToNcursesColor(color);

    if (pairs.find(background) != pairs.end())
        return pairs[background];
    init_pair(nextPair, COLOR_BLACK, background);
    pairs[background] = nextPair;
    nextPair += 1;
    return pairs[background];
}

static short getBothColorPair(const arcade::rgb& color, const arcade::rgb& bcolor)
{
    static std::map<std::pair<short, short>, short> pairs;
    static short nextPair = 20;
    short foreground = rgbToNcursesColor(color);
    short background = rgbToNcursesColor(bcolor);
    std::pair<short, short> colorPair(foreground, background);

    if (color.a == 0)
        return getBackgroundColorPair(bcolor);
    if (bcolor.a == 0)
        return getColorPair(color);

    if (pairs.find(colorPair) != pairs.end())
        return pairs[colorPair];
    init_pair(nextPair, foreground, background);
    pairs[colorPair] = nextPair;
    nextPair += 1;
    return pairs[colorPair];
}

static arcade::rgb getAsciiColor(const char c)
{
    switch (c) {
        case Colors::WHITE:
            return {255, 255, 255, 255};
        case Colors::TRANSPARENT:
            return {0, 0, 0, 0};
        case Colors::RED:
            return {255, 0, 0, 255};
        case Colors::GREEN:
            return {0, 255, 0, 255};
        case Colors::BLUE:
            return {0, 0, 255, 255};
        case Colors::YELLOW:
            return {255, 255, 0, 255};
        case Colors::CYAN:
            return {0, 255, 255, 255};
        case Colors::MAGENTA:
            return {255, 0, 255, 255};
        case Colors::BLACK:
            return {0, 0, 0, 255};
        default:
            return {0, 0, 0, 0};
    }
}

static int toScreenX(float x, std::size_t width)
{
    int value = x * width;

    if (value < 0)
        return 0;
    return value;
}

static int toScreenY(float y, std::size_t height)
{
    int value = y * height;

    if (value < 0)
        return 0;
    return value;
}

void arcade::Ncurses::open(const std::size_t width, const std::size_t height, std::string title)
{
    (void)title;
    if (this->_isOpen)
        return;
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    set_escdelay(50);
    nodelay(stdscr, TRUE);
    curs_set(0);
    start_color();
    use_default_colors();
    this->_width = width;
    this->_height = height;
    this->_isOpen = true;
}

void arcade::Ncurses::close()
{
    if (!this->_isOpen)
        return;
    endwin();
    this->_isOpen = false;
}

std::queue<arcade::Event> arcade::Ncurses::listen() const
{
    std::queue<arcade::Event> events;
    int key = ERR;

    if (!this->_isOpen)
        return events;
    while ((key = getch()) != ERR) {
        arcade::Event event;

        if (key == 'q') {
            event.type = arcade::EventType::Quit;
            events.push(event);
            continue;
        }
        event.type = arcade::EventType::Key;
        event.status = true;
        switch (key) {
            case KEY_LEFT:
                event.key = ARCADE_KEY_LEFT;
                break;
            case KEY_RIGHT:
                event.key = ARCADE_KEY_RIGHT;
                break;
            case KEY_DOWN:
                event.key = ARCADE_KEY_DOWN;
                break;
            case KEY_UP:
                event.key = ARCADE_KEY_UP;
                break;
            case '\n':
            case KEY_ENTER:
                event.key = ARCADE_KEY_ENTER;
                break;
            case 27:
                event.key = ARCADE_KEY_ESCAPE;
                break;
            case ' ':
                event.key = ARCADE_KEY_SPACE;
                break;
            case 'a':
            case 'A':
                event.key = ARCADE_KEY_NEXT_GAME;
                break;
            case 'z':
            case 'Z':
                event.key = ARCADE_KEY_NEXT_GRAPHIC;
                break;
            case 'r':
            case 'R':
                event.key = ARCADE_KEY_RESTART;
                break;
            default:
                event.key = static_cast<char>(key);
                break;
        }
        events.push(event);
    }
    return events;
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
    this->_width = COLS;
    this->_height = LINES;
    refresh();
}

void arcade::Ncurses::drawLine(arcade::vector2f pos, float length, arcade::rgb color, float angle) const
{
    float rad = angle * M_PI / 180;
    arcade::vector2f pos1 = {
        static_cast<float>(toScreenX(pos.x, this->_width)),
        static_cast<float>(toScreenY(pos.y, this->_height))
    };
    arcade::vector2f pos2 = {
        static_cast<float>(toScreenX(pos.x + length * std::cos(rad), this->_width)),
        static_cast<float>(toScreenY(pos.y + length * std::sin(rad), this->_height))
    };
    int deltaX = std::abs(pos2.x - pos1.x);
    int deltaY = std::abs(pos2.y - pos1.y);
    int stepX = pos1.x < pos2.x ? 1 : -1;
    int stepY = pos1.y < pos2.y ? 1 : -1;
    int error = deltaX - deltaY;
    int error2 = 0;

    if (!this->_isOpen)
        return;
    attron(COLOR_PAIR(getColorPair(color)));
    while (true) {
        mvaddch(pos1.y, pos1.x, '*');
        if (pos1.x == pos2.x && pos1.y == pos2.y)
            break;
        error2 = error * 2;
        if (error2 > -deltaY) {
            error -= deltaY;
            pos1.x += stepX;
        }
        if (error2 < deltaX) {
            error += deltaX;
            pos1.y += stepY;
        }
    }
    attroff(COLOR_PAIR(getColorPair(color)));
}

void arcade::Ncurses::drawRectangle(arcade::vector2f pos, arcade::vector2f size, arcade::rgb bcolor,
    arcade::rgb color, bool fill, float angle) const
{
    (void)angle;

    int minX = 0;
    int minY = 0;
    int maxX = 0;
    int maxY = 0;

    if (!this->_isOpen)
        return;
    minX = toScreenX(pos.x, this->_width);
    minY = toScreenY(pos.y, this->_height);
    maxX = minX + size.x;
    maxY = minY + size.y;
    attron(COLOR_PAIR(getBackgroundColorPair(fill ? color : bcolor)));
    for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {
            if (fill || y == minY || y == maxY || x == minX || x == maxX)
                mvaddch(y, x, ' ');
        }
    }
    attroff(COLOR_PAIR(getBackgroundColorPair(fill ? color : bcolor)));
}

void arcade::Ncurses::drawSprite(std::string path, float scale, arcade::vector2f origin, float angle) const
{
    (void)scale;
    (void)angle;

    std::size_t extensionPos = path.find_last_of('.') + 1;
    path = path.substr(0, extensionPos) + "ascii";

    std::ifstream file;
    std::string line;
    int x = toScreenX(origin.x, this->_width);
    int y = toScreenY(origin.y, this->_height);

    file.open(path.c_str());
    if (!file.is_open()) {
        this->drawText("[sprite]", origin);
        return;
    }

    while (std::getline(file, line)) {
        for (std::size_t i = 0; i < line.size(); i += 3, x++) {
            arcade::rgb color = getAsciiColor(line[i]);
            arcade::rgb bcolor = getAsciiColor(line[i + 1]);

            attron(COLOR_PAIR(getBothColorPair(color, bcolor)));
            mvaddch(y, x, line[i + 2]);
            attroff(COLOR_PAIR(getBothColorPair(color, bcolor)));
        }
        x -= line.size() / 3;
        y++;
    }
}

void arcade::Ncurses::drawText(std::string text, arcade::vector2f origin, arcade::rgb color,
    arcade::rgb fcolor, float scale, std::string font) const
{
    (void)fcolor;
    (void)scale;
    (void)font;

    int x = 0;
    int y = 0;

    if (!this->_isOpen)
        return;
    attron(COLOR_PAIR(getBothColorPair(color, fcolor)) | A_BOLD);
    x = toScreenX(origin.x, this->_width);
    y = toScreenY(origin.y, this->_height);
    mvprintw(y, x, "%s", text.c_str());
    attroff(COLOR_PAIR(getBothColorPair(color, fcolor)) | A_BOLD);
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
