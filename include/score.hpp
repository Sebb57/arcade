/*
** EPITECH PROJECT, 2026
** arcade
** File description:
** score.hpp
*/

#ifndef SCORE_HPP_
    #define SCORE_HPP_

#include <iostream>
#include <string>
#include <vector>

namespace arcade {
    struct ScoreEntry {
        std::string player;
        int score = -1;

        bool isValid() const noexcept
        {
            return !this->player.empty() && this->score >= 0;
        }
    };

    class ScoreUtils {
        public:
            static std::string getGameName(const std::string& gameIdentifier);
            static std::string getScoreFilePath(const std::string& gameIdentifier);
            static bool ensureScoreFile(const std::string& gameIdentifier);
            static ScoreEntry readBestScore(const std::string& gameIdentifier);
            static ScoreEntry readBestScore(const std::string& gameIdentifier, const std::string& player);
            static std::vector<ScoreEntry> readTopScores(const std::string& gameIdentifier, std::size_t limit = 3);
            static bool saveScore(const std::string& gameIdentifier, const std::string& player, int score);
    };

    std::string selectUsername();
}

#endif /* SCORE_HPP_ */
