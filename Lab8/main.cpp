#include <SFML/Graphics.hpp>
#include <iostream>

int main()
{
    auto window = sf::RenderWindow(sf::VideoMode({640u, 480u}), "SFML");
    window.setFramerateLimit(10);

    sf::CircleShape shape(75.f);
    shape.setFillColor(sf::Color(255, 0, 0));
    shape.setOrigin(sf::Vector2f(50.f, 50.f));
    float posX = 120.0, posY = 150.0; // [пикс]
    shape.setPosition(sf::Vector2f(posX, posY));

    sf::CircleShape triangle(100.f, 3);
    triangle.setFillColor(sf::Color(255, 20, 147));
    triangle.setOrigin(sf::Vector2f(50.f, 50.f));
    float posX1 = 260.0, posY1 = 150.0; // [пикс]
    triangle.setPosition(sf::Vector2f(posX1, posY1));
    triangle.setRotation(sf::degrees(45));

    sf::CircleShape octagon(85.f, 8);
    octagon.setFillColor(sf::Color(255, 165, 0));
    octagon.setOrigin(sf::Vector2f(50.f, 50.f));
    float posX2 = 480.0, posY2 = 150.0; // [пикс]
    octagon.setPosition(sf::Vector2f(posX2, posY2));
    

    

    
    

    sf::Clock clock;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()){
                window.close();
            }
        }

        

        window.clear();
        window.draw(shape);
        window.draw(triangle);
        window.draw(octagon);
        window.display();
    }
}