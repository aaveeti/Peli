#include <SFML/Graphics.hpp>

int main() {
    // Luodaan ikkuna
    sf::RenderWindow window(sf::VideoMode(400, 400), "Testi");
    window.setFramerateLimit(120);

    // Luodaan testiympyrä
    sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Cyan);
    shape.setPosition(100.f, 100.f);

    // Pelin silmukka
    while (window.isOpen()) {
        sf::Event event;

        // Ikkunan sulkeminen
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Ympyrän liikuttaminen ikkunassa
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            shape.move(-5.0f, 0.f);
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            shape.move(5.0f, 0.f);
        }

        window.clear();
        window.draw(shape);
        window.display();
    }
    return 0;
}