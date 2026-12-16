#pragma once

#include <SFML/Graphics.hpp>
#include <glm/vec2.hpp>

enum class FruitType
{
    Apple,
    Banana,
    Diamond
};

class Fruit
{
private:
    glm::vec2 position;
    FruitType type;

public:
    Fruit(glm::vec2 position, FruitType type);
    Fruit();

    void draw(sf::RenderWindow &window, float tileSize) const;
    glm::vec2 getPosition() const;
    FruitType getType() const;
};
