#include "snake.hpp"
#include <algorithm>

/**
 * Constructeur du serpent
 * @param isAI Indique si le serpent est contrôlé par l'IA ou par le joueur
 * @param direction Direction initiale du serpent
 * @param headPosition Position initiale de la tête du serpent
 * @param positions Positions initiales du corps du serpent
 * @param color Couleur du serpent
 */
Snake::Snake(bool isAI, Directions direction, glm::vec2 headPosition, std::vector<glm::vec2> positions, sf::Color color) : isAI(isAI), color(color), initialDirection(direction), initialHeadPosition(headPosition), initialPositions(positions), direction(direction), headPosition(headPosition), positions(positions)
{
}

Snake::~Snake()
{
}

/**
 * Immobilise le serpent et le marque comme mort
 */
void Snake::dead()
{
    this->isDead = true;
}

/**
 * Met à jour l'état du serpent, y compris sa position, sa taille et son score
 * @param apples Référence à la liste des pommes présentes sur la grille
 * @param grille Référence à la grille de jeu
 * @param possibleTiles Référence à la grille indiquant les tuiles disponibles pour le serpent
 */
void Snake::update(std::vector<Apple> &apples, Grid &grille, const std::vector<std::vector<bool>> &possibleTiles)
{
    if (this->isDead)
        return;

    for (size_t i = 0; i < apples.size(); ++i)
    {
        if (this->headPosition == apples[i].getPosition())
        {
            this->size *= 1.2;
            this->score *= 1.5;

            apples.erase(apples.begin() + i);

            break;
        }
    }

    if (this->isAI && !apples.empty())
    {
        Apple closestApple = this->getClosestApple(apples);
        direction = chooseDirection(possibleTiles, closestApple, grille);
    }
    else
    {
        if (!pendingDirections.empty())
        {
            direction = pendingDirections.front();
            pendingDirections.pop_front();
        }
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
        score -= 4;
    }

    if (grille.getMurs()[headPosition.x][headPosition.y])
    {
        this->dead();
        score -= 4;
    }

    if (possibleTiles[headPosition.x][headPosition.y] == false)
    {
        this->dead();
        score -= 4;
    }
}

/**
 * À la fin des 30 sec, ramène les serpents à leur état initial pour le début de la prochaine manche.
 */
void Snake::resetRound()
{
    this->size = 10;
    this->headPosition = this->initialHeadPosition;
    this->positions = this->initialPositions;
    this->direction = this->initialDirection;
    this->pendingDirections.clear();
    this->isDead = false;
}

/**
 * Affiche le serpent dans la fenêtre de rendu
 * @param window une référence vers la fenêtre de rendu
 * @param tileSize la taille des cases de la grille pour que le serpent fasse la meme taille
 */
void Snake::draw(sf::RenderWindow &window, float tileSize)
{
    sf::Color snakeColor = this->color;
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

/**
 * La ligique de choix de direction du serpent IA. Le serpent va toujours vers la pomme la plus proche, sauf si il y a un mur ou un autre serpent sur le chemin.
 * @param possibleTiles une référence vers la grille indiquant les tuiles disponibles pour le serpent
 * @param closestApple une référence vers la pomme la plus proche du serpent
 * @param grille une référence vers la grille de jeu
 * @return la direction choisie par le serpent IA
 */
Directions Snake::chooseDirection(const std::vector<std::vector<bool>> &possibleTiles, const Apple &closestApple, const Grid &grille)
{
    const int width = grille.getWidth();
    const int height = grille.getHeight();
    const int x = static_cast<int>(headPosition.x);
    const int y = static_cast<int>(headPosition.y);
    const auto wrap = [](int coordinate, int limit)
    {
        return (coordinate % limit + limit) % limit;
    };

    const int eastX = wrap(x + 1, width);
    const int westX = wrap(x - 1, width);
    const int southY = wrap(y + 1, height);
    const int northY = wrap(y - 1, height);

    if (headPosition.x < closestApple.getPosition().x && possibleTiles[eastX][y])
    {
        return EAST;
    }
    else if (headPosition.x > closestApple.getPosition().x && possibleTiles[westX][y])
    {
        return WEST;
    }
    else if (headPosition.y < closestApple.getPosition().y && possibleTiles[x][southY])
    {
        return SOUTH;
    }
    else if (headPosition.y > closestApple.getPosition().y && possibleTiles[x][northY])
    {
        return NORTH;
    }

    // If the snake cannot move towards the apple, choose a random valid direction
    std::vector<Directions> validDirections;
    if (possibleTiles[eastX][y])
    {
        validDirections.push_back(EAST);
    }
    if (possibleTiles[westX][y])
    {
        validDirections.push_back(WEST);
    }
    if (possibleTiles[x][southY])
    {
        validDirections.push_back(SOUTH);
    }
    if (possibleTiles[x][northY])
    {
        validDirections.push_back(NORTH);
    }

    if (!validDirections.empty())
    {
        return validDirections[rand() % validDirections.size()];
    }

    return this->direction;
}

/**
 * Permet de définir la direction que le serpent doit prendre. Si le serpent a déjà deux directions en attente, la nouvelle direction ne sera pas ajoutée.
 * @param direction la direction que le serpent doit prendre
 */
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

std::vector<glm::vec2> &Snake::getPositions()
{
    return this->positions;
}

const std::vector<glm::vec2> &Snake::getPositions() const
{
    return this->positions;
}

glm::vec2 Snake::getHeadPosition() const
{
    return this->headPosition;
}

float Snake::getScore() const
{
    return this->score;
}

Apple Snake::getClosestApple(std::vector<Apple> &apples)
{
    float currentBestDistance = 1000000;
    Apple closestApple;
    for (Apple apple : apples)
    {
        float distance = (std::pow(this->getHeadPosition().x - apple.getPosition().x, 2) + std::pow(this->getHeadPosition().y - apple.getPosition().y, 2)) / 2;
        if (currentBestDistance > distance)
        {
            closestApple = apple;
            currentBestDistance = distance;
        }
    }
    return closestApple;
}
