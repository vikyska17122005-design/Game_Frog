#ifndef GAMELOGIC_H
#define GAMELOGIC_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "Constants.h"

struct Entity {
    sf::RectangleShape shape;
    float speed;
};

class Game {
public:
    Game();
    void run();
    int score, scoreAtStartOfLife, lives;
    sf::RectangleShape frogShape;

private:
    void processEvents();
    void update();
    void render();
    
    
    void resetFrog();
    void handleDeath();
    bool hitsWall(sf::Vector2f pos);
    void restart();

    sf::RenderWindow window;
    sf::Font font;
    sf::Text uiText;
    
    std::vector<Entity> cars, logs;
    std::vector<sf::Vector2f> finishedFrogs;
    std::vector<sf::FloatRect> wallBounds;
    
    bool goalsFilled[5];
    bool isVictory, isGameOver;
    float maxHeight;
};

#endif