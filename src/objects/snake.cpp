#include "snake.hpp"

Snake::Snake(bool isAI, Directions direction, glm::vec2 headPosition, std::vector<glm::vec2> positions) : isAI(isAI), direction(direction), headPosition(headPosition), positions(positions)
{
}

Snake::~Snake()
{
}

void Snake::update(std::vector<Apple> &apples, Grid &grille)
{
    if (this->isDead)
        return;
    for (size_t i = 0; i < apples.size(); ++i)
    {
        if (this->headPosition == apples[i].getPosition())
        {
            this->size *= 1.2;

            apples.erase(apples.begin() + i);

            break;
        }
    }

    if (!pendingDirections.empty())
    {
        direction = pendingDirections.front();
        pendingDirections.pop_front();
    }

    if (this->size == this->positions.size())
    {
        this->positions.pop_back();
    }
    this->positions.insert(this->positions.begin(), {this->headPosition.x, this->headPosition.y});

    switch (this->direction)
    {
    case NORTH:
        headPosition.y = (static_cast<int>(headPosition.y) - 1 + grille.getHeight()) % grille.getHeight();
        break;
    case SOUTH:
        headPosition.y = (static_cast<int>(headPosition.y) + 1) % grille.getHeight();
        break;
    case WEST:
        headPosition.x = (static_cast<int>(headPosition.x) - 1 + grille.getWidth()) % grille.getWidth();
        break;
    case EAST:
        headPosition.x = (static_cast<int>(headPosition.x) + 1) % grille.getWidth();
        break;
    default:
        break;
    }

    if (std::find(positions.begin(), positions.end(), headPosition) != positions.end())
    {
        this->dead();
    }

    if (grille.getMurs()[headPosition.x][headPosition.y])
    {
        this->dead();
    }
}

void Snake::draw(sf::RenderWindow &window, float tileSize)
{
    sf::Color snakeColor = sf::Color(255, 0, 0);
    sf::Color deadColor = sf::Color(100, 100, 100);

    sf::RectangleShape head = sf::RectangleShape({tileSize - 2, tileSize - 2});
    head.setPosition({this->headPosition.x * tileSize + 1, this->headPosition.y * tileSize + 1});
    head.setOutlineThickness(1);
    head.setOutlineColor(sf::Color(0, 0, 0, 150));
    if (this->isDead)
        head.setFillColor(deadColor);
    else
        head.setFillColor(snakeColor);

    window.draw(head);
    for (glm::vec2 tile : this->positions)
    {
        sf::RectangleShape rectangle = sf::RectangleShape({tileSize - 2, tileSize - 2});
        rectangle.setPosition({tileSize * tile.x + 1, tileSize * tile.y + 1});
        rectangle.setOutlineThickness(1);
        rectangle.setOutlineColor(sf::Color(0, 0, 0, 150));
        if (this->isDead)
            rectangle.setFillColor(deadColor);
        else
            rectangle.setFillColor(snakeColor);

        window.draw(rectangle);
    }
}

void Snake::setFacing(const Directions direction)
{
    if (pendingDirections.size() >= 2)
        return;

    const Directions plannedDirection = pendingDirections.empty() ? this->direction : pendingDirections.back();
    const bool isVertical = direction == NORTH || direction == SOUTH;
    const bool plannedIsVertical = plannedDirection == NORTH || plannedDirection == SOUTH;

    if (isVertical != plannedIsVertical)
        pendingDirections.push_back(direction);
}

void Snake::dead()
{
    this->isDead = true;
}
