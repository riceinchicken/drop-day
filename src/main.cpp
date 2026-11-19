#include <SFML/Graphics.hpp>
#include <optional>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <cmath>
#include <vector>

struct Firefly
{
	float x;
	float y;
	float speed;
	bool cursed;
};

int main()
{
	srand(unsigned(time(nullptr)));
	sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Catch Game");
	window.setFramerateLimit(60);

	float catcherSpeed = 400.f;
	float catcherX = 340.f;
	sf::RectangleShape catcher({ 120.f, 20.f });
	catcher.setFillColor(sf::Color::White);

	sf::CircleShape fireflyShape(8.f);
	fireflyShape.setFillColor(sf::Color::Yellow);

	std::vector<Firefly> fireflies;
	for (int i = 0; i < 5; i++)
	{
		Firefly newFirefly;
		newFirefly.x = float(rand() % 784);
		newFirefly.y = float(rand() % 600) - 600.f;
		newFirefly.speed = 150.f;
		newFirefly.cursed = false;
		fireflies.push_back(newFirefly);
	}
	fireflies[0].cursed = true;
	fireflies[1].cursed = true;

	float lightRadius = 220.f;
	sf::CircleShape light(lightRadius);
	light.setFillColor(sf::Color(255, 210, 120, 45));

	sf::Clock clock;
	int score = 0;

	while (window.isOpen())
	{
		float deltaTime = clock.restart().asSeconds();

		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window.close();
			}
		}

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
		{
			catcherX -= catcherSpeed * deltaTime;
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
		{
			catcherX += catcherSpeed * deltaTime;
		}
		if (catcherX < 0.f)
		{
			catcherX = 0.f;
		}
		if (catcherX > 680.f)
		{
			catcherX = 680.f;
		}
		catcher.setPosition({ catcherX, 550.f });

		for (Firefly& firefly : fireflies)
		{
			firefly.y += firefly.speed * deltaTime;

			if (firefly.y > 600.f)
			{
				firefly.y = 0.f;
				firefly.x = float(rand() % 784);
				firefly.speed = 150.f;
			}

			if (firefly.y + 16.f > 550.f && firefly.y < 570.f && firefly.x + 16.f > catcherX && firefly.x < catcherX + 120.f)
			{
				score += 1;
				std::cout << "Score: " << score << "\n";
				firefly.y = 0.f;
				firefly.x = float(rand() % 784);
				firefly.speed += 15.f;
				lightRadius += 35.f;
			}
		}

		lightRadius -= 12.f * deltaTime;
		if (lightRadius < 0.f)
		{
			std::cout << "GG /SCORE:" << score << "\n";
			window.close();
		}
		if (lightRadius > 300.f)
		{
			lightRadius = 300.f;
		}
		light.setRadius(lightRadius);
		light.setPosition({ catcherX + 60.f - lightRadius, 560.f - lightRadius });

		window.clear(sf::Color(5, 5, 15));
		window.draw(light);
		window.draw(catcher);

		for (Firefly& firefly : fireflies)
		{
			float dx = (firefly.x + 8.f) - (catcherX + 60.f);
			float dy = (firefly.y + 8.f) - 560.f;
			float distance = std::sqrt(dx * dx + dy * dy);

			if (lightRadius > distance)
			{
				fireflyShape.setPosition({ firefly.x, firefly.y });
				if (firefly.cursed)
				{
					fireflyShape.setFillColor(sf::Color::Red);
				}
				else
				{
					fireflyShape.setFillColor(sf::Color::Yellow);
				}
				window.draw(fireflyShape);
			}
		}

		window.display();
	}
}