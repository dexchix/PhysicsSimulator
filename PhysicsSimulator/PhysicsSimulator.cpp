#include <SFML/Graphics.hpp>
#include "Vec2f.h"
#include <vector>
#include <random>

struct Raindrop {
    Vec2f position;
    Vec2f velocity;
    float lifetime;
};

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Rain Simulator");

    std::vector<Raindrop> raindrops;
    Vec2f gravity(0, 300.0f);

    // Генератор случайных чисел
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> distX(0, 800);
    std::uniform_real_distribution<float> distSpeed(100, 300);

    sf::Clock clock;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        float deltaTime = clock.restart().asSeconds();

        for (int i = 0; i < 3; i++) { // 3 новые капли за кадр
            Raindrop newDrop;
            newDrop.position = Vec2f(distX(gen), -10); // Случайный X, сверху за экраном
            newDrop.velocity = Vec2f(0, distSpeed(gen)); // Случайная скорость вниз
            newDrop.lifetime = 1.0f;
            raindrops.push_back(newDrop);
        }

        for (auto& drop : raindrops) {
            // Применяем гравитацию (дождь ускоряется)
            drop.velocity = drop.velocity + gravity * deltaTime;
            drop.position = drop.position + drop.velocity * deltaTime;
            drop.lifetime -= deltaTime;
        }

        raindrops.erase(
            std::remove_if(raindrops.begin(), raindrops.end(),
                [](const Raindrop& drop) {
                    return drop.position.y > 600 || drop.lifetime <= 0;
                }),
            raindrops.end()
        );

        // 4. ОТРИСОВКА
        window.clear(sf::Color(50, 50, 100));

        for (const auto& drop : raindrops) {
            sf::CircleShape dropShape(2); // Маленькие кружки для капель
            dropShape.setFillColor(sf::Color(200, 200, 255));
            dropShape.setPosition(drop.position.x, drop.position.y);
            window.draw(dropShape);
        }

        window.display();
    }
}