#include "grid.hpp"
#include <stdexcept>

/**
 * @brief Crées une grille avec une largeur, une hauteur et génère le tableau de rectangles correspondant
 */
Grid::Grid(int width, int height) : width(width), height(height)
{
    if (width <= 0 || height <= 0)
    {
        throw std::invalid_argument("whidth et height doient être positifs");
    }

    tuiles.resize(width);

    for (int i = 0; i < width; i++)
    {
        tuiles[i].resize(height);

        for (int j = 0; j < height; j++)
        {
            sf::RectangleShape rectangle = sf::RectangleShape({this->tileSize, this->tileSize});

            rectangle.setPosition({tileSize * i, tileSize * j});
            rectangle.setFillColor(sf::Color(20, 20, 20));
            rectangle.setOutlineThickness(2);
            rectangle.setOutlineColor(sf::Color(0, 0, 0, 150));

            tuiles[i][j] = rectangle;
        }
    }
}

Grid::~Grid()
{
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