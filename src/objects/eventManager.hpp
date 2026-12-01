#include <SFML/Graphics.hpp>
#include "snake.hpp"

class EventManager
{
private:
    /* data */
public:
    EventManager();
    ~EventManager();

    void update(sf::RenderWindow &window, const sf::Event &event, Snake &player);
};
