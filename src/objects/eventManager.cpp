#include "eventManager.hpp"
#include <iostream>

/**
 * L'EventManager est responsable de la gestion des événements du jeu, tels que les entrées clavier et les actions du joueur. Il interagit avec la fenêtre de rendu et le serpent contrôlé par le joueur pour mettre à jour l'état du jeu en fonction des événements reçus.
 */

EventManager::EventManager()
{
}

EventManager::~EventManager()
{
}

void EventManager::update(sf::RenderWindow &window, const sf::Event &event, Snake &player)
{
    if (event.type == sf::Event::Closed)
        window.close();

    if (event.type == sf::Event::KeyPressed)
    {
        switch (event.key.code)
        {
        case sf::Keyboard::Left:
            player.setFacing(WEST);
            break;
        case sf::Keyboard::Right:
            player.setFacing(EAST);
            break;
        case sf::Keyboard::Up:
            player.setFacing(NORTH);
            break;
        case sf::Keyboard::Down:
            player.setFacing(SOUTH);
            break;
        case sf::Keyboard::Escape:
            window.close();
            break;
        default:
            break;
        }
    }
}