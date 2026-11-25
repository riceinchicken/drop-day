#include <SFML/Graphics.hpp>
#include <optional>
#include <string>


// ----- Window -----
const unsigned int windowWidth = 800;
const unsigned int windowHeight = 600;

// ----- Animation -----
const float frameTime = 0.25f;

// ----- Player -----
const float playerSpeed = 200.f;

// ----- Pixels -----
const float pixelSize = 20.f;

// ----- Sprites -----
const int spriteRows = 13;
const int spriteColumns = 13;
const std::string playerSprite[13] =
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
const std::string playerSpriteStep[13] =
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
	"...##..##.###",
	"..##...##....",
	".###...###...",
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

void DrawSprite(sf::RenderWindow& window, sf::RectangleShape& pixel, const std::string sprite[], float x, float y)
{
	for (int row = 0; row < spriteRows; row++)
	{
		for (int column = 0; column < spriteColumns; column++)
		{
			if (sprite[row][column] == '#')
			{
				pixel.setPosition({ x + column * pixelSize, y + row * pixelSize });
				window.draw(pixel);
			}
		}
	}
}

void MovePlayer(float& playerX, float deltaTime)
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
	{
		playerX -= playerSpeed * deltaTime;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
	{
		playerX += playerSpeed * deltaTime;
	}
}

int main()
{
	sf::RenderWindow window(sf::VideoMode({ windowWidth, windowHeight }), "Catch Game");
	window.setFramerateLimit(60);
	sf::Clock clock;
	sf::RectangleShape pixel({ pixelSize, pixelSize });

	float playerX = 270.f;
	float playerY = 300.f;
	float animationTimer = 0.f;
	bool showStepFrame = false;

	while (window.isOpen())
	{
		float deltaTime = clock.restart().asSeconds();
		HandleEvents(window);
		MovePlayer(playerX, deltaTime);

		animationTimer += deltaTime;
		if (animationTimer > frameTime)
		{
			animationTimer = 0.f;
			showStepFrame = !showStepFrame;
		}

		window.clear(sf::Color::Black);
		if (showStepFrame)
		{
			DrawSprite(window, pixel, playerSpriteStep, playerX, playerY);
		}
		else
		{
			DrawSprite(window, pixel, playerSprite, playerX, playerY);
		}
		window.display();
	}
}
