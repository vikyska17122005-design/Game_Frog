#include "GameLogic.h"
#include "Graphics.h"
#include <string>

Game::Game() {
    window.create(sf::VideoMode(WIDTH, HEIGHT), "Frogger - Victory & Defeat");
    window.setFramerateLimit(60);
    
    if (!font.loadFromFile("arial.ttf")) font.loadFromFile("C:/Windows/Fonts/arial.ttf");
    uiText.setFont(font); uiText.setCharacterSize(26); uiText.setFillColor(sf::Color::Yellow);

    
    for (int i = 0; i < 4; i++) {
        float x = PADDING + (i * 3 + 1) * TILE;
        wallBounds.push_back(sf::FloatRect(x, (float)UI_SPACE, (float)TILE * 2, (float)TILE));
    }
    wallBounds.push_back(sf::FloatRect(0, (float)UI_SPACE, (float)PADDING, (float)TILE));
    wallBounds.push_back(sf::FloatRect((float)WIDTH - PADDING, (float)UI_SPACE, (float)PADDING, (float)TILE));

    
    for (int i = 0; i < 3; i++) {
        Entity c1; c1.shape.setSize({TILE * 1.6f, TILE - 12}); 
        c1.shape.setFillColor(sf::Color(150, 75, 0)); c1.speed = -2.2f;
        c1.shape.setPosition(i * 250.0f + PADDING, 11 * TILE + UI_SPACE + 6); cars.push_back(c1);
    }
    for (int i = 0; i < 2; i++) {
        float bX = i * 400.0f + PADDING;
        Entity c2; c2.shape.setSize({TILE * 1.6f, TILE - 12}); 
        c2.shape.setFillColor(sf::Color(100, 50, 150)); c2.speed = 2.7f;
        c2.shape.setPosition(bX, 9 * TILE + UI_SPACE + 6); cars.push_back(c2);
        c2.shape.setPosition(bX - 80.0f, 9 * TILE + UI_SPACE + 6); cars.push_back(c2);
    }
    for (int row = 1; row <= 7; row++) {
        float rowSpeed = (row % 2 == 0) ? 2.3f : -2.3f;
        for (int i = 0; i < 3; i++) {
            Entity log; log.shape.setSize({TILE * 2.5f, TILE - 4}); 
            log.shape.setPosition(i * 250 + PADDING, row * TILE + UI_SPACE + 2); log.speed = rowSpeed; logs.push_back(log);
        }
    }
    restart();
}

void Game::restart() {
    isVictory = false; isGameOver = false;
    score = 0; scoreAtStartOfLife = 0; lives = 3;
    finishedFrogs.clear(); for(int i=0; i<5; i++) goalsFilled[i] = false;
    frogShape.setSize(sf::Vector2f(TILE - 8, TILE - 8));
    resetFrog();
}

void Game::resetFrog() {
    frogShape.setPosition(PADDING + 6 * TILE + 4, 13 * TILE + UI_SPACE + 4); 
    maxHeight = frogShape.getPosition().y; 
    scoreAtStartOfLife = score; 
}

void Game::handleDeath() {
    lives--;
    score = scoreAtStartOfLife; 
    if (lives <= 0) isGameOver = true; 
    else resetFrog();
}

bool Game::hitsWall(sf::Vector2f pos) {
    sf::FloatRect nextFrogRect(pos.x, pos.y, TILE - 8, TILE - 8);
    for (auto& wall : wallBounds) {
        sf::FloatRect intersection;
        if (nextFrogRect.intersects(wall, intersection)) {
            if (intersection.width > (TILE - 8) * 0.5f) return true;
        }
    }
    return false;
}

void Game::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) window.close();
        if (event.type == sf::Event::KeyPressed) {
            if (isVictory || isGameOver) {
                restart();
            } else {
                sf::Vector2f nextPos = frogShape.getPosition();
                if (event.key.code == sf::Keyboard::Up) nextPos.y -= TILE;
                else if (event.key.code == sf::Keyboard::Down) nextPos.y += TILE;
                else if (event.key.code == sf::Keyboard::Left) nextPos.x -= TILE;
                else if (event.key.code == sf::Keyboard::Right) nextPos.x += TILE;

                if (nextPos.y <= UI_SPACE) {
                    int col = (int)((nextPos.x - PADDING + TILE/2) / TILE);
                    int slot = (col == 0)?0:(col == 3)?1:(col == 6)?2:(col == 9)?3:(col == 12)?4:-1;
                    if (slot != -1 && !goalsFilled[slot]) {
                        finishedFrogs.push_back(sf::Vector2f(PADDING + (slot * 3) * TILE + 4, UI_SPACE + 4));
                        goalsFilled[slot] = true; score += 1000; resetFrog();
                        int filled = 0; for(bool g : goalsFilled) if(g) filled++;
                        if(filled == 5) isVictory = true;
                        continue;
                    }
                }
                if (!hitsWall(nextPos) && nextPos.x >= PADDING && nextPos.x <= WIDTH - PADDING - TILE && nextPos.y < HEIGHT - TILE) {
                    if (event.key.code == sf::Keyboard::Up && nextPos.y < maxHeight) {
                        score += 100; maxHeight = nextPos.y;
                    }
                    frogShape.setPosition(nextPos);
                }
            }
        }
    }
}

void Game::update() {
    if (isVictory || isGameOver) return;

    for (auto &c : cars) {
        c.shape.move(c.speed, 0);
        if (c.shape.getPosition().x < -100) c.shape.setPosition(WIDTH + 100, c.shape.getPosition().y);
        if (c.shape.getPosition().x > WIDTH + 100) c.shape.setPosition(-100, c.shape.getPosition().y);
        if (frogShape.getGlobalBounds().intersects(c.shape.getGlobalBounds())) handleDeath();
    }
    bool onLog = false;
    for (auto &l : logs) {
        l.shape.move(l.speed, 0);
        if (l.shape.getPosition().x > WIDTH) l.shape.setPosition(-TILE * 4, l.shape.getPosition().y);
        if (l.shape.getPosition().x < -TILE * 4) l.shape.setPosition(WIDTH, l.shape.getPosition().y);
        if (frogShape.getGlobalBounds().intersects(l.shape.getGlobalBounds())) {
            onLog = true;
            sf::Vector2f nD = frogShape.getPosition(); nD.x += l.speed;
            if (!hitsWall(nD)) frogShape.move(l.speed, 0);
        }
    }
    if (frogShape.getPosition().y < 8 * TILE + UI_SPACE && frogShape.getPosition().y >= 1 * TILE + UI_SPACE && !onLog) handleDeath();
}

void Game::render() {
    window.clear(sf::Color(20, 20, 20));
    for (auto& wall : wallBounds) {
        sf::RectangleShape rs({wall.width, wall.height});
        rs.setPosition(wall.left, wall.top); rs.setFillColor(sf::Color(50, 50, 50)); window.draw(rs);
    }
    sf::RectangleShape river(sf::Vector2f(WIDTH, 7 * TILE));
    river.setPosition(0, TILE + UI_SPACE); river.setFillColor(sf::Color(0, 0, 140)); window.draw(river);
    for (int i = 0; i < 5; i++) {
        sf::RectangleShape goal(sf::Vector2f(TILE, TILE));
        goal.setPosition(PADDING + (i * 3) * TILE, UI_SPACE); goal.setFillColor(sf::Color(0, 30, 0)); window.draw(goal);
    }
    for(int i = 0; i < 20; i++) {
        sf::RectangleShape line(sf::Vector2f(20, 2)); line.setFillColor(sf::Color::White);
        line.setPosition(i * 50, 10 * TILE + UI_SPACE + TILE/2 - 1); window.draw(line);
    }
    for (auto &l : logs) drawDetailedLog(window, l.shape.getPosition(), l.shape.getSize().x, l.speed);
    for (auto &c : cars) drawRetroCar(window, c.shape.getPosition(), c.shape.getFillColor(), c.speed);
    for (auto& pos : finishedFrogs) drawPixelFrog(window, pos);
    if (!isVictory && !isGameOver) drawPixelFrog(window, frogShape.getPosition());

    uiText.setString("SCORE: " + std::to_string(score) + "   LIVES: " + std::to_string(lives));
    uiText.setPosition(PADDING, 10.f); window.draw(uiText);

    if (isVictory || isGameOver) {
        sf::RectangleShape overlay(sf::Vector2f(WIDTH, HEIGHT));
        overlay.setFillColor(sf::Color(0, 0, 0, 200)); window.draw(overlay);
        sf::Text endT(isVictory ? "VICTORY!" : "GAME OVER", font, 45);
        endT.setFillColor(isVictory ? sf::Color::Green : sf::Color::Red);
        endT.setPosition(WIDTH/2.0f - endT.getGlobalBounds().width/2.0f, HEIGHT/2.0f - 100.0f);
        window.draw(endT);
        sf::Text stat("Final Score: " + std::to_string(score) + "\n\nPress any key to restart", font, 24);
        stat.setPosition(WIDTH/2.0f - stat.getGlobalBounds().width/2.0f, HEIGHT/2.0f);
        window.draw(stat);
    }
    window.display();
}

void Game::run() {
    while (window.isOpen()) {
        processEvents();
        update();
        render();
    }
}