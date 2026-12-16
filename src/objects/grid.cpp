#include "grid.hpp"
#include <algorithm>
#include <random>
#include <stdexcept>

namespace
{
struct WallRectangle
{
    int x;
    int y;
    int width;
    int height;
};

const std::vector<WallRectangle> &wallsForLevel(int levelNumber)
{
    static const std::vector<std::vector<WallRectangle>> layouts = {
        {
            {24, 9, 18, 1},
            {56, 8, 1, 16},
            {67, 24, 20, 1},
            {17, 34, 1, 12},
            {48, 40, 18, 1},
        },
        {
            {24, 7, 1, 20},
            {34, 15, 22, 1},
            {57, 8, 1, 12},
            {68, 30, 22, 1},
            {82, 18, 1, 12},
            {49, 38, 1, 9},
        },
        {
            {13, 16, 1, 22},
            {26, 8, 20, 1},
            {32, 17, 1, 18},
            {39, 26, 23, 1},
            {64, 13, 1, 28},
            {72, 38, 20, 1},
            {44, 43, 15, 1},
        }};

    if (levelNumber < 1 || levelNumber > static_cast<int>(layouts.size()))
        throw std::invalid_argument("Le niveau doit etre compris entre 1 et 3.");
    return layouts[static_cast<std::size_t>(levelNumber - 1)];
}
}

/**
 * Crées une grille avec une largeur, une hauteur et génère le tableau de rectangles correspondant
 */
Grid::Grid(int width, int height, float tileSize) : width(width), height(height), tileSize(tileSize)
{
    if (width <= 0 || height <= 0)
    {
        throw std::invalid_argument("whidth et height doient être positifs");
    }

    murs.resize(width, std::vector<bool>(height, false));

    tuiles.resize(width);

    for (int x = 0; x < width; ++x)
    {
        tuiles[x].resize(height);

        for (int y = 0; y < height; ++y)
        {
            murs[x][y] = isBoundaryWall(x, y);
            updateTile(x, y);
        }
    }
}

Grid::~Grid()
{
}

/**
 * Met a jour la grille en y ajoutant des fruits.
 */
void Grid::update(const std::vector<std::vector<bool>> &availableTiles)
{
    if (this->fruits.size() < this->fruitLimit)
    {
        if (availableTiles.size() != static_cast<std::size_t>(this->width))
        {
            throw std::invalid_argument("availableTiles doit correspondre aux dimensions de la grille");
        }

        std::vector<glm::vec2> freeTiles;
        for (int x = 0; x < this->width; ++x)
        {
            if (availableTiles[x].size() != static_cast<std::size_t>(this->height))
            {
                throw std::invalid_argument("availableTiles doit correspondre aux dimensions de la grille");
            }

            for (int y = 0; y < this->height; ++y)
            {
                if (!availableTiles[x][y])
                    continue;

                const bool hasFruit = std::any_of(this->fruits.begin(), this->fruits.end(), [x, y](const Fruit &fruit)
                                                  {
                                                      const glm::vec2 position = fruit.getPosition();
                                                      return position.x == x && position.y == y; });
                if (!hasFruit)
                    freeTiles.emplace_back(x, y);
            }
        }

        if (freeTiles.empty())
            return;

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<std::size_t> positionDistribution(0, freeTiles.size() - 1);
        std::discrete_distribution<int> fruitDistribution({80, 15, 5});
        const auto position = freeTiles[positionDistribution(gen)];
        const auto type = static_cast<FruitType>(fruitDistribution(gen));
        this->fruits.emplace_back(position, type);
    }
}

/**
 * Supprime tous les fruits de la grille pour le début du niveau suivant.
 */
void Grid::resetRound()
{
    this->fruits.clear();
}

void Grid::generateWalls(int levelNumber,
                         const std::vector<std::vector<bool>> &reservedTiles)
{
    const std::vector<WallRectangle> &layout = wallsForLevel(levelNumber);
    if (reservedTiles.size() != static_cast<std::size_t>(width))
        throw std::invalid_argument("reservedTiles doit correspondre aux dimensions de la grille");

    for (int x = 0; x < width; ++x)
    {
        if (reservedTiles[x].size() != static_cast<std::size_t>(height))
            throw std::invalid_argument("reservedTiles doit correspondre aux dimensions de la grille");

        for (int y = 0; y < height; ++y)
            murs[x][y] = isBoundaryWall(x, y);
    }

    for (const WallRectangle &wall : layout)
    {
        const int right = std::min(width, wall.x + wall.width);
        const int bottom = std::min(height, wall.y + wall.height);
        for (int x = std::max(0, wall.x); x < right; ++x)
        {
            for (int y = std::max(0, wall.y); y < bottom; ++y)
            {
                if (!reservedTiles[x][y])
                    murs[x][y] = true;
            }
        }
    }

    for (int x = 0; x < width; ++x)
        for (int y = 0; y < height; ++y)
            updateTile(x, y);
}

bool Grid::isBoundaryWall(int x, int y) const
{
    return (x == 0 && y < 15) ||
           (x == 0 && y > height - 15) ||
           (x == width - 1 && y < 15) ||
           (x == width - 1 && y > height - 15) ||
           (y == 0 && x < 15) ||
           (y == 0 && x > width - 15) ||
           (y == height - 1 && x < 15) ||
           (y == height - 1 && x > width - 15);
}

void Grid::updateTile(int x, int y)
{
    sf::RectangleShape &rectangle = tuiles[x][y];
    if (murs[x][y])
    {
        rectangle.setSize({tileSize, tileSize});
        rectangle.setPosition({tileSize * x, tileSize * y});
        rectangle.setFillColor(sf::Color(50, 0, 50));
        rectangle.setOutlineThickness(0);
    }
    else
    {
        rectangle.setSize({tileSize - 2, tileSize - 2});
        rectangle.setPosition({tileSize * x + 1, tileSize * y + 1});
        rectangle.setFillColor(sf::Color(20, 20, 20));
        rectangle.setOutlineThickness(1);
        rectangle.setOutlineColor(sf::Color(0, 0, 0, 150));
    }
}

/**
 * @brief Dessine le tableau de rectangles de la grille
 */
void Grid::draw(sf::RenderWindow &window)
{
    for (int i = 0; i < this->width; i++)
    {
        for (int j = 0; j < this->height; j++)
        {
            window.draw(this->tuiles[i][j]);
        }
    }
}

bool Grid::setWidth(int size)
{
    if (size > 0)
    {
        this->width = size;
        return true;
    }
    else
    {
        throw std::invalid_argument("size doit être strictement positif");
        return false;
    }
}

bool Grid::setHeight(int size)
{
    if (size > 0)
    {
        this->height = size;
        return true;
    }
    else
    {
        throw std::invalid_argument("size doit être strictement positif");
    }
}

int Grid::getWidth() const
{
    return (width);
}

int Grid::getHeight() const
{
    return (height);
}

std::vector<Fruit> &Grid::getFruits()
{
    return this->fruits;
}

std::vector<std::vector<bool>> &Grid::getMurs()
{
    return this->murs;
}