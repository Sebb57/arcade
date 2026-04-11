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
                        currentEvent.key = ARCADE_KEY_LEFT;
                        event.push(currentEvent);
                        break;
                    case SDLK_RIGHT:
                        currentEvent.key = ARCADE_KEY_RIGHT;
                        event.push(currentEvent);
                        break;
                    case SDLK_DOWN:
                        currentEvent.key = ARCADE_KEY_DOWN;
                        event.push(currentEvent);
                        break;
                    case SDLK_UP:
                        currentEvent.key = ARCADE_KEY_UP;
                        event.push(currentEvent);
                        break;
                    case SDLK_RETURN:
                    case SDLK_KP_ENTER:
                        currentEvent.key = ARCADE_KEY_ENTER;
                        event.push(currentEvent);
                        break;
                    case SDLK_ESCAPE:
                        currentEvent.key = ARCADE_KEY_ESCAPE;
                        event.push(currentEvent);
                        break;
                    case SDLK_SPACE:
                        currentEvent.key = ARCADE_KEY_SPACE;
                        event.push(currentEvent);
                        break;
                    case SDLK_a:
                        currentEvent.key = ARCADE_KEY_NEXT_GAME;
                        event.push(currentEvent);
                        break;
                    case SDLK_z:
                        currentEvent.key = ARCADE_KEY_NEXT_GRAPHIC;
                        event.push(currentEvent);
                        break;
                    case SDLK_r:
                        currentEvent.key = ARCADE_KEY_RESTART;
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

void arcade::SDL2::drawLine(arcade::vector2f pos, float length, arcade::rgb color, float angle) const
{
    if (!this->_isOpen)
        return;
    SDL_SetRenderDrawColor(this->_renderer, color.r, color.g, color.b, 255);
    float rad = angle * static_cast<float>(M_PI) / 180.0f;
    float cosA = std::cos(rad);
    float sinA = std::sin(rad);
    arcade::vector2f end;
    end.x = pos.x + length * cosA;
    end.y = pos.y + length * sinA;
    int x1 = static_cast<int>(this->_width * pos.x);
    int y1 = static_cast<int>(this->_height * pos.y);
    int x2 = static_cast<int>(this->_width * end.x);
    int y2 = static_cast<int>(this->_height * end.y);
    SDL_RenderDrawLine(this->_renderer, x1, y1, x2, y2);
}

void arcade::SDL2::drawRectangle(arcade::vector2f pos, arcade::vector2f size,
    arcade::rgb bcolor, arcade::rgb color, bool fill, float angle) const
{
    if (!this->_isOpen)
        return;
    SDL_FRect rect;
    rect.x = this->_width * pos.x;
    rect.y = this->_height * pos.y;
    rect.w = this->_width * size.x;
    rect.h = this->_height * size.y;
    if (fill) {
        SDL_SetRenderDrawColor(this->_renderer, color.r, color.g, color.b, 255);
        SDL_RenderFillRectF(this->_renderer, &rect);
    }
    SDL_SetRenderDrawColor(this->_renderer, bcolor.r, bcolor.g, bcolor.b, 255);
    SDL_RenderDrawRectF(this->_renderer, &rect);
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
