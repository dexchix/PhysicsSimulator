#pragma once
#include <vector>
#include "Vec2f.h"
#include "Ball.h"

class PhysicsWorld
{
private:
	Vec2f area;
	std::vector<Ball>& balls;
public:
	PhysicsWorld(Vec2f area, std::vector<Ball>& balls);
	void runSimulation(sf::RenderWindow &window);
private:
	bool detectedBallCollision(Ball &first, Ball&second);
	void resolveBallCollision(Ball& first, Ball& second);
	void resolveWallCollision(Ball& ball);
};

