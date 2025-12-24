#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <SFML/Graphics.hpp>

void drawPixelFrog(sf::RenderWindow& window, sf::Vector2f pos);
void drawRetroCar(sf::RenderWindow& window, sf::Vector2f pos, sf::Color color, float speed);
void drawDetailedLog(sf::RenderWindow& window, sf::Vector2f pos, float width, float speed);

#endif