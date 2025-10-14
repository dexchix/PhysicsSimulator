#include "Ball.h"

Ball::Ball(Vec2f position, Vec2f velocity, float radius, sf::Color color)
	: position(position), velocity(velocity), radius(radius) {
	graphics = sf::CircleShape(radius);
	graphics.setOrigin({ radius, radius });
	graphics.setPosition({ position.x, position.y });
	graphics.setFillColor(color);
}