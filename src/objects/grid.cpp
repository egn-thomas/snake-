#include "grid.hpp"
#include <stdexcept>

/**
 * @brief Crées une grille avec une largeur, une hauteur et génère le tableau de rectangles correspondant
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

            sf::RectangleShape rectangle = sf::RectangleShape({this->tileSize - 2, this->tileSize - 2});

            rectangle.setPosition({tileSize * i + 1, tileSize * j + 1});
            if (murs[i][j])
            {
                rectangle.setFillColor(sf::Color(100, 100, 100));
            }
            else
            {
                rectangle.setFillColor(sf::Color(20, 20, 20));
            }
            rectangle.setOutlineThickness(1);
            rectangle.setOutlineColor(sf::Color(0, 0, 0, 150));

            tuiles[i][j] = rectangle;
        }
    }
}

Grid::~Grid()
{
}

void Grid::update()
{
    if (this->apples.size() < this->appleLimit)
    {
        std::random_device rd;
        std::mt19937 gen(rd());

        std::uniform_int_distribution<int> distrib_int1(0, this->width - 1);
        double x = distrib_int1(gen);
        std::uniform_int_distribution<int> distrib_int2(0, this->height - 1);
        double y = distrib_int2(gen);

        Apple apple = Apple({x, y});

        this->apples.push_back(apple);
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

int Grid::getWidth()
{
    return (width);
}

int Grid::getHeight()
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