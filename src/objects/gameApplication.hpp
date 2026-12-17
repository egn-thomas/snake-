#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <utility>

#include "eventManager.hpp"
#include "gameManager.hpp"
#include "highScoreManager.hpp"
#include "menuRenderer.hpp"

class GameApplication
{
public:
    GameApplication();
    int run();

private:
    enum class State
    {
        Menu,
        Playing,
        Paused,
        NameEntry,
        Summary
    };

    enum class GridSize
    {
        Small,
        Medium,
        Large
    };

    sf::RenderWindow window;
    std::unique_ptr<GameManager> gameManager;
    EventManager eventManager;
    HighScoreManager scoreManager;
    MenuRenderer menuRenderer;

    State state = State::Menu;
    GridSize selectedGridSize = GridSize::Large;
    bool wallsEnabled = false;
    int levelNumber = 1;
    bool spaceKeyHeld = false;
    float tileSize = 15.0f;
    sf::String playerName;
    std::string summaryMessage;

    sf::Clock frameClock;
    sf::Clock levelClock;
    sf::Time accumulator = sf::Time::Zero;
    sf::Time levelElapsed = sf::Time::Zero;
    sf::Time levelDuration;
    sf::Time moveInterval;

    std::pair<int, int> gridDimensions() const;
    std::string gridSizeLabel() const;
    void changeGridSize(int direction);
    void startGame();
    void processEvent(const sf::Event &event);
    void update(sf::Time elapsed);
    void render();
    void finishLevel();
    void handleNameEntryEvent(const sf::Event &event);
};
