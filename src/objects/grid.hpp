#include <vector>
#include <SFML/Graphics.hpp>
#include <random>

#include "apple.hpp"

class Grid
{
private:
    const int appleLimit = 1;

    float tileSize;
    int width;
    int height;

    std::vector<std::vector<sf::RectangleShape>> tuiles{};
    std::vector<std::vector<bool>> murs{};

    std::vector<Apple> apples;

public:
    Grid(int witdh, int height, float tileSize);
    ~Grid();

    void draw(sf::RenderWindow &window);

    void update();

    bool setWidth(int size);
    bool setHeight(int size);

    int getWidth();
    int getHeight();

    std::vector<Apple> &getApples();
    std::vector<std::vector<bool>> &getMurs();
};
