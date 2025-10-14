#include <iostream>
#include "PhysicsWorld.h"


PhysicsWorld::PhysicsWorld(Vec2f area, std::vector<Ball>& balls) : area(area), balls(balls) {
}

void PhysicsWorld::runSimulation(sf::RenderWindow& window) {
	sf::Clock clock;
	while (window.isOpen())
	{
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
		}

		float deltaTime = clock.restart().asSeconds();


		for (int i = 0; i < balls.size(); i++) {
			balls[i].position = balls[i].position + (balls[i].velocity * deltaTime);

			resolveWallCollision(balls[i]);

			for (int j = i + 1; j < balls.size(); j++) {
				if (detectedBallCollision(balls[i], balls[j]))
					resolveBallCollision(balls[i], balls[j]);
			}

		}


		window.clear();
		for (auto ball : balls) {
			ball.graphics.setPosition(ball.position.x, ball.position.y);
			window.draw(ball.graphics);
		}

		window.display();
	}
}

bool PhysicsWorld::detectedBallCollision(Ball& first, Ball& second) {

	Vec2f distanceVector = second.position - first.position;

	float distance = distanceVector.Length();

	return distance < (first.radius + second.radius);
}


void PhysicsWorld::resolveBallCollision(Ball& first, Ball& second) {
	Vec2f collisionVector = second.position - first.position;
	float distance = collisionVector.Length();

	Vec2f collisionNormal = collisionVector / distance;

	float overlap = (first.radius + second.radius) - distance;
	Vec2f correction = collisionNormal * (overlap * 0.5f);

	first.position = first.position - correction;
	second.position = second.position + correction;

	Vec2f relativeVelocity = second.velocity - first.velocity;
	float velocityAlongNormal = relativeVelocity.x * collisionNormal.x + relativeVelocity.y * collisionNormal.y;

	if (velocityAlongNormal > 0)
		return;
	float restitution = 0.8f;

	float impulseScalar = -(1.0f + restitution) * velocityAlongNormal / 2.0f;
	Vec2f impulse = collisionNormal * impulseScalar;

	first.velocity = first.velocity - impulse;
	second.velocity = second.velocity + impulse;
}

void PhysicsWorld::resolveWallCollision(Ball& ball) {
	if (ball.position.x + ball.radius >= area.x) {
		ball.velocity.x = -ball.velocity.x;
		ball.position.x = area.x - ball.radius;
	}
	else if (ball.position.x - ball.radius <= 0) {
		ball.velocity.x = -ball.velocity.x;
		ball.position.x = ball.radius;
	}

	if (ball.position.y + ball.radius >= area.y) {
		ball.velocity.y = -ball.velocity.y;
		ball.position.y = area.y - ball.radius;
	}
	else if (ball.position.y - ball.radius <= 0) {
		ball.velocity.y = -ball.velocity.y;
		ball.position.y = ball.radius;
	}
}
