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

std::shared_ptr<arcade::Event> arcade::SDL2::listen() const
{
    std::shared_ptr<arcade::Event> event = std::make_shared<arcade::Event>();
    SDL_Event SDL2event;

    if (!this->_isOpen)
        return event;
    while (SDL_PollEvent(&SDL2event) != 0) {
        switch (SDL2event.type) {
            case SDL_QUIT:
                event->type = arcade::EventType::Quit;
                return event;
            case SDL_KEYDOWN:
                if (SDL2event.key.keysym.sym == SDLK_q) {
                    event->type = arcade::EventType::Quit;
                    return event;
                }
                event->type = arcade::EventType::Key;
                event->status = true;
                switch (SDL2event.key.keysym.sym) {
                    case SDLK_LEFT:
                        event->key = 79;
                        return event;
                    case SDLK_RIGHT:
                        event->key = 80;
                        return event;
                    case SDLK_DOWN:
                        event->key = 81;
                        return event;
                    case SDLK_UP:
                        event->key = 82;
                        return event;
                    case SDLK_RETURN:
                    case SDLK_KP_ENTER:
                        event->key = 13;
                        return event;
                    default:
                        event->key = static_cast<char>(SDL2event.key.keysym.sym);
                        return event;
                }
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
    // std::this_thread::sleep_until(this->_nextFrameTime);
    SDL_RenderPresent(this->_renderer);
    this->_nextFrameTime = std::chrono::steady_clock::now() + std::chrono::milliseconds(1000 / FPS_LIMIT);
}

void arcade::SDL2::drawShape(std::vector<arcade::vector2f> points, arcade::rgb bcolor, arcade::rgb color, bool fill,
    arcade::vector2f origin, float angle) const 
{
    if (!this->_isOpen || points.empty())
        return;
    std::vector<SDL_Point> SDL2points;
    float rad = angle * static_cast<float>(M_PI) / 180.0f;
    float cosA = std::cos(rad);
    float sinA = std::sin(rad);
    for (const arcade::vector2f& p : points) {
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
    if (fill) {
        SDL_SetRenderDrawColor(this->_renderer, color.r, color.g, color.b, color.a);
        int minY = SDL2points[0].y + FILL_PADDING;
        int maxY = SDL2points[0].y - FILL_PADDING;
        for (const SDL_Point& p: SDL2points) {
            minY = std::min(minY, static_cast<int>(p.y + FILL_PADDING));
            maxY = std::max(maxY, static_cast<int>(p.y - FILL_PADDING));
        }
        std::vector<int> xpoints;
        int j = 0;
        int x = 0;
        int xi = 0, xj = 0;
        int yi = 0, yj = 0;
        for (int y = minY; y <= maxY; ++y) {
            xpoints.clear();
            j = SDL2points.size() - 1;
            for (std::size_t i = 0; i < SDL2points.size(); ++i) {
                xi = SDL2points[i].x;
                xj = SDL2points[j].x;
                yi = SDL2points[i].y;
                yj = SDL2points[j].y;
                if ((yi < y && yj >= y) || (yj < y && yi >= y)) {
                    x = xi + (y - yi) * (xj - xi) / (yj - yi);
                    xpoints.push_back(x);
                }
                j = i;
            }
            std::sort(xpoints.begin(), xpoints.end());
            int x1 = 0, x2 = 0;
            for (std::size_t k = 0; k + 1 < xpoints.size(); k += 2) {
                if (xpoints[k] < xpoints[k + 1]) {
                    x1 = xpoints[k] + FILL_PADDING;
                    x2 = xpoints[k + 1] - FILL_PADDING;
                } else if (xpoints[k] > xpoints[k + 1]) {
                    x1 = xpoints[k] - FILL_PADDING;
                    x2 = xpoints[k + 1] + FILL_PADDING;
                } else {
                    x1 = xpoints[k];
                    x2 = xpoints[k + 1];
                }
                SDL_RenderDrawLine(this->_renderer, x1, y, x2, y);
            }
        }
    }
    SDL_SetRenderDrawColor(this->_renderer, bcolor.r, bcolor.g, bcolor.b, color.a);
    SDL_RenderDrawLines(this->_renderer, SDL2points.data(), SDL2points.size());
    SDL_RenderDrawLine(this->_renderer,
        SDL2points.back().x, SDL2points.back().y,
        SDL2points.front().x, SDL2points.front().y
    );
}

void arcade::SDL2::drawSprite(std::string path, arcade::vector2f sheetOrigin, arcade::vector2f spriteSize, float scale, 
    arcade::vector2f origin, float angle) const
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
    rcSprite.w = spriteSize.x * scale;
    rcSprite.h = spriteSize.y * scale;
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
