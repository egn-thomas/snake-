#include <SFML/Graphics.hpp>
#include <glm/vec2.hpp>
#include <thread>
#include <chrono>
#include "./objects/eventManager.hpp"
#include "./objects/gameManager.hpp"

int main()
{
    int tilesize = 15;
    GameManager gameManager(Grid(100, 50, tilesize), std::vector<Snake>());
    EventManager eventManager;

    sf::RenderWindow window(sf::VideoMode(1500, 750), "The grid is working !");
    window.setFramerateLimit(60);

    // Set up the clock and accumulator for fixed time step
    sf::Clock clock;
    sf::Time accumulator = sf::Time::Zero;
    const sf::Time moveInterval = sf::milliseconds(100);

    std::vector<Apple> &apples = gameManager.getGrille().getApples();

    while (window.isOpen())
    {
        sf::Time elapsed = clock.restart();
        accumulator += elapsed;

        sf::Event event;
        while (window.pollEvent(event))
        {
            eventManager.update(window, event, gameManager.getSnakes()[0]);
        }

        while (accumulator >= moveInterval)
        {
            gameManager.getSnakes()[0].update(apples, gameManager.getGrille(), gameManager.getPossibleTiles());
            gameManager.getSnakes()[1].update(apples, gameManager.getGrille(), gameManager.getPossibleTiles());
            gameManager.getSnakes()[2].update(apples, gameManager.getGrille(), gameManager.getPossibleTiles());
            gameManager.getSnakes()[3].update(apples, gameManager.getGrille(), gameManager.getPossibleTiles());
            accumulator -= moveInterval;
        }

        gameManager.getGrille().update(gameManager.getPossibleTiles());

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