/*
** EPITECH PROJECT, 2026
** arcade
** File description:
** SDL2.cpp
*/

#include "SDL2.hpp"
#include "IGraphic.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_video.h>
#include <algorithm>
#include <queue>
#include <thread>
#include "constants.hpp"
#include <cmath>

void arcade::SDL2::open(const std::size_t width, const std::size_t height, std::string title)
{
    if (this->_isOpen)
        return;
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
        return;
    if (IMG_Init(IMG_INIT_PNG) == 0) {
        SDL_Quit();
        return;
    }
    if (TTF_Init() == -1) {
        IMG_Quit();
        SDL_Quit();
        return;
    }
    this->_window = SDL_CreateWindow(title.c_str(),
        SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
        width, height, SDL_WINDOW_SHOWN);
    if (!this->_window) {
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return;
    }
    this->_renderer = SDL_CreateRenderer(this->_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!this->_renderer) {
        SDL_DestroyWindow(this->_window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return;
    }
    this->_nextFrameTime = std::chrono::steady_clock::now();
    this->_isOpen = true;
    this->_height = height;
    this->_width = width;
}

void arcade::SDL2::close()
{
    if (!this->_isOpen)
        return;
    SDL_DestroyRenderer(this->_renderer);
    SDL_DestroyWindow(this->_window);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    this->_isOpen = false;
}

std::queue<arcade::Event> arcade::SDL2::listen() const
{
    std::queue<arcade::Event> event;
    SDL_Event SDL2event;

    if (!this->_isOpen)
        return event;
    while (SDL_PollEvent(&SDL2event) != 0) {
        arcade::Event currentEvent{};
        switch (SDL2event.type) {
            case SDL_QUIT:
                currentEvent.type = arcade::EventType::Quit;
                event.push(currentEvent);
                return event;
            case SDL_KEYDOWN:
                if (SDL2event.key.keysym.sym == SDLK_q) {
                    currentEvent.type = arcade::EventType::Quit;
                    event.push(currentEvent);
                    break;
                }
                currentEvent.type = arcade::EventType::Key;
                currentEvent.status = true;
                switch (SDL2event.key.keysym.sym) {
                    case SDLK_LEFT:
                        currentEvent.key = 79;
                        event.push(currentEvent);
                        break;
                    case SDLK_RIGHT:
                        currentEvent.key = 80;
                        event.push(currentEvent);
                        break;
                    case SDLK_DOWN:
                        currentEvent.key = 81;
                        event.push(currentEvent);
                        break;
                    case SDLK_UP:
                        currentEvent.key = 82;
                        event.push(currentEvent);
                        break;
                    case SDLK_RETURN:
                    case SDLK_KP_ENTER:
                        currentEvent.key = 13;
                        event.push(currentEvent);
                        break;
                    default:
                        currentEvent.key = static_cast<char>(SDL2event.key.keysym.sym);
                        event.push(currentEvent);
                        break;
                }
                break;
        }
    }
    return event;
}

void arcade::SDL2::clear() const
{
    if (!this->_isOpen)
        return;
    SDL_SetRenderDrawColor(this->_renderer, 0, 0, 0, 255);
    SDL_RenderClear(this->_renderer);
}

void arcade::SDL2::update()
{
    if (!this->_isOpen)
        return;
    std::this_thread::sleep_until(this->_nextFrameTime);
    SDL_RenderPresent(this->_renderer);
    this->_nextFrameTime = std::chrono::steady_clock::now() + std::chrono::milliseconds(1000 / FPS_LIMIT);
}

void arcade::SDL2::drawLine(std::vector<arcade::vector2f> point, arcade::rgb color, arcade::vector2f origin, float angle) const
{
    if (!this->_isOpen || point.empty())
        return;
    std::vector<SDL_Point> SDL2points;
    float rad = angle * static_cast<float>(M_PI) / 180.0f;
    float cosA = std::cos(rad);
    float sinA = std::sin(rad);
    for (const arcade::vector2f& p : point) {
        arcade::vector2f rotated = p;
        if (angle != 0.0f) {
            float tx = p.x - origin.x;
            float ty = p.y - origin.y;
            float rx = tx * cosA - ty * sinA;
            float ry = tx * sinA + ty * cosA;
            rotated.x = rx + origin.x;
            rotated.y = ry + origin.y;
        }
        SDL_Point pt;
        pt.x = static_cast<int>(this->_width * rotated.x);
        pt.y = static_cast<int>(this->_height * rotated.y);
        SDL2points.push_back(pt);
    }
    SDL_RenderDrawLines(this->_renderer, SDL2points.data(), SDL2points.size());
    SDL_RenderDrawLine(this->_renderer,
        SDL2points.back().x, SDL2points.back().y,
        SDL2points.front().x, SDL2points.front().y
    );
}

void arcade::SDL2::drawRectangle(std::vector<arcade::vector2f> point, arcade::rgb bcolor, arcade::rgb color, bool fill, arcade::vector2f origin, float angle) const
{
    if (!this->_isOpen || point.empty())
        return;
    std::vector<SDL_Point> SDL2points;
    float rad = angle * static_cast<float>(M_PI) / 180.0f;
    float cosA = std::cos(rad);
    float sinA = std::sin(rad);
    for (const arcade::vector2f& p : point) {
        arcade::vector2f rotated = p;
        if (angle != 0.0f) {
            float tx = p.x - origin.x;
            float ty = p.y - origin.y;
            float rx = tx * cosA - ty * sinA;
            float ry = tx * sinA + ty * cosA;
            rotated.x = rx + origin.x;
            rotated.y = ry + origin.y;
        }
        SDL_Point pt;
        pt.x = static_cast<int>(this->_width * rotated.x);
        pt.y = static_cast<int>(this->_height * rotated.y);
        SDL2points.push_back(pt);
    }
    SDL_RenderDrawLines(this->_renderer, SDL2points.data(), SDL2points.size());
    SDL_RenderDrawLine(this->_renderer,
        SDL2points.back().x, SDL2points.back().y,
        SDL2points.front().x, SDL2points.front().y
    );
}

void arcade::SDL2::drawSprite(std::string path, float scale, arcade::vector2f origin, float angle) const
{
    SDL_Surface* surface = IMG_Load(path.c_str());
    if (!surface)
        return;
    SDL_Texture* texture = SDL_CreateTextureFromSurface(this->_renderer, surface);
    SDL_FreeSurface(surface);
    if (!texture)
        return;
    SDL_Rect rcSprite;
    rcSprite.x = origin.x * this->_width;
    rcSprite.y = origin.y * this->_height;
    int width = 0, height = 0;
    SDL_QueryTexture(texture, NULL, NULL, &width, &height);
    rcSprite.w = width * scale;
    rcSprite.h = height * scale;
    SDL_RenderCopyEx(this->_renderer, texture, NULL, &rcSprite, angle, NULL, SDL_FLIP_NONE);
    SDL_DestroyTexture(texture);
}

void arcade::SDL2::drawText(std::string text, arcade::vector2f origin,
    arcade::rgb color, arcade::rgb fcolor, float scale, std::string font) const
{
    if (!this->_isOpen)
        return;
    TTF_Font* SDL2Font = TTF_OpenFont(font.c_str(), 24);
    if (!SDL2Font) {
        return;
    }
    SDL_Color SDL2Color = {color.r, color.g, color.b, color.a};
    SDL_Surface* surfaceMessage = TTF_RenderText_Solid(SDL2Font, text.c_str(), SDL2Color);
    if (!surfaceMessage) {
        TTF_CloseFont(SDL2Font);
        return;
    }
    SDL_Texture* texture = SDL_CreateTextureFromSurface(this->_renderer, surfaceMessage);
    if (!texture) {
        SDL_FreeSurface(surfaceMessage);
        TTF_CloseFont(SDL2Font);
        return;
    }
    SDL_Rect rect;
    rect.x = origin.x * this->_width;
    rect.y = origin.y * this->_height;
    rect.w = surfaceMessage->w;
    rect.h = surfaceMessage->h;
    SDL_RenderCopy(this->_renderer, texture, NULL, &rect);
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surfaceMessage);
    TTF_CloseFont(SDL2Font);
}

extern "C" {
    std::size_t type()
    {
        return TYPE_GRAPHIC;
    }

    arcade::IGraphic *factory(arcade::Engine& engine)
    {
        return new arcade::SDL2(engine);
    }
}
