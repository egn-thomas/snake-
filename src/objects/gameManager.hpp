#include <SFML/Graphics.hpp>

#include "snake.hpp"

class GameManager
{
private:
    std::vector<Snake> snakes{};
    Grid grille;

    std::vector<std::vector<bool>> possibleTiles;
    int applesEatenThisLevel = 0;
    bool wallsEnabled;

    std::vector<std::vector<bool>> getReservedTiles() const;

public:
    GameManager(Grid grille, std::vector<Snake> snakes, bool wallsEnabled = false);
    ~GameManager();

    std::vector<std::vector<bool>> getPossibleTiles();
    void updateSnakes(int levelNumber);

    void initSnakes();
    void resetRound(int levelNumber);

    Grid &getGrille();
    std::vector<Snake> &getSnakes();
};
