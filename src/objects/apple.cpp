#include "apple.hpp"

Apple::Apple(glm::vec2 position) : position(position)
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