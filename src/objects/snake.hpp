#include <SFML/Graphics.hpp>
#include <deque>
#include <vector>
#include <glm/glm.hpp>
#include "directions.hpp"
#include "grid.hpp"

class Snake
{
private:
    bool isAI;

    int size = 10;

    glm::vec2 headPosition;
    std::vector<glm::vec2> positions;

    Directions direction;
    std::deque<Directions> pendingDirections;

    bool isDead = false;

public:
    Snake(bool isAI, Directions direction, glm::vec2 headPosition, std::vector<glm::vec2> positions);
    ~Snake();

    void update(std::vector<Apple> &apples, Grid &grille);

    void draw(sf::RenderWindow &window, float tileSize);

    void dead();

    void setFacing(const Directions direction);
};
