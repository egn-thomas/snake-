#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

#include "highScoreManager.hpp"

struct SnakeScoreDisplay
{
    std::string label;
    float score;
    sf::Color color;
};

class MenuRenderer
{
public:
    MenuRenderer();

    bool isReady() const;
    const std::string &getError() const;
    void drawMainMenu(sf::RenderWindow &window, const std::vector<HighScore> &scores,
                      const std::string &leaderboardError,
                      const std::string &gridSize, bool wallsAvailable,
                      bool wallsEnabled) const;
    void drawPauseMenu(sf::RenderWindow &window, const std::vector<HighScore> &scores,
                       const std::string &leaderboardError) const;
    void drawNameEntry(sf::RenderWindow &window, const sf::String &name) const;
    void drawSummary(sf::RenderWindow &window, float score,
                     const std::string &message) const;
    void drawCurrentScores(sf::RenderWindow &window,
                           const std::vector<SnakeScoreDisplay> &scores) const;

private:
    sf::Font font;
    std::string error;

    bool loadFont();
    void drawCenteredText(sf::RenderWindow &window, const sf::String &text,
                          unsigned int size, sf::Color color,
                          float centerX, float y) const;
    void drawLeaderboard(sf::RenderWindow &window,
                         const std::vector<HighScore> &scores,
                         float firstRowY) const;
    void drawLeaderboardMenu(sf::RenderWindow &window, const std::string &title,
                             const std::vector<HighScore> &scores,
                             const std::string &leaderboardError,
                             const std::string &primaryAction) const;
};
