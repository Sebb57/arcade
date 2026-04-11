/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** ScoreUtils.cpp
*/

#include "score.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

static std::string getBaseName(const std::string& path)
{
    std::size_t slashPos = path.find_last_of('/');

    if (slashPos == std::string::npos)
        return path;
    return path.substr(slashPos + 1);
}

static std::string removeExtension(const std::string& fileName)
{
    std::size_t dotPos = fileName.find_last_of('.');

    if (dotPos == std::string::npos)
        return fileName;
    return fileName.substr(0, dotPos);
}

static bool createScoresDirectory()
{
    namespace fs = std::filesystem;

    if (fs::exists("scores"))
        return fs::is_directory("scores");
    return fs::create_directory("scores");
}

static bool isNumber(const std::string& value)
{
    return !value.empty() && std::all_of(value.begin(), value.end(), [](unsigned char c) {
        return std::isdigit(c);
    });
}

static arcade::ScoreEntry getBestEntry(const std::vector<arcade::ScoreEntry>& entries)
{
    arcade::ScoreEntry bestEntry;

    for (const arcade::ScoreEntry& entry : entries) {
        if (!entry.isValid())
            continue;
        if (!bestEntry.isValid() || entry.score > bestEntry.score)
            bestEntry = entry;
    }
    return bestEntry;
}

static std::vector<arcade::ScoreEntry> getSortedEntries(std::vector<arcade::ScoreEntry> entries)
{
    std::sort(entries.begin(), entries.end(), [](const arcade::ScoreEntry& left, const arcade::ScoreEntry& right) {
        if (left.score != right.score)
            return left.score > right.score;
        return left.player < right.player;
    });
    return entries;
}

static std::vector<arcade::ScoreEntry> readScoreEntries(const std::string& gameIdentifier)
{
    std::ifstream scoreFile(arcade::ScoreUtils::getScoreFilePath(gameIdentifier));
    std::vector<arcade::ScoreEntry> entries;
    std::string firstLine;

    if (!scoreFile.is_open())
        return entries;
    while (std::getline(scoreFile, firstLine)) {
        arcade::ScoreEntry entry;
        std::size_t separatorPos = firstLine.find(':');

        if (separatorPos != std::string::npos) {
            entry.player = firstLine.substr(0, separatorPos);
            try {
                entry.score = std::stoi(firstLine.substr(separatorPos + 1));
            } catch (const std::exception&) {
                continue;
            }
            if (entry.isValid())
                entries.push_back(entry);
            continue;
        }
        if (!isNumber(firstLine))
            continue;
        if (!std::getline(scoreFile, entry.player))
            break;
        try {
            entry.score = std::stoi(firstLine);
        } catch (const std::exception&) {
            continue;
        }
        if (entry.isValid())
            entries.push_back(entry);
    }
    return entries;
}

static bool writeScoreEntries(const std::string& gameIdentifier, const std::vector<arcade::ScoreEntry>& entries)
{
    std::ofstream scoreFile(arcade::ScoreUtils::getScoreFilePath(gameIdentifier), std::ios::trunc);

    if (!scoreFile.is_open())
        return false;
    for (const arcade::ScoreEntry& entry : entries) {
        if (!entry.isValid())
            continue;
        scoreFile << entry.player << ":" << entry.score << std::endl;
        if (!scoreFile.good())
            return false;
    }
    return true;
}

std::string arcade::ScoreUtils::getGameName(const std::string& gameIdentifier)
{
    std::string gameName = removeExtension(getBaseName(gameIdentifier));

    if (gameName.find("arcade_") == 0)
        gameName = gameName.substr(7);
    return gameName;
}

std::string arcade::ScoreUtils::getScoreFilePath(const std::string& gameIdentifier)
{
    return "scores/" + getGameName(gameIdentifier) + ".scores";
}

bool arcade::ScoreUtils::ensureScoreFile(const std::string& gameIdentifier)
{
    std::ofstream scoreFile;

    if (!createScoresDirectory())
        return false;
    scoreFile.open(getScoreFilePath(gameIdentifier), std::ios::app);
    return scoreFile.good();
}

arcade::ScoreEntry arcade::ScoreUtils::readBestScore(const std::string& gameIdentifier)
{
    return getBestEntry(readScoreEntries(gameIdentifier));
}

arcade::ScoreEntry arcade::ScoreUtils::readBestScore(const std::string& gameIdentifier, const std::string& player)
{
    std::vector<arcade::ScoreEntry> entries = readScoreEntries(gameIdentifier);
    arcade::ScoreEntry bestEntry;

    for (const arcade::ScoreEntry& entry : entries) {
        if (!entry.isValid() || entry.player != player)
            continue;
        if (!bestEntry.isValid() || entry.score > bestEntry.score)
            bestEntry = entry;
    }
    return bestEntry;
}

std::vector<arcade::ScoreEntry> arcade::ScoreUtils::readTopScores(const std::string& gameIdentifier, std::size_t limit)
{
    std::vector<arcade::ScoreEntry> entries = getSortedEntries(readScoreEntries(gameIdentifier));

    if (entries.size() > limit)
        entries.resize(limit);
    return entries;
}

bool arcade::ScoreUtils::saveScore(const std::string& gameIdentifier, const std::string& player, int score)
{
    std::vector<arcade::ScoreEntry> entries;
    bool playerFound = false;

    if (player.empty() || score < 0)
        return false;
    if (!ensureScoreFile(gameIdentifier))
        return false;
    entries = readScoreEntries(gameIdentifier);
    for (arcade::ScoreEntry& entry : entries) {
        if (entry.player != player)
            continue;
        playerFound = true;
        if (entry.score >= score)
            return false;
        entry.score = score;
        return writeScoreEntries(gameIdentifier, entries);
    }
    if (!playerFound)
        entries.push_back({player, score});
    return writeScoreEntries(gameIdentifier, entries);
}
