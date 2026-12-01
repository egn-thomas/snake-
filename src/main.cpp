#include <SFML/Graphics.hpp>
#include <glm/vec2.hpp>
#include <thread>
#include <chrono>
#include "./objects/eventManager.hpp"

int main()
{
    sf::RenderWindow window(sf::VideoMode(1500, 750), "The grid is working !");
    window.setFramerateLimit(60);

    sf::Clock clock;
    sf::Time accumulator = sf::Time::Zero;
    const sf::Time moveInterval = sf::milliseconds(100);

    EventManager eventManager;

    const float tilesize = 15;

    Grid grille(100, 50, tilesize);

    glm::vec2 headPosition{13, 10};

    std::vector<glm::vec2> body = {
        {12, 10},
        {11, 10},
        {10, 10}};

    Snake player(false, EAST, headPosition, body);

    glm::vec2 headPositionAI{13, 30};

    std::vector<glm::vec2> bodyAI = {
        {12, 30},
        {11, 30},
        {10, 30}};

    Snake AI(true, EAST, headPositionAI, bodyAI);
    std::vector<Apple> &apples = grille.getApples();

    while (window.isOpen())
    {
        sf::Time elapsed = clock.restart();
        accumulator += elapsed;

        sf::Event event;
        while (window.pollEvent(event))
        {
            eventManager.update(window, event, player);
        }

        while (accumulator >= moveInterval)
        {
            player.update(apples, grille);
            accumulator -= moveInterval;
        }

        grille.update();

        window.clear();

        // Dessin des éléments de la scène
        grille.draw(window);
        for (Apple apple : apples)
        {
            apple.draw(window, tilesize);
        }
        player.draw(window, tilesize);
        window.display();
    }
    return 0;
}