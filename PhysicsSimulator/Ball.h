#pragma once
#include "Vec2f.h"
#include <SFML/Graphics.hpp>

class Ball
{
public:
	Vec2f position;
	Vec2f velocity;
	float radius;
	sf::CircleShape graphics;

	Ball(Vec2f position, Vec2f velocity, float radius, sf::Color color);
};

