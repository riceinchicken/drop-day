#include <SFML/Graphics.hpp>
#include <optional>
#include <cstdlib>

int main()
{
	sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Catch Game");
	window.setFramerateLimit(60);
	float catcherSpeed = 400.f;
	float catcherX = 340.f;
	sf::CircleShape firefly(8.f);
	sf::Color::Yellow;
	float fireflyX = 400.f;
	float fireflyY = 0.f;
	float fireflySpeed = 150.f;
	firefly.setPosition({ fireflyX,fireflyY });
	firefly.setFillColor(sf::Color::Yellow);
	

	sf::RectangleShape catcher({ 120.f, 20.f });
	catcher.setFillColor(sf::Color::White);
	catcher.setPosition({ 340.f,550.f });
	sf::Clock clock;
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
			firefly.setPosition({ fireflyX,fireflyY });

		window.clear(sf::Color(30, 30, 40));
		window.draw(catcher);
		window.draw(firefly);
		window.display();
	}
}
