/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Minesweeper.cpp
*/

#include "constants.hpp"
#include "Engine.hpp"
#include "Minesweeper.hpp"
#include <algorithm>
#include <memory>
#include <string>
#include <vector>

static std::vector<std::string> buildBoardLines(const std::vector<std::vector<int>>& map)
{
    std::vector<std::string> lines;

    if (map.empty())
        return lines;
    for (const auto& row : map) {
        std::string rowLine;

        for (std::size_t col = 0; col < row.size(); ++col) {
            if (col > 0)
                rowLine += " ";
            rowLine += std::to_string(row[col]);
        }
        lines.push_back(rowLine);
    }
    return lines;
}

static float computeBoardScale(const arcade::IGraphic& graphic, std::size_t maxLineWidth, std::size_t lineCount)
{
    const float usableWidth = graphic.percentageToPixelWidth(0.9);
    const float usableHeight = graphic.percentageToPixelHeight(0.9);
    const float charWidth = 12.0f;
    const float charHeight = 24.0f;
    const float widthScale = usableWidth / std::max(1.f, maxLineWidth * charWidth);
    const float heightScale = usableHeight / std::max(1.f, lineCount * charHeight);

    return std::clamp(std::min(widthScale, heightScale), 0.35f, 2.f);
}

static bool isTextTerm(std::size_t screenWidth, std::size_t screenHeight)
{
    return screenWidth <= 300 && screenHeight <= 100;
}

static arcade::vector2f toStableOrigin(const arcade::IGraphic& graphic,
    std::size_t x, std::size_t y, bool textTerm)
{
    if (!textTerm)
        return { graphic.pixelToPercentageWidth(x), graphic.pixelToPercentageHeight(y) };
    return { graphic.pixelToPercentageWidth(x) + 0.001f, graphic.pixelToPercentageHeight(y) + 0.001f };
}

arcade::Minesweeper::Minesweeper(Engine& engine) : AGame(engine)
{
    for (std::uint16_t i = 0; i < MINESWEEPER_SIZE; i++)
        this->_map.push_back(std::vector<int>(MINESWEEPER_SIZE, 0));
}

void arcade::Minesweeper::update(long deltaTime)
{
    (void) deltaTime;

    std::shared_ptr<arcade::IGraphic> graphic = this->_graphic.lock();
    std::queue<arcade::Event> event;

    if (!graphic || !graphic->isOpen())
        return;
    event = graphic->listen();
    if (event.empty())
        return;
    for(; !event.empty(); event.pop()) {
        if (event.front().type == arcade::EventType::Quit) {
            this->_engine.switchToMenu();
            return;
        }
    }
}

void arcade::Minesweeper::draw()
{
    std::shared_ptr<arcade::IGraphic> graphic = this->_graphic.lock();

    if (!graphic || !graphic->isOpen())
        return;

    std::vector<std::string> boardLines = buildBoardLines(this->_map);
    if (boardLines.empty())
        return;

    std::size_t maxLineWidth = 0;
    for (const std::string& line : boardLines)
        maxLineWidth = std::max(maxLineWidth, line.size());

    std::size_t lineCount = boardLines.size();
    float scale = computeBoardScale(*graphic, maxLineWidth, lineCount);

    std::size_t screenWidth = graphic->percentageToPixelWidth(1.0f);
    std::size_t screenHeight = graphic->percentageToPixelHeight(1.0f);
    bool textTerm = isTextTerm(screenWidth, screenHeight);

    std::size_t drawableWidth = screenWidth - 2;
    std::size_t drawableHeight = screenHeight - 2;

    float charWidth = textTerm ? 1 : 12 * scale;
    float lineHeight = textTerm ? 1 : 24 * scale;

    float boardWidth = maxLineWidth * charWidth;
    float boardHeight = lineCount * lineHeight;

    float startColumn = boardWidth < drawableWidth ? (drawableWidth - boardWidth) / 2 : 0;
    float startRow = boardHeight < drawableHeight ? (drawableHeight - boardHeight) / 2 : 0;

    if (textTerm) {
        startColumn += 1;
        startRow += 1;
    }

    graphic->clear();
    for (std::size_t row = 0; row < boardLines.size(); ++row) {
        const std::size_t x = startColumn;
        const std::size_t y = startRow + row * lineHeight;
        vector2f origin = toStableOrigin(*graphic, x, y, textTerm);

        graphic->drawText(boardLines[row], origin, {255, 255, 255, 255}, {0, 0, 0, 0}, scale);
    }
    graphic->update();
}

extern "C" {
    std::size_t type()
    {
        return TYPE_GAME;
    }

    arcade::IGame *factory(arcade::Engine& engine)
    {
        return new arcade::Minesweeper(engine);
    }
}
