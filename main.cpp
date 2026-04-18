#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>

// Luoti struct
struct Bullet {
    sf::CircleShape shape;
    sf::Vector2f velocity;
};

int main() {
    sf::RenderWindow window(sf::VideoMode(1200, 800), "Top-Down Shooter");
    window.setFramerateLimit(120);

    // Pelaaja
    sf::CircleShape player(25.f);
    player.setFillColor(sf::Color::Cyan);
    player.setOrigin(25.f, 25.f);
    player.setPosition(600.f, 400.f);

    bool isAlive = true;
    float stamina = 100.f;
    int health = 100;
    int score = 0;

    // Luodit
    std::vector<Bullet> bullets;
    sf::Clock shootTimer;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }
            if (isAlive) {
            // Pelaajan "sprint"
            float speed = 5.0f;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) && stamina > 0) {
                    speed = 10.0f;
                    stamina -= 0.5f;
                } else if (stamina < 100.f) {
                    stamina += 0.2f;
                }

            // Pelaajan liike
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))  player.move(-speed, 0.f);
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) player.move(speed, 0.f);
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))    player.move(0.f, -speed);
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))  player.move(0.f, speed);

            // Ampuminen
            if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && shootTimer.getElapsedTime().asMilliseconds() > 150) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                sf::Vector2f playerPos = player.getPosition();
                sf::Vector2f aimDir = sf::Vector2f(mousePos.x, mousePos.y) - playerPos;
                
                float length = std::sqrt(aimDir.x * aimDir.x + aimDir.y * aimDir.y);
                if (length != 0) {
                    sf::Vector2f unitDir = aimDir / length;

                    Bullet newBullet;
                    newBullet.shape.setRadius(5.f);
                    newBullet.shape.setFillColor(sf::Color::Yellow);
                    newBullet.shape.setOrigin(5.f, 5.f);
                    newBullet.shape.setPosition(playerPos);
                    newBullet.velocity = unitDir * 10.f;

                    bullets.push_back(newBullet);
                    shootTimer.restart();
                }
            }

            // Luotien päivitys
            for (size_t i = 0; i < bullets.size(); i++) {
                bullets[i].shape.move(bullets[i].velocity);

                // Poistetaan luoti, jos se menee ruudun ulkopuolelle
                sf::Vector2f bPos = bullets[i].shape.getPosition();
                if (bPos.x < 0 || bPos.x > 1200 || bPos.y < 0 || bPos.y > 800) {
                    bullets.erase(bullets.begin() + i);
                    i--;
                }
            }
        }
        // Rajat
        sf::Vector2f pos = player.getPosition();
        float r = player.getRadius();
        if (pos.x < r) player.setPosition(r, pos.y);
        if (pos.x > 1200 - r) player.setPosition(1200 - r, pos.y);
        if (pos.y < r) player.setPosition(pos.x, r);
        if (pos.y > 800 - r) player.setPosition(pos.x, 800 - r);

        // Piirtäminen
        window.clear();
        
        // Piirretään luodit
        for (auto &b : bullets) {
            window.draw(b.shape);
        }
        
        window.draw(player);
        window.display();
    }
    return 0;
}