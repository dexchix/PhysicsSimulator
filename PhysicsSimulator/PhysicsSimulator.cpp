#include <SFML/Graphics.hpp>
#include "Vec2f.h"

int main()
{
	sf::RenderWindow window(sf::VideoMode(800, 800), "Spring Physics");
	sf::CircleShape ball(20);
	ball.setFillColor(sf::Color::Green);
	ball.setOrigin(20, 20);

	// ФИЗИЧЕСКИЕ ПАРАМЕТРЫ
	Vec2f ballPosition(400, 300);  // Начальная позиция мяча
	Vec2f ballVelocity(0, 0);      // Начальная скорость
	float ballMass = 2.0f;         // Масса мяча

	float springStiffness = 500.0f; // Жесткость пружины
	float restLength = 100.0f;      // Длина пружины в покое
	float damping = 5.0f;           // Коэффициент трения 

	Vec2f gravity(0, 300.0f);      // Гравитация

	bool isGameStarted = false;

	sf::Clock clock;
	while (window.isOpen())
	{
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
			if (event.type == sf::Event::MouseButtonPressed)
				isGameStarted = true;
		}

		float deltaTime = clock.restart().asSeconds();

		if (isGameStarted) {
			auto mousePos = sf::Mouse::getPosition(window);
			Vec2f anchorPoint(mousePos.x, mousePos.y);

			Vec2f springVector = anchorPoint - ballPosition;
			float currentLength = springVector.Length();

			if (currentLength > 0.001f) {
				Vec2f springDirection = springVector * (1.0f / currentLength);
				float stretch = currentLength - restLength;

				Vec2f springForce = springDirection * (stretch * springStiffness);

				Vec2f dampingForce = (ballVelocity * -1) * damping;

				Vec2f totalForce = springForce + dampingForce + gravity;

				Vec2f acceleration = totalForce / ballMass;
				ballVelocity = ballVelocity + acceleration * deltaTime;
				ballPosition = ballPosition + ballVelocity * deltaTime;
			}
		}

		ball.setPosition(ballPosition.x, ballPosition.y);

		window.clear();

		if (isGameStarted) {
			auto mousePos = sf::Mouse::getPosition(window);
			sf::VertexArray springLine(sf::Lines, 2);
			springLine[0].position = sf::Vector2f(mousePos.x, mousePos.y);
			springLine[0].color = sf::Color::Red;
			springLine[1].position = sf::Vector2f(ballPosition.x, ballPosition.y);
			springLine[1].color = sf::Color::Red;
			window.draw(springLine);
		}

		window.draw(ball);
		window.display();
	}
	return 0;
}