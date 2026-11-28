#include <vector>
#include <SFML/Graphics.hpp>

class Grid
{
private:
    const float tileSize = 15.f;

    int width;
    int height;

    std::vector<std::vector<sf::RectangleShape>> tuiles{};

public:
    Grid(int witdh, int height);
    ~Grid();

    void draw(sf::RenderWindow &window);

    bool setWidth(int size);
    bool setHeight(int size);
};
