#include "apple.hpp"

/**
 * Apple est une petite classe représentant une pomme dans le jeu. Elle contient des informations sur sa position et sa valeur, ainsi que des méthodes pour dessiner la pomme à l'écran et obtenir sa position.
 */

Apple::Apple(glm::vec2 position) : position(position)
{
}

Apple::Apple() : position({0, 0})
{
}

Apple::~Apple()
{
}

void Apple::draw(sf::RenderWindow &window, float tileSize)
{
    sf::CircleShape apple = sf::CircleShape(5.5f);
    apple.setPosition({tileSize * position.x + 1, tileSize * position.y + 1});
    apple.setFillColor(sf::Color(255, 0, 0));

    window.draw(apple);
}

glm::vec2 Apple::getPosition() const
{
    return {this->position.x, this->position.y};
}