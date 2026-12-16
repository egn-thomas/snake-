#pragma once

#include <SFML/Graphics.hpp>
#include <glm/vec2.hpp>

class Apple
{
private:
    glm::vec2 position;

public:
    Apple(glm::vec2 position);
    Apple();
    ~Apple();

    void draw(sf::RenderWindow &window, float tileSize);

    glm::vec2 getPosition() const;
};
