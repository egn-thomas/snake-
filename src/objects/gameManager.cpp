#include "gameManager.hpp"

#include <optional>

/**
 * Constructeur du GameManager
 * @brief Le gameManager est responsable de la gestion de la grille et des serpents. Il initialise les serpents et met à jour les tuiles disponibles pour chaque serpent.
 * @param grille une référence vers la grille de jeu
 * @param snakes une référence vers la liste des serpents
 */
GameManager::GameManager(Grid grille, std::vector<Snake> snakes) : grille(grille), snakes(snakes)
{
    possibleTiles.resize(this->grille.getWidth(), std::vector<bool>(this->grille.getHeight(), true));

    initSnakes();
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
    this->grille.generateWalls(levelNumber, getReservedTiles());
}

void GameManager::initSnakes()
{
    Snake player(false, NORTH, {10, 10}, std::vector<glm::vec2>{{10, 11}, {10, 12}, {10, 13}}, sf::Color(255, 0, 0));
    this->snakes.push_back(player);

    Snake blueAI(true, SOUTH, {20, 20}, std::vector<glm::vec2>{{20, 21}, {20, 22}, {20, 23}}, sf::Color(0, 0, 255));
    this->snakes.push_back(blueAI);

    Snake greenAI(true, EAST, {30, 30}, std::vector<glm::vec2>{{29, 30}, {28, 30}, {27, 30}}, sf::Color(0, 255, 0));
    this->snakes.push_back(greenAI);

    Snake yellowAI(true, WEST, {40, 40}, std::vector<glm::vec2>{{41, 40}, {42, 40}, {43, 40}}, sf::Color(255, 255, 0));
    this->snakes.push_back(yellowAI);
}

Grid &GameManager::getGrille()
{
    return this->grille;
}