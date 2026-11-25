#include <SFML/Graphics.hpp>
#include <optional>
#include <string>


// ----- Window -----
const unsigned int windowWidth = 800;
const unsigned int windowHeight = 600;

// ----- Pixels -----
const float pixelSize = 20.f;

// ----- Block -----
const float blockStartX = 270.f;
const float blockStartY = 170.f;
const int blockRows = 13;
const int blockColumns = 13;

// ----- Sprite -----
const std::string sprite[13] =
{
	".....###.....",
	"....#####....",
	"....#.#.#....",
	"....#####....",
	".....###.....",
	"...#########.",
	"..#.#####..#.",
	"..#.#####..#.",
	"....#####.###",
	"....##.##.#.#",
	"....##.##.###",
	"....##.##....",
	"...###.###...",
};

void HandleEvents(sf::RenderWindow& window)
{
	while (const std::optional event = window.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			window.close();
		}
	}
}

void DrawBlock(sf::RenderWindow& window, sf::RectangleShape& pixel)
{
	for (int row = 0; row < blockRows; row++)
	{
		for (int column = 0; column < blockColumns; column++)
		{
			if (sprite[row][column] == '#')
			{
				pixel.setPosition({ blockStartX + column * pixelSize, blockStartY + row * pixelSize });
				window.draw(pixel);
			}
		}
	}
}
int main()
{
	sf::RenderWindow window(sf::VideoMode({ windowWidth, windowHeight }), "Catch Game");
	window.setFramerateLimit(60);

	sf::RectangleShape pixel({ pixelSize, pixelSize });

	while (window.isOpen())
	{
		HandleEvents(window);

		window.clear(sf::Color::Black);
		DrawBlock(window, pixel);
		window.display();
	}
}
