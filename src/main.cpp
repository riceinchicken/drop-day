#include <SFML/Graphics.hpp>
#include <optional>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <cmath>

int main()
{
	srand(unsigned(time(nullptr)));
	sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Catch Game");
	window.setFramerateLimit(60);
	float catcherSpeed = 400.f;
	float catcherX = 340.f;
	sf::CircleShape firefly(8.f);
	float fireflyX = 400.f;
	float fireflyY = 0.f;
	float fireflySpeed = 150.f;
	firefly.setPosition({ fireflyX,fireflyY });
	firefly.setFillColor(sf::Color::Yellow);
	float lightRadius = 220.f;
	sf::CircleShape light(lightRadius);
	light.setFillColor(sf::Color(255, 210, 120, 45));

	sf::RectangleShape catcher({ 120.f, 20.f });
	catcher.setFillColor(sf::Color::White);
	catcher.setPosition({ 340.f,550.f });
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
		fireflyY += fireflySpeed * deltaTime;
		if (fireflyY > 600.f)
		{
			fireflyY = 0.f;
			fireflyX = float(rand() % 784);
		}
		catcher.setPosition({ catcherX,550.f });
		lightRadius -= 12.f * deltaTime;
		if (lightRadius < 0.f)
		{
			std::cout << "The light went out. Final Score:" << score << "\n";
			window.close();
		}
		if (lightRadius > 300.f)
		{
			lightRadius = 300.f;
		}
		light.setRadius(lightRadius);
		light.setPosition({ catcherX + 60.f - lightRadius, 560.f - lightRadius });
		firefly.setPosition({ fireflyX,fireflyY });
		float dx = (fireflyX + 8.f) - (catcherX + 60.f);
		float dy = (fireflyY + 8.f) - 560.f;
		float distance = std::sqrt(dx * dx + dy * dy);
		if (fireflyY + 16.f > 550.f && fireflyY < 570.f && fireflyX + 16.f > catcherX && fireflyX < catcherX + 120.f)
		{
			score += 1;
			std::cout << "Score: " << score << "\n";
			fireflyY = 0.f;
			fireflyX = float(rand() % 784);
			fireflySpeed += 15.f;
			lightRadius += 35.f;
		}


		window.clear(sf::Color(5, 5, 15));
		window.draw(light);
		window.draw(catcher);
		if (lightRadius > distance)
		{
			window.draw(firefly);
		}
		window.display();
	}
}
