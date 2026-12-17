#include "gameManager.hpp"

#include <optional>

/**
 * Constructeur du GameManager
 * @brief Le gameManager est responsable de la gestion de la grille et des serpents. Il initialise les serpents et met à jour les tuiles disponibles pour chaque serpent.
 * @param grille une référence vers la grille de jeu
 * @param snakes une référence vers la liste des serpents
 */
GameManager::GameManager(Grid grille, std::vector<Snake> snakes, bool wallsEnabled)
    : snakes(snakes), grille(grille), wallsEnabled(wallsEnabled)
{
    possibleTiles.resize(this->grille.getWidth(), std::vector<bool>(this->grille.getHeight(), true));

    initSnakes();
    if (this->wallsEnabled)
        this->grille.generateWalls(1, getReservedTiles());
}

GameManager::~GameManager()
{
}

std::vector<std::vector<bool>> GameManager::getPossibleTiles()
{
    possibleTiles.assign(this->grille.getWidth(), std::vector<bool>(this->grille.getHeight(), true));

    for (int x = 0; x < this->grille.getWidth(); x++)
    {
        for (int y = 0; y < this->grille.getHeight(); y++)
        {
            possibleTiles[x][y] = !this->grille.getMurs()[x][y];
        }
    }

    for (const Snake &snake : this->snakes)
    {
        const glm::vec2 head = snake.getHeadPosition();
        possibleTiles[static_cast<int>(head.x)][static_cast<int>(head.y)] = false;

        for (const glm::vec2 &position : snake.getPositions())
        {
            possibleTiles[static_cast<int>(position.x)][static_cast<int>(position.y)] = false;
        }
    }

    return possibleTiles;
}

void GameManager::updateSnakes(int levelNumber)
{
    int diamondConsumptions = 0;
    std::vector<Fruit> &fruits = this->grille.getFruits();

    for (Snake &snake : this->snakes)
    {
        const int appleValue = levelNumber * (this->applesEatenThisLevel + 1);
        const std::optional<FruitType> consumedFruit =
            snake.update(fruits, this->grille, getPossibleTiles(), appleValue);
        if (!consumedFruit)
            continue;

        if (*consumedFruit == FruitType::Apple)
            ++this->applesEatenThisLevel;
        else if (*consumedFruit == FruitType::Diamond)
            ++diamondConsumptions;
    }

    for (int i = 0; i < diamondConsumptions; ++i)
    {
        for (Snake &snake : this->snakes)
            snake.reverseDirection(this->grille.getWidth(), this->grille.getHeight());
    }
}

std::vector<std::vector<bool>> GameManager::getReservedTiles() const
{
    std::vector<std::vector<bool>> reservedTiles(
        this->grille.getWidth(), std::vector<bool>(this->grille.getHeight(), false));

    for (const Snake &snake : this->snakes)
    {
        const glm::vec2 head = snake.getHeadPosition();
        reservedTiles[static_cast<int>(head.x)][static_cast<int>(head.y)] = true;
        for (const glm::vec2 &position : snake.getPositions())
            reservedTiles[static_cast<int>(position.x)][static_cast<int>(position.y)] = true;
    }

    return reservedTiles;
}

std::vector<Snake> &GameManager::getSnakes()
{
    return this->snakes;
}

void GameManager::resetRound(int levelNumber)
{
    this->applesEatenThisLevel = 0;
    for (Snake &snake : this->snakes)
        snake.resetRound();

    this->grille.resetRound();
    if (this->wallsEnabled)
        this->grille.generateWalls(levelNumber, getReservedTiles());
}

void GameManager::initSnakes()
{
    const int width = this->grille.getWidth();
    const int height = this->grille.getHeight();

    const int playerX = width / 6;
    const int playerY = height / 4;
    Snake player(false, NORTH, {playerX, playerY},
                 std::vector<glm::vec2>{{playerX, playerY + 1},
                                        {playerX, playerY + 2},
                                        {playerX, playerY + 3}},
                 sf::Color(255, 0, 0));
    this->snakes.push_back(player);

    const int blueX = width / 3;
    const int blueY = height * 3 / 5;
    Snake blueAI(true, SOUTH, {blueX, blueY},
                 std::vector<glm::vec2>{{blueX, blueY - 1},
                                        {blueX, blueY - 2},
                                        {blueX, blueY - 3}},
                 sf::Color(0, 0, 255));
    this->snakes.push_back(blueAI);

    const int greenX = width * 3 / 5;
    const int greenY = height / 2;
    Snake greenAI(true, EAST, {greenX, greenY},
                  std::vector<glm::vec2>{{greenX - 1, greenY},
                                         {greenX - 2, greenY},
                                         {greenX - 3, greenY}},
                  sf::Color(0, 255, 0));
    this->snakes.push_back(greenAI);

    const int yellowX = width * 4 / 5;
    const int yellowY = height * 4 / 5;
    Snake yellowAI(true, WEST, {yellowX, yellowY},
                   std::vector<glm::vec2>{{yellowX + 1, yellowY},
                                          {yellowX + 2, yellowY},
                                          {yellowX + 3, yellowY}},
                   sf::Color(255, 255, 0));
    this->snakes.push_back(yellowAI);
}

Grid &GameManager::getGrille()
{
    return this->grille;
}