#include <SFML/Graphics.hpp>
#include "PhysicsWorld.h"


int main()
{
	std::vector<Ball> balls;
	balls.push_back(Ball{ {30,-30},{300, 500}, 20, sf::Color::Green });
	balls.push_back(Ball{ {450,-30},{-300, -500}, 30, sf::Color::Red });
	balls.push_back(Ball{ {200,200},{300, 20}, 25, sf::Color::White });


	Vec2f area{ 700,400 };
	PhysicsWorld world{ area, balls };

	sf::RenderWindow window(sf::VideoMode(area.x, area.y), "SFML works!");

	world.runSimulation(window);

	return 0;
}