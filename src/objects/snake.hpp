#pragma once

#include <SFML/Graphics.hpp>
#include <deque>
#include <vector>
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

    void update(std::vector<Apple> &apples, Grid &grille, const std::vector<std::vector<bool>> &possibleTiles);
    void draw(sf::RenderWindow &window, float tileSize);
    void resetRound();

    Directions chooseDirection(const std::vector<std::vector<bool>> &possibleTiles, const Apple &closestApple, const Grid &grille);
    void dead();

    void setFacing(const Directions direction);

    float getScore() const;

    glm::vec2 getHeadPosition() const;
    std::vector<glm::vec2> &getPositions();
    const std::vector<glm::vec2> &getPositions() const;
    Apple getClosestApple(std::vector<Apple> &apples);
};
