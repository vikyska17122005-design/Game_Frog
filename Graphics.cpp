#include "Graphics.h"

void drawPixelFrog(sf::RenderWindow& window, sf::Vector2f pos) {
    float p = 4.0f; 
    auto drawRect = [&](float x, float y, float w, float h, sf::Color color) {
        sf::RectangleShape rect(sf::Vector2f(w * p, h * p));
        rect.setPosition(pos.x + x * p, pos.y + y * p);
        rect.setFillColor(color);
        window.draw(rect);
    };
    sf::Color green(50, 205, 50), dGreen(34, 139, 34);
    drawRect(2, 2, 4, 5, green); 
    drawRect(0, 4, 2, 3, dGreen); drawRect(6, 4, 2, 3, dGreen);
    drawRect(1, 1, 1, 2, dGreen); drawRect(6, 1, 1, 2, dGreen);
    drawRect(1, 0, 2, 2, sf::Color::White); drawRect(5, 0, 2, 2, sf::Color::White);
    drawRect(2, 0, 1, 1, sf::Color::Black); drawRect(6, 0, 1, 1, sf::Color::Black);
}

void drawRetroCar(sf::RenderWindow& window, sf::Vector2f pos, sf::Color color, float speed) {
    float p = 3.5f; 
    auto drawPart = [&](float x, float y, float w, float h, sf::Color c) {
        sf::RectangleShape rect(sf::Vector2f(w * p, h * p));
        rect.setPosition(pos.x + x * p, pos.y + y * p);
        rect.setFillColor(c);
        window.draw(rect);
    };
    sf::Color wheelCol(50, 50, 150); 
    drawPart(2, -1, 3, 2, wheelCol); drawPart(12, -1, 3, 2, wheelCol);
    drawPart(2, 8, 3, 2, wheelCol);  drawPart(12, 8, 3, 2, wheelCol);
    drawPart(1, 1, 16, 7, color);    
    drawPart(0, 2, 1, 5, color); drawPart(17, 2, 1, 5, color);
    drawPart(6, 2, 6, 5, sf::Color(20, 20, 20, 150)); 
    sf::Color lamp(255, 255, 100);
    if (speed > 0) drawPart(17, 3, 1, 3, lamp); else drawPart(0, 3, 1, 3, lamp);
}

void drawDetailedLog(sf::RenderWindow& window, sf::Vector2f pos, float width, float speed) {
    float p = 4.0f; 
    auto drawP = [&](float x, float y, float w, float h, sf::Color c) {
        sf::RectangleShape rect(sf::Vector2f(w * p, h * p));
        rect.setPosition(pos.x + x * p, pos.y + y * p);
        rect.setFillColor(c);
        window.draw(rect);
    };
    sf::Color c_barkDark(55, 40, 25), c_barkMed(107, 84, 52), c_woodLight(198, 173, 115), c_woodDark(150, 120, 75);
    int stepsX = static_cast<int>(width / p);
    for (int x = 0; x < stepsX; x++) {
        for (int y = 0; y < 9; y++) {
            if ((x + y) % 4 == 0) drawP(x, y, 1, 1, c_barkDark);
            else drawP(x, y, 1, 1, c_barkMed);
        }
    }
    int offset = (speed > 0) ? (stepsX - 7) : 0;
    drawP(offset, 0, 7, 9, c_barkDark);             
    drawP(offset + 1, 1, 5, 7, c_woodLight);    
    drawP(offset + 2, 2, 3, 5, c_woodDark);     
    drawP(offset + 3, 4, 1, 1, c_barkDark);
}