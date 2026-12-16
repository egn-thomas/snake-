#pragma once

#include <SFML/Graphics.hpp>
#include <string>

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

    sf::RenderWindow window;
    GameManager gameManager;
    EventManager eventManager;
    HighScoreManager scoreManager;
    MenuRenderer menuRenderer;

    State state = State::Menu;
    int levelNumber = 1;
    bool spaceKeyHeld = false;
    sf::String playerName;
    std::string summaryMessage;

    sf::Clock frameClock;
    sf::Clock levelClock;
    sf::Time accumulator = sf::Time::Zero;
    sf::Time levelElapsed = sf::Time::Zero;
    sf::Time levelDuration;
    sf::Time moveInterval;

    void processEvent(const sf::Event &event);
    void update(sf::Time elapsed);
    void render();
    void finishLevel();
    void handleNameEntryEvent(const sf::Event &event);
};
