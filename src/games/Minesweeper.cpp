/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** Minesweeper.cpp
*/

#include "constants.hpp"
#include "Engine.hpp"
#include "Minesweeper.hpp"
#include "score.hpp"
#include <algorithm>
#include <queue>
#include <memory>
#include <random>
#include <string>
#include <vector>

static std::string cellToText(int value, bool revealed, bool flagged, bool selected, bool textTerm)
{
    (void)selected;
    (void)textTerm;

    if (flagged && !revealed)
        return MINESWEEPER_FLAG_CHAR;
    if (!revealed)
        return MINESWEEPER_HIDDEN_CHAR;
    if (value == MINESWEEPER_MINE_VALUE)
        return MINESWEEPER_MINE_CHAR;
    if (value == 0)
        return MINESWEEPER_SAFE_CHAR;
    return std::to_string(value);
}

static arcade::rgb getCellColor(int value, bool revealed, bool flagged, bool selected)
{
    if (selected)
        return {255, 220, 90, 255};
    if (flagged && !revealed)
        return {255, 90, 90, 255};
    if (!revealed)
        return {180, 180, 180, 255};
    switch (value) {
        case MINESWEEPER_MINE_VALUE:
            return {255, 80, 80, 255};
        case 0:
            return {210, 210, 210, 255};
        case 1:
            return {80, 160, 255, 255};
        case 2:
            return {80, 220, 120, 255};
        case 3:
            return {255, 110, 110, 255};
        case 4:
            return {0, 0, 200, 255};
        case 5:
            return {200, 0, 0, 255};
        case 6:
            return {90, 200, 210, 255};
        case 7:
            return {127, 127, 127, 255};
        case 8:
            return {180, 180, 180, 255};
        default:
            return {255, 255, 255, 255};
    }
}

static float computeBoardScale(const arcade::IGraphic& graphic, std::size_t maxLineWidth, std::size_t lineCount, bool textTerm)
{
    const float usableWidth = graphic.percentageToPixelWidth(textTerm ? 0.9 : 0.86);
    const float usableHeight = graphic.percentageToPixelHeight(textTerm ? 0.9 : 0.82);
    const float charWidth = 12;
    const float charHeight = 24;
    const float widthScale = usableWidth / std::max(1.f, maxLineWidth * charWidth);
    const float heightScale = usableHeight / std::max(1.f, lineCount * charHeight);

    return std::clamp(std::min(widthScale, heightScale), 0.35f, 2.f);
}

static bool isTextTerm(std::size_t screenWidth, std::size_t screenHeight)
{
    return screenWidth <= 300 && screenHeight <= 100;
}

static arcade::vector2f toStableOrigin(const arcade::IGraphic& graphic, std::size_t x, std::size_t y, bool textTerm)
{
    if (!textTerm)
        return { graphic.pixelToPercentageWidth(x), graphic.pixelToPercentageHeight(y) };
    return { graphic.pixelToPercentageWidth(x) + 0.001f, graphic.pixelToPercentageHeight(y) + 0.001f };
}

static arcade::vector2f getCenteredTextOrigin(const std::shared_ptr<arcade::IGraphic>& graphic, std::size_t screenWidth, std::size_t y, const std::string& text, bool textTerm)
{
    if (!textTerm)
        return {0.42, 0.55};
    std::size_t x = screenWidth > text.size() ? (screenWidth - text.size()) / 2 : 0;

    return toStableOrigin(*graphic, x, y, true);
}

static void drawWinMessage(const std::shared_ptr<arcade::IGraphic>& graphic, std::size_t screenWidth, std::size_t screenHeight, bool textTerm)
{
    const std::string message = "You won!";
    arcade::vector2f origin;
    float scale = textTerm ? 1 : 2;

    if (textTerm) {
        std::size_t x = screenWidth > message.size() ? (screenWidth - message.size()) / 2 : 0;
        std::size_t y = screenHeight / 2;

        origin = toStableOrigin(*graphic, x, y, true);
    } else {
        origin = {0.43, 0.45};
    }
    graphic->drawText(message, origin, {255, 220, 90, 255}, {0, 0, 0, 0}, scale);
}

static std::string getTimerText(long long remainingTimeNs)
{
    long long remainingSeconds = std::max(0ll, (remainingTimeNs + NANOSECONDS_PER_SECOND - 1) / NANOSECONDS_PER_SECOND);

    return "Time left: " + std::to_string(remainingSeconds) + "s";
}

static std::string getScoreText(int score)
{
    return "Score: " + std::to_string(score);
}

static std::string getRemainingMinesText(std::size_t flaggedCount)
{
    const int remainingMines = static_cast<int>(MINESWEEPER_MINE_COUNT) - static_cast<int>(flaggedCount);

    return "Mines left: " + std::to_string(remainingMines);
}

arcade::Minesweeper::Minesweeper(Engine& engine) : AGame(engine)
{
    this->initializeMap();
}

void arcade::Minesweeper::initializeMap()
{
    this->_map.assign(MINESWEEPER_SIZE, std::vector<int>(MINESWEEPER_SIZE, 0));
    this->_revealed.assign(MINESWEEPER_SIZE, std::vector<bool>(MINESWEEPER_SIZE, false));
    this->_flagged.assign(MINESWEEPER_SIZE, std::vector<bool>(MINESWEEPER_SIZE, false));
    this->_gameState = PLAYING;
}

bool arcade::Minesweeper::isInside(const int row, const int col) const
{
    return row >= 0 && col >= 0 && row < MINESWEEPER_SIZE && col < MINESWEEPER_SIZE;
}

bool arcade::Minesweeper::isProtectedCell(std::size_t row, std::size_t col, std::size_t safeRow, std::size_t safeCol) const
{
    int rowDistance = std::abs(static_cast<int>(row) - static_cast<int>(safeRow));
    int colDistance = std::abs(static_cast<int>(col) - static_cast<int>(safeCol));

    return rowDistance <= 1 && colDistance <= 1;
}

void arcade::Minesweeper::placeMines(std::size_t safeRow, std::size_t safeCol)
{
    std::vector<std::size_t> cells;

    cells.reserve(MINESWEEPER_SIZE * MINESWEEPER_SIZE);
    for (std::size_t row = 0; row < MINESWEEPER_SIZE; row++) {
        for (std::size_t col = 0; col < MINESWEEPER_SIZE; col++) {
            if (this->isProtectedCell(row, col, safeRow, safeCol))
                continue;
            cells.push_back(row * MINESWEEPER_SIZE + col);
        }
    }

    static std::random_device randomDevice;
    static std::mt19937 generator(randomDevice());

    std::shuffle(cells.begin(), cells.end(), generator);
    for (std::size_t index = 0; index < MINESWEEPER_MINE_COUNT && index < cells.size(); index++) {
        std::size_t value = cells[index];
        std::size_t row = value / MINESWEEPER_SIZE;
        std::size_t col = value % MINESWEEPER_SIZE;

        this->_map[row][col] = MINESWEEPER_MINE_VALUE;
    }
    this->computeHints();
}

void arcade::Minesweeper::computeHints()
{
    for (std::size_t row = 0; row < MINESWEEPER_SIZE; row++) {
        for (std::size_t col = 0; col < MINESWEEPER_SIZE; col++) {
            if (this->_map[row][col] == MINESWEEPER_MINE_VALUE)
                continue;
            int count = 0;

            for (int deltaRow = -1; deltaRow <= 1; deltaRow++) {
                for (int deltaCol = -1; deltaCol <= 1; deltaCol++) {
                    if (deltaRow == 0 && deltaCol == 0)
                        continue;
                    const int nextRow = row + deltaRow;
                    const int nextCol = col + deltaCol;

                    if (this->isInside(nextRow, nextCol) && this->_map[nextRow][nextCol] == MINESWEEPER_MINE_VALUE)
                        count += 1;
                }
            }
            this->_map[row][col] = count;
        }
    }
}

void arcade::Minesweeper::revealCell(std::size_t row, std::size_t col)
{
    std::queue<std::pair<std::size_t, std::size_t>> pending;

    if (this->_revealed[row][col] || this->_flagged[row][col])
        return;
    pending.push({row, col});
    while (!pending.empty()) {
        std::pair<std::size_t, std::size_t> current = pending.front();
        std::size_t currentRow = current.first;
        std::size_t currentCol = current.second;

        pending.pop();
        if (this->_revealed[currentRow][currentCol])
            continue;
        this->_revealed[currentRow][currentCol] = true;
        if (this->_map[currentRow][currentCol] != 0)
            continue;

        for (int deltaRow = -1; deltaRow <= 1; deltaRow++) {
            for (int deltaCol = -1; deltaCol <= 1; deltaCol++) {
                if (deltaRow == 0 && deltaCol == 0)
                    continue;
                int nextRow = currentRow + deltaRow;
                int nextCol = currentCol + deltaCol;

                if (!this->isInside(nextRow, nextCol))
                    continue;
                if (this->_revealed[nextRow][nextCol] || this->_flagged[nextRow][nextCol]
                    || this->_map[nextRow][nextCol] == MINESWEEPER_MINE_VALUE)
                    continue;
                pending.push({nextRow, nextCol});
            }
        }
    }
}

void arcade::Minesweeper::toggleFlag(std::size_t row, std::size_t col)
{
    if (this->_firstMove || this->_revealed[row][col])
        return;
    this->_flagged[row][col] = !this->_flagged[row][col];
}

arcade::Minesweeper::GameState arcade::Minesweeper::getGameState() const
{
    for (std::size_t row = 0; row < MINESWEEPER_SIZE; row++) {
        for (std::size_t col = 0; col < MINESWEEPER_SIZE; col++) {
            if (this->_map[row][col] == MINESWEEPER_MINE_VALUE && this->_revealed[row][col])
                return LOSE;
        }
    }
    if (this->countRevealedSafeCells() == (MINESWEEPER_SIZE * MINESWEEPER_SIZE) - MINESWEEPER_MINE_COUNT)
        return WIN;
    return PLAYING;
}

std::size_t arcade::Minesweeper::countRevealedSafeCells() const
{
    std::size_t revealedSafeCells = 0;

    for (std::size_t row = 0; row < MINESWEEPER_SIZE; row++) {
        for (std::size_t col = 0; col < MINESWEEPER_SIZE; col++) {
            if (this->_map[row][col] != MINESWEEPER_MINE_VALUE && this->_revealed[row][col])
                revealedSafeCells += 1;
        }
    }
    return revealedSafeCells;
}

std::size_t arcade::Minesweeper::countFlaggedCells() const
{
    std::size_t flaggedCells = 0;

    for (const auto& row : this->_flagged)
        flaggedCells += std::count(row.begin(), row.end(), true);
    return flaggedCells;
}

int arcade::Minesweeper::getScore() const
{
    const std::size_t totalCells = MINESWEEPER_SIZE * MINESWEEPER_SIZE;
    const std::size_t safeCells = totalCells - MINESWEEPER_MINE_COUNT;
    const long long initialTimeNs = NANOSECONDS_PER_SECOND * MINESWEEPER_TIME_LIMIT_SECONDS;
    const std::size_t revealedSafeCells = this->countRevealedSafeCells();
    const int revealScore = (revealedSafeCells * 500 + safeCells / 2) / safeCells;
    const int timeScore = this->_gameState == WIN ? (this->_remainingTimeNs * 500 + initialTimeNs / 2) / initialTimeNs : 0;

    return std::clamp(revealScore + timeScore, 0, 1000);
}

void arcade::Minesweeper::saveScoreIfNeeded()
{
    if (this->_scoreSaved || this->_gameState == PLAYING)
        return;
    arcade::ScoreUtils::saveScore("minesweeper", this->_engine.getUsername(), this->getScore());
    this->_scoreSaved = true;
}

void arcade::Minesweeper::update(long deltaTime)
{
    std::shared_ptr<arcade::IGraphic> graphic = this->_graphic.lock();
    std::queue<arcade::Event> event;

    if (!graphic || !graphic->isOpen())
        return;
    if (this->_gameState == PLAYING) {
        this->_remainingTimeNs = std::max(0ll, this->_remainingTimeNs - deltaTime);
        if (this->_remainingTimeNs == 0) {
            this->_gameState = LOSE;
            this->saveScoreIfNeeded();
            return;
        }
    }
    event = graphic->listen();
    for(; !event.empty(); event.pop()) {
        if (event.front().type == arcade::EventType::Quit) {
            this->_engine.switchToMenu();
            return;
        }
        if (event.front().type == arcade::EventType::Key && event.front().status) {
            if (event.front().key == ARCADE_KEY_ESCAPE) {
                this->_engine.stopEngine();
                return;
            }
            if (event.front().key == ARCADE_KEY_RESTART) {
                this->_engine.restartGame();
                return;
            }
            if (event.front().key == ARCADE_KEY_NEXT_GAME) {
                this->_engine.nextGame();
                return;
            }
            if (event.front().key == ARCADE_KEY_NEXT_GRAPHIC) {
                this->_engine.nextGraphic();
                return;
            }
            if (this->_gameState != PLAYING)
                continue;
            switch (event.front().key) {
                case ARCADE_KEY_LEFT:
                    if (this->_cursorCol > 0)
                        this->_cursorCol -= 1;
                    break;
                case ARCADE_KEY_RIGHT:
                    if (this->_cursorCol + 1 < MINESWEEPER_SIZE)
                        this->_cursorCol += 1;
                    break;
                case ARCADE_KEY_UP:
                    if (this->_cursorRow > 0)
                        this->_cursorRow -= 1;
                    break;
                case ARCADE_KEY_DOWN:
                    if (this->_cursorRow + 1 < MINESWEEPER_SIZE)
                        this->_cursorRow += 1;
                    break;
                case ARCADE_KEY_ENTER:
                    if (this->_firstMove) {
                        this->placeMines(this->_cursorRow, this->_cursorCol);
                        this->_firstMove = false;
                    }
                    this->revealCell(this->_cursorRow, this->_cursorCol);
                    this->_gameState = this->getGameState();
                    this->saveScoreIfNeeded();
                    break;
                case ARCADE_KEY_SPACE:
                    this->toggleFlag(this->_cursorRow, this->_cursorCol);
                    break;
                default:
                    break;
            }
        }
    }
}

void arcade::Minesweeper::draw()
{
    std::shared_ptr<arcade::IGraphic> graphic = this->_graphic.lock();

    if (!graphic || !graphic->isOpen())
        return;
    this->saveScoreIfNeeded();
    if (this->_map.empty() || this->_revealed.size() != this->_map.size())
        return;

    std::size_t screenWidth = graphic->percentageToPixelWidth(1);
    std::size_t screenHeight = graphic->percentageToPixelHeight(1);
    bool textTerm = isTextTerm(screenWidth, screenHeight);
    const std::string timerText = getTimerText(this->_remainingTimeNs);
    const std::string scoreText = getScoreText(this->getScore());
    const std::string remainingMinesText = getRemainingMinesText(this->countFlaggedCells());
    std::size_t lineCount = this->_map.size() + 3;
    std::size_t columnCount = this->_map.front().size();

    std::size_t drawableWidth = screenWidth - 2;
    std::size_t drawableHeight = screenHeight - 2;

    std::size_t boardWidthChars = textTerm ? columnCount * 2 : columnCount * 3;
    float scale = computeBoardScale(*graphic, boardWidthChars, lineCount, textTerm);
    float cellWidth = textTerm ? 2 : 28 * scale;
    float cellHeight = textTerm ? 1 : 30 * scale;
    float boardWidth = columnCount * cellWidth;
    float statusHeight = textTerm ? 3 * cellHeight : 1.95 * cellHeight;
    float boardHeight = this->_map.size() * cellHeight;

    float startColumn = boardWidth < drawableWidth ? (drawableWidth - boardWidth) / 2 : 0;
    float boardStartRow = boardHeight < drawableHeight ? (drawableHeight - boardHeight) / 2 : 0;
    float startRow = boardStartRow - statusHeight;
    const float verticalOffset = textTerm ? 0 : cellHeight * 0.75;

    if (textTerm) {
        startColumn += 1;
        startRow = std::max(1.f, startRow + 1);
    } else
        startRow = std::max(8.f, startRow - verticalOffset);

    graphic->clear();
    if (this->_gameState == WIN) {
        drawWinMessage(graphic, screenWidth, screenHeight, textTerm);
        graphic->drawText(scoreText, getCenteredTextOrigin(graphic, screenWidth, (screenHeight / 2) + 1, scoreText, textTerm), {255, 220, 90, 255}, {0, 0, 0, 0}, textTerm ? 1 : 1.2);
        graphic->update();
        return;
    }

    const float statusScale = textTerm ? 1 : std::clamp(scale * 0.58f, 0.55f, 0.9f);
    const vector2f timerOrigin = toStableOrigin(*graphic, startColumn, startRow, textTerm);
    const vector2f scoreOrigin = toStableOrigin(*graphic, startColumn, startRow + (textTerm ? cellHeight : cellHeight * 0.6), textTerm);
    const vector2f remainingMinesOrigin = toStableOrigin(*graphic, startColumn, startRow + (textTerm ? 2 * cellHeight : cellHeight * 1.2), textTerm);

    graphic->drawText(timerText, timerOrigin, {255, 220, 90, 255}, {0, 0, 0, 0}, statusScale);
    graphic->drawText(scoreText, scoreOrigin, {120, 220, 120, 255}, {0, 0, 0, 0}, statusScale);
    graphic->drawText(remainingMinesText, remainingMinesOrigin, {255, 120, 120, 255}, {0, 0, 0, 0}, statusScale);
    for (std::size_t row = 0; row < this->_map.size(); row++) {
        for (std::size_t col = 0; col < columnCount; col++) {
            const bool selected = row == this->_cursorRow && col == this->_cursorCol;
            const bool isMine = this->_map[row][col] == MINESWEEPER_MINE_VALUE;
            const bool revealed = this->_revealed[row][col] || (this->_gameState == LOSE && isMine);
            const bool flagged = this->_flagged[row][col] && !(this->_gameState == LOSE && isMine);
            float x = startColumn + col * cellWidth;
            float y = startRow + statusHeight + row * cellHeight;
            vector2f origin = toStableOrigin(*graphic, x, y, textTerm);
            rgb color = getCellColor(this->_map[row][col], revealed, flagged, selected);
            rgb background = {0, 0, 0, 0};

            if (!textTerm) {
                background = selected ? rgb{60, 60, 60, 255} : rgb{20, 20, 20, 255};
                graphic->drawRectangle(origin, {cellWidth - 4, cellHeight - 4}, color, background, true);
            }
            graphic->drawText(cellToText(this->_map[row][col], revealed, flagged, selected, textTerm),
                origin + (textTerm ? vector2f{0, 0} : vector2f{8.f / screenWidth, 2.f / screenHeight}),
                color, {0, 0, 0, 0}, scale);
        }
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
