#include <SFML/Graphics.hpp>
#include "./objects/grid.hpp"

int main()
{
    sf::RenderWindow window(sf::VideoMode(1500, 750), "The grid is working !");
    window.setFramerateLimit(60);
    window.setVerticalSyncEnabled(true);

    Grid grille(100, 50);

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear();

        // Dessin des éléments de la scène
        grille.draw(window);

        window.display();
    }
    return 0;
}