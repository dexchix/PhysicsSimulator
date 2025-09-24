#include <SFML/Graphics.hpp>
#include <iostream>
#include "Vec2f.h"

int main()
{
	float windowSize = 500;
	sf::RenderWindow window(sf::VideoMode(windowSize, windowSize), "SFML works!");

	float shapeRadius = 15;
	sf::CircleShape shape(shapeRadius);
	shape.setFillColor(sf::Color::Green);
	shape.setOrigin(shapeRadius, shapeRadius);

	Vec2f velocity{ 500,500 };
	Vec2f shapePosition{ 250,250 };

	sf::Clock clock;

	bool isCoordinateSet = false;
	while (window.isOpen())
	{
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
			else if (event.type == sf::Event::MouseButtonPressed) {
				std::cout << "Press button" << std::endl;
				sf::Vector2i mousePos = sf::Mouse::getPosition(window);


				Vec2f clickPos(mousePos.x, mousePos.y);
				Vec2f direction = clickPos - shapePosition;

				float length = direction.Length();
				if (length > 0) {
					direction = direction * (1.0f / length);

					float speed = 500;
					velocity = direction * speed;

					std::cout << "New velocity: " << velocity.toString() << std::endl;
				}
				isCoordinateSet = true;
			}
		}

		float deltaTime = clock.restart().asSeconds();

		shapePosition = shapePosition + velocity * deltaTime;

		if (shapePosition.x + shapeRadius >= 500) {
			velocity.x = -velocity.x;
			shapePosition.x = 500 - shapeRadius;
		}
		else if (shapePosition.x - shapeRadius <= 0) {
			velocity.x = -velocity.x;
			shapePosition.x = shapeRadius;
		}

		if (shapePosition.y + shapeRadius >= 500) {
			velocity.y = -velocity.y;
			shapePosition.y = 500 - shapeRadius;
		}
		else if (shapePosition.y - shapeRadius <= 0) {
			velocity.y = -velocity.y;
			shapePosition.y = shapeRadius;
		}

		if (isCoordinateSet) {
			shape.setPosition(shapePosition.x, shapePosition.y);
			window.clear();
			window.draw(shape);
			window.display();
		}
	}

	return 0;
}