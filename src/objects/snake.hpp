#pragma once

#include <SFML/Graphics.hpp>
#include <deque>
#include <optional>
#include <vector>
#include <glm/glm.hpp>
#include "directions.hpp"
#include "grid.hpp"

class Snake
{
private:
    const bool isAI;
    const sf::Color color;

    int size = 10;
    float score = 1;

    const Directions initialDirection;
    const glm::vec2 initialHeadPosition;
    const std::vector<glm::vec2> initialPositions;
    glm::vec2 headPosition;
    std::vector<glm::vec2> positions;

    Directions direction;
    std::deque<Directions> pendingDirections;

    bool isDead = false;

public:
    Snake(bool isAI, Directions direction, glm::vec2 headPosition, std::vector<glm::vec2> positions, sf::Color color);
    ~Snake();

    std::optional<FruitType> update(std::vector<Fruit> &fruits, Grid &grille,
                                    const std::vector<std::vector<bool>> &possibleTiles,
                                    int appleValue);
    void draw(sf::RenderWindow &window, float tileSize);
    void resetRound();
    void reverseDirection(int gridWidth, int gridHeight);

    Directions chooseDirection(const std::vector<std::vector<bool>> &possibleTiles,
                               const Fruit &closestFruit, const Grid &grille);
    void dead();

    void setFacing(const Directions direction);

    float getScore() const;
    sf::Color getColor() const;

    glm::vec2 getHeadPosition() const;
    std::vector<glm::vec2> &getPositions();
    const std::vector<glm::vec2> &getPositions() const;
    Fruit getClosestFruit(std::vector<Fruit> &fruits);
};
