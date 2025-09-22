#include <SFML/Graphics.hpp>
#include <iostream>
#include "Vec2f.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode(500, 500), "SFML works!");
    sf::Clock clock;

    float shape_radius = 20;
    sf::CircleShape shape(shape_radius);
    shape.setFillColor(sf::Color::Green);
    shape.setOrigin(shape_radius, shape_radius);

    Vec2f position{ 250, 250 };
    Vec2f velocity{ 150, 0 };

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        float deltaTime = clock.restart().asSeconds();
        position = position + velocity * deltaTime;

        if (position.x + shape_radius >= 500) {
            velocity.x = -velocity.x;
            position.x = 500 - shape_radius;
        }
        else if (position.x - shape_radius <= 0) {
            velocity.x = -velocity.x;
            position.x = shape_radius;
        }

        shape.setPosition(position.x, position.y);

        window.clear();
        window.draw(shape);
        window.display();
    }
}