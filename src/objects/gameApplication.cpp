#include "gameApplication.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace
{
constexpr int totalLevels = 3;
}

/**
 * @brief Construit la fenetre et initialise les composants de l'application.
 */
GameApplication::GameApplication()
    : window(sf::VideoMode(1500, 750), "Snake"),
      scoreManager("scores.json"),
      levelDuration(sf::seconds(30)),
      moveInterval(sf::milliseconds(100))
{
}

/**
 * @brief Initialise l'application puis execute sa boucle principale.
 */
int GameApplication::run()
{
    if (!menuRenderer.isReady())
    {
        std::cerr << menuRenderer.getError() << std::endl;
        return 1;
    }
    if (!scoreManager.isAvailable())
        std::cerr << scoreManager.getError() << std::endl;

    window.setFramerateLimit(60);

    while (window.isOpen())
    {
        const sf::Time elapsed = frameClock.restart();
        sf::Event event;
        while (window.pollEvent(event))
            processEvent(event);

        if (!window.isOpen())
            break;

        if (spaceKeyHeld && !sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
            spaceKeyHeld = false;

        update(elapsed);
        render();
    }
    return 0;
}

std::pair<int, int> GameApplication::gridDimensions() const
{
    switch (selectedGridSize)
    {
    case GridSize::Small:
        return {60, 30};
    case GridSize::Medium:
        return {80, 40};
    case GridSize::Large:
        return {100, 50};
    }
    return {100, 50};
}

std::string GameApplication::gridSizeLabel() const
{
    switch (selectedGridSize)
    {
    case GridSize::Small:
        return "Petite (60 x 30)";
    case GridSize::Medium:
        return "Moyenne (80 x 40)";
    case GridSize::Large:
        return "Grande (100 x 50)";
    }
    return "Grande (100 x 50)";
}

void GameApplication::changeGridSize(int direction)
{
    constexpr int sizeCount = 3;
    const int current = static_cast<int>(selectedGridSize);
    selectedGridSize = static_cast<GridSize>((current + direction + sizeCount) % sizeCount);
    if (selectedGridSize != GridSize::Large)
        wallsEnabled = false;
}

void GameApplication::startGame()
{
    const auto [width, height] = gridDimensions();
    tileSize = std::min(1500.0f / width, 750.0f / height);
    gameManager = std::make_unique<GameManager>(
        Grid(width, height, tileSize), std::vector<Snake>(), wallsEnabled);
    gameManager->getGrille().update(gameManager->getPossibleTiles());

    state = State::Playing;
    levelNumber = 1;
    accumulator = sf::Time::Zero;
    levelElapsed = sf::Time::Zero;
    window.setTitle("Snake - Niveau 1/" + std::to_string(totalLevels));
    levelClock.restart();
    frameClock.restart();
}

/**
 * @brief Traite un evenement et applique les transitions d'etat associees.
 */
void GameApplication::processEvent(const sf::Event &event)
{
    if (event.type == sf::Event::Closed)
    {
        window.close();
        return;
    }

    if (state == State::Menu && event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Left)
        {
            changeGridSize(-1);
        }
        else if (event.key.code == sf::Keyboard::Right)
        {
            changeGridSize(1);
        }
        else if (event.key.code == sf::Keyboard::M &&
                 selectedGridSize == GridSize::Large)
        {
            wallsEnabled = !wallsEnabled;
        }
        else if (event.key.code == sf::Keyboard::Enter)
        {
            startGame();
        }
        else if (event.key.code == sf::Keyboard::Escape)
        {
            window.close();
        }
    }
    else if (state == State::Playing)
    {
        if (event.type == sf::Event::KeyPressed &&
            event.key.code == sf::Keyboard::Space && !spaceKeyHeld)
        {
            spaceKeyHeld = true;
            levelElapsed += levelClock.restart();
            accumulator = sf::Time::Zero;
            state = State::Paused;
        }
        else
        {
            eventManager.update(window, event, gameManager->getSnakes()[0]);
        }
    }
    else if (state == State::Paused && event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Space && !spaceKeyHeld)
        {
            spaceKeyHeld = true;
            state = State::Playing;
            accumulator = sf::Time::Zero;
            levelClock.restart();
            frameClock.restart();
        }
        else if (event.key.code == sf::Keyboard::Escape)
        {
            window.close();
        }
    }
    else if (state == State::NameEntry)
    {
        handleNameEntryEvent(event);
    }
    else if (state == State::Summary && event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Escape)
        {
            window.close();
        }
        else if (event.key.code == sf::Keyboard::R ||
                 event.key.code == sf::Keyboard::Enter)
        {
            gameManager.reset();
            summaryMessage.clear();
            state = State::Menu;
            window.setTitle("Snake");
        }
    }
}

/**
 * @brief Gere la saisie, la validation ou l'annulation du nom du joueur.
 */
void GameApplication::handleNameEntryEvent(const sf::Event &event)
{
    if (event.type == sf::Event::TextEntered)
    {
        if (event.text.unicode >= 32 && event.text.unicode != 127 &&
            playerName.getSize() < 16)
            playerName += event.text.unicode;
        return;
    }
    if (event.type != sf::Event::KeyPressed)
        return;

    if (event.key.code == sf::Keyboard::BackSpace)
    {
        if (!playerName.isEmpty())
            playerName.erase(playerName.getSize() - 1);
    }
    else if (event.key.code == sf::Keyboard::Enter && !playerName.isEmpty())
    {
        const auto utf8Name = playerName.toUtf8();
        const std::string name(utf8Name.begin(), utf8Name.end());
        if (scoreManager.record(name, gameManager->getSnakes()[0].getScore()))
        {
            summaryMessage = "Score ajoute au classement !";
        }
        else
        {
            summaryMessage = scoreManager.getError();
            std::cerr << summaryMessage << std::endl;
        }
        state = State::Summary;
    }
    else if (event.key.code == sf::Keyboard::Escape)
    {
        summaryMessage = "Enregistrement annule.";
        state = State::Summary;
    }
}

/**
 * @brief Met a jour la manche en cours et ses elements a intervalle fixe.
 */
void GameApplication::update(sf::Time elapsed)
{
    if (state != State::Playing)
        return;

    if (levelElapsed + levelClock.getElapsedTime() >= levelDuration)
    {
        finishLevel();
        if (state != State::Playing)
            return;
    }

    accumulator += elapsed;
    while (accumulator >= moveInterval)
    {
        gameManager->updateSnakes(levelNumber);
        accumulator -= moveInterval;
    }
    gameManager->getGrille().update(gameManager->getPossibleTiles());
}

/**
 * @brief Termine la manche ou lance le parcours de sauvegarde du score.
 */
void GameApplication::finishLevel()
{
    if (levelNumber < totalLevels)
    {
        ++levelNumber;
        window.setTitle("Snake - Niveau " + std::to_string(levelNumber) +
                        "/" + std::to_string(totalLevels));
        gameManager->resetRound(levelNumber);
        accumulator = sf::Time::Zero;
        levelElapsed = sf::Time::Zero;
        levelClock.restart();
        gameManager->getGrille().update(gameManager->getPossibleTiles());
    }
    else if (!scoreManager.isAvailable())
    {
        summaryMessage = scoreManager.getError();
        state = State::Summary;
    }
    else if (scoreManager.qualifies(gameManager->getSnakes()[0].getScore()))
    {
        playerName.clear();
        state = State::NameEntry;
    }
    else
    {
        summaryMessage = "Votre score n'entre pas dans le top 10.";
        state = State::Summary;
    }
}

/**
 * @brief Affiche la vue correspondant a l'etat actuel de l'application.
 */
void GameApplication::render()
{
    if (state == State::Menu)
    {
        menuRenderer.drawMainMenu(
            window, scoreManager.getScores(),
            scoreManager.isAvailable() ? "" : scoreManager.getError(),
            gridSizeLabel(), selectedGridSize == GridSize::Large, wallsEnabled);
    }
    else if (state == State::Paused)
    {
        menuRenderer.drawPauseMenu(window, scoreManager.getScores(),
                                   scoreManager.isAvailable() ? "" : scoreManager.getError());
    }
    else if (state == State::NameEntry)
    {
        menuRenderer.drawNameEntry(window, playerName);
    }
    else if (state == State::Summary)
    {
        menuRenderer.drawSummary(window, gameManager->getSnakes()[0].getScore(),
                                 summaryMessage);
    }
    else
    {
        window.clear();
        gameManager->getGrille().draw(window);
        std::vector<Fruit> &fruits = gameManager->getGrille().getFruits();
        for (Fruit &fruit : fruits)
            fruit.draw(window, tileSize);
        for (Snake &snake : gameManager->getSnakes())
            snake.draw(window, tileSize);

        std::vector<SnakeScoreDisplay> scores;
        const std::vector<Snake> &snakes = gameManager->getSnakes();
        for (std::size_t i = 0; i < snakes.size(); ++i)
        {
            const std::string label = i == 0 ? "Joueur" : "IA " + std::to_string(i);
            scores.push_back({label, snakes[i].getScore(), snakes[i].getColor()});
        }
        menuRenderer.drawCurrentScores(window, scores);
        window.display();
    }
}
