#include <SFML/Graphics.hpp>
#include <glm/vec2.hpp>
#include <thread>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <fstream>

#include "./objects/eventManager.hpp"
#include "./objects/gameManager.hpp"

enum class GameState
{
    Playing,
    Summary
};

int main()
{
    GameState state = GameState::Playing;
    int roundNumber = 1;
    constexpr int totalRounds = 1;
    const sf::Time roundDuration = sf::seconds(30);

    int tilesize = 15;
    GameManager gameManager(Grid(100, 50, tilesize), std::vector<Snake>());
    EventManager eventManager;

    sf::RenderWindow window(sf::VideoMode(1500, 750), "The grid is working !");
    window.setFramerateLimit(60);

    // Set up the clock and accumulator for fixed time step
    sf::Clock clock;
    sf::Clock roundClock;
    sf::Time accumulator = sf::Time::Zero;
    const sf::Time moveInterval = sf::milliseconds(100);

    std::vector<Apple> &apples = gameManager.getGrille().getApples();
    gameManager.getGrille().update(gameManager.getPossibleTiles());

    // BOUCLE DU JEU
    while (window.isOpen())
    {
        sf::Time elapsed = clock.restart();
        accumulator += elapsed;

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (state == GameState::Playing)
                eventManager.update(window, event, gameManager.getSnakes()[0]);
            else if (event.type == sf::Event::Closed)
                window.close();
        }

        if (state == GameState::Playing && roundClock.getElapsedTime() >= roundDuration)
        {
            if (roundNumber < totalRounds)
            {
                ++roundNumber;
                gameManager.resetRound();
                accumulator = sf::Time::Zero;
                roundClock.restart();
                gameManager.getGrille().update(gameManager.getPossibleTiles());
            }
            else
            {
                state = GameState::Summary;
                std::ofstream summary("../scores.txt");
                summary << "Bilan final" << std::endl;
                for (std::size_t i = 0; i < gameManager.getSnakes().size(); ++i)
                {
                    summary << " | Serpent " << i + 1 << ": "
                            << std::fixed << std::setprecision(1)
                            << gameManager.getSnakes()[i].getScore() << std::endl;
                }
                summary.close();
            }
        }

        if (state == GameState::Playing)
        {
            while (accumulator >= moveInterval)
            {
                for (Snake &snake : gameManager.getSnakes())
                    snake.update(apples, gameManager.getGrille(), gameManager.getPossibleTiles());
                accumulator -= moveInterval;
            }

            gameManager.getGrille().update(gameManager.getPossibleTiles());
        }

        window.clear();

        // Dessin des éléments de la scène
        gameManager.getGrille().draw(window);
        for (Apple apple : apples)
        {
            apple.draw(window, tilesize);
        }
        gameManager.getSnakes()[0].draw(window, tilesize);
        gameManager.getSnakes()[1].draw(window, tilesize);
        gameManager.getSnakes()[2].draw(window, tilesize);
        gameManager.getSnakes()[3].draw(window, tilesize);

        window.display();
    }
    return 0;
}