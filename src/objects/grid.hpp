#pragma once

#include <vector>
#include <SFML/Graphics.hpp>

#include "fruit.hpp"

class Grid
{
private:
    const int fruitLimit = 2;

    float tileSize;
    int width;
    int height;

    std::vector<std::vector<sf::RectangleShape>> tuiles{};
    std::vector<std::vector<bool>> murs{};

    std::vector<Fruit> fruits;

    bool isBoundaryWall(int x, int y) const;
    void updateTile(int x, int y);

public:
    Grid(int witdh, int height, float tileSize);
    ~Grid();

    void draw(sf::RenderWindow &window);

    void update(const std::vector<std::vector<bool>> &availableTiles);
    void resetRound();
    void generateWalls(int levelNumber, const std::vector<std::vector<bool>> &reservedTiles);

    bool setWidth(int size);
    bool setHeight(int size);

    int getWidth() const;
    int getHeight() const;

    std::vector<Fruit> &getFruits();
    std::vector<std::vector<bool>> &getMurs();
};
