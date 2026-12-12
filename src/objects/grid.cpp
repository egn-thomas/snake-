#include "grid.hpp"
#include <algorithm>
#include <stdexcept>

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

    for (int i = 0; i < width; i++)
    {
        tuiles[i].resize(height);

        for (int j = 0; j < height; j++)
        {
            if (i == 0 && j < 15 ||
                i == 0 && j > this->height - 15 ||
                i == this->width - 1 && j < 15 ||
                i == this->width - 1 && j > this->height - 15 ||
                j == 0 && i < 15 ||
                j == 0 && i > this->width - 15 ||
                j == this->height - 1 && i < 15 ||
                j == this->height - 1 && i > this->width - 15)
            {
                murs[i][j] = true;
            }

            sf::RectangleShape rectangle;

            if (murs[i][j])
            {
                rectangle = sf::RectangleShape({this->tileSize, this->tileSize});
                rectangle.setPosition({tileSize * i, tileSize * j});
                rectangle.setFillColor(sf::Color(50, 0, 50));
            }
            else
            {
                rectangle = sf::RectangleShape({this->tileSize - 2, this->tileSize - 2});
                rectangle.setPosition({tileSize * i + 1, tileSize * j + 1});
                rectangle.setFillColor(sf::Color(20, 20, 20));
                rectangle.setOutlineThickness(1);
                rectangle.setOutlineColor(sf::Color(0, 0, 0, 150));
            }

            tuiles[i][j] = rectangle;
        }
    }
}

Grid::~Grid()
{
}

/**
 * Met a jour la grille en y ajoutant les pommes.
 */
void Grid::update(const std::vector<std::vector<bool>> &availableTiles)
{
    if (this->apples.size() < this->appleLimit)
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

                const bool hasApple = std::any_of(this->apples.begin(), this->apples.end(), [x, y](const Apple &apple)
                                                  {
                                                      const glm::vec2 position = apple.getPosition();
                                                      return position.x == x && position.y == y; });
                if (!hasApple)
                    freeTiles.emplace_back(x, y);
            }
        }

        if (freeTiles.empty())
            return;

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<std::size_t> distribution(0, freeTiles.size() - 1);
        this->apples.emplace_back(freeTiles[distribution(gen)]);
    }
}

/**
 * À la fin des 30 sec, supprime toutes les pommes de la grille pour le début de la prochaine manche.
 */
void Grid::resetRound()
{
    this->apples.clear();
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

std::vector<Apple> &Grid::getApples()
{
    return this->apples;
}

std::vector<std::vector<bool>> &Grid::getMurs()
{
    return this->murs;
}