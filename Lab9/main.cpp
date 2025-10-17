#include <SFML/Graphics.hpp>
#include <iostream>

int main()
{
    auto window = sf::RenderWindow(sf::VideoMode({640u, 480u}), "SFML");
    window.setFramerateLimit(100);

    sf::CircleShape shape(50.f);
    shape.setFillColor(sf::Color::Red);
    float posX = 120.0, posY = 150.0;
    shape.setPosition(sf::Vector2f(posX, posY));

    sf::Vector2f speed(1, 1);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()){
                window.close();
            }
        }

        shape.move(speed);

        if (shape.getPosition().x < 0 || shape.getPosition().x > window.getSize().x - 2 * shape.getRadius()) {
            speed.x = -speed.x; 
            shape.setFillColor(sf::Color(rand() % 255, rand() % 255, rand() % 255));
        
        }

        if (shape.getPosition().y < 0 || shape.getPosition().y > window.getSize().y - 2 * shape.getRadius()) {
            speed.y = -speed.y; 
            shape.setFillColor(sf::Color(rand() % 255, rand() % 255, rand() % 255));
        }

        

        window.clear();
        window.draw(shape);
        window.display();
    }
}

