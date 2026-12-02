#include <SFML/Graphics.hpp>

#include "snake.hpp"

class GameManager
{
private:
    std::vector<Snake> snakes{};
    Grid grille;

    std::vector<std::vector<bool>> possibleTiles;

public:
    GameManager(Grid grille, std::vector<Snake> snakes);
    ~GameManager();

    std::vector<std::vector<bool>> getPossibleTiles();

    void initSnakes();

    Grid &getGrille();
    std::vector<Snake> &getSnakes();
};
