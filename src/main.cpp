#include <SFML/Graphics.hpp>
#include <optional>

int main()
{
	sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Catch Game");
	window.setFramerateLimit(60);
	float catcherSpeed = 400.f;
	float catcherX = 340.f;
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
			catcher.setPosition({ catcherX,550.f });

		window.clear(sf::Color(30, 30, 40));
		window.draw(catcher);

		window.display();
	}
}
