#include "fruit.hpp"

Fruit::Fruit(glm::vec2 position, FruitType type) : position(position), type(type)
{
}

Fruit::Fruit() : position({0, 0}), type(FruitType::Apple)
{
}

void Fruit::draw(sf::RenderWindow &window, float tileSize) const
{
    const sf::Vector2f tilePosition(tileSize * position.x, tileSize * position.y);

    switch (type)
    {
    case FruitType::Apple:
    {
        sf::CircleShape apple(tileSize * 0.36f);
        apple.setPosition(tilePosition + sf::Vector2f(1.0f, 1.0f));
        apple.setFillColor(sf::Color(235, 55, 55));
        window.draw(apple);
        break;
    }
    case FruitType::Banana:
    {
        sf::CircleShape banana(tileSize * 0.32f);
        banana.setOrigin(tileSize * 0.32f, tileSize * 0.32f);
        banana.setScale(1.45f, 0.6f);
        banana.setRotation(-35.0f);
        banana.setPosition(tilePosition + sf::Vector2f(tileSize / 2.0f, tileSize / 2.0f));
        banana.setFillColor(sf::Color(255, 220, 40));
        window.draw(banana);
        break;
    }
    case FruitType::Diamond:
    {
        const float inset = tileSize * 0.18f;
        const float side = tileSize - inset * 2.0f;
        sf::ConvexShape diamond(4);
        diamond.setPoint(0, {side / 2.0f, 0.0f});
        diamond.setPoint(1, {side, side / 2.0f});
        diamond.setPoint(2, {side / 2.0f, side});
        diamond.setPoint(3, {0.0f, side / 2.0f});
        diamond.setPosition(tilePosition + sf::Vector2f(inset, inset));
        diamond.setFillColor(sf::Color(55, 165, 255));
        window.draw(diamond);
        break;
    }
    }
}

glm::vec2 Fruit::getPosition() const
{
    return position;
}

FruitType Fruit::getType() const
{
    return type;
}
