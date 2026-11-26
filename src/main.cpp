#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <iostream>
#include <vector>

// ----- Window -----
const unsigned int windowWidth = 800;
const unsigned int windowHeight = 600;

// ----- Animation -----
const float frameTime = 0.25f;

// ----- Player -----
const float playerSpeed = 200.f;

// ----- Light -----
const float lightRadius = 150.f;
const float lightBlockSize = 20.f;
const int lightColumns = 40;
const int lightRows = 30;
// ----- Fireflies -----
const float fireflySpeed = 120.f;
const float catchDistance = 30.f;
const int fireflyCount = 5;

struct Firefly
{
	float x;
	float y;
	float speed;
};

// ----- Pixels -----
const float pixelSize = 5.f;

// ----- Sprites -----
const int spriteRows = 13;
const int spriteColumns = 13;
const std::string playerFrontSprite[13] =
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
const std::string playerSideSprite[13] =
{
	"....####.....",
	"...######....",
	"...####.##...",
	"...########..",
	"....#####....",
	"....####.....",
	"....########.",
	"....####...#.",
	"....####..###",
	"....####..#.#",
	".....##...###",
	".....##......",
	".....###.....",
};
const std::string playerSideSpriteStep[13] =
{
	"....####.....",
	"...######....",
	"...####.##...",
	"...########..",
	"....#####....",
	"....####.....",
	"....########.",
	"....####...#.",
	"....####..###",
	"....####..#.#",
	"....####..###",
	"...##..##....",
	"..##...###...",
};
const std::string fireflySprite[13] =
{
	".............",
	".............",
	".............",
	".............",
	"......#......",
	".....###.....",
	"....#####....",
	".....###.....",
	"......#......",
	".............",
	".............",
	".............",
	".............",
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

void DrawSprite(sf::RenderWindow& window, sf::RectangleShape& pixel, const std::string sprite[], float x, float y, bool flipped)
{
	for (int row = 0; row < spriteRows; row++)
	{
		for (int column = 0; column < spriteColumns; column++)
		{
			int sourceColumn = column;
			if (flipped)
			{
				sourceColumn = spriteColumns - 1 - column;
			}
			if (sprite[row][sourceColumn] == '#')
			{
				pixel.setPosition({ x + column * pixelSize, y + row * pixelSize });
				window.draw(pixel);
			}
		}
	}
}

void MovePlayer(float& playerX, bool& facingLeft, float deltaTime, bool& isWalking) 

{

		isWalking = false;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
	{
		playerX -= playerSpeed * deltaTime;
		facingLeft = true;
		isWalking = true;
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
	{
		playerX += playerSpeed * deltaTime;
		facingLeft = false;
		isWalking = true;
	}
	if (playerX < 0.f)
	{
		playerX = 0.f;
	}
	if (playerX > windowWidth -spriteColumns * pixelSize)
	{
		playerX = windowWidth - spriteColumns * pixelSize;
	}
}
void ResetFirefly(Firefly& firefly)
{
	firefly.y = 0.f;
	int maxX = int(windowWidth - spriteColumns * pixelSize);
	firefly.x = float(rand() % maxX);
}
void UpdateFirefly(Firefly& firefly, float deltaTime)
{
	firefly.y += firefly.speed * deltaTime;
	if (firefly.y > windowHeight)
	{
		ResetFirefly(firefly);
	}
}
float DistanceToPlayer(Firefly& firefly, float playerX, float playerY)
{
	float dx = firefly.x - playerX;
	float dy = firefly.y - playerY;
	return std::sqrt(dx * dx + dy * dy);

}
void CheckCatch(Firefly& firefly, float playerX, float playerY, int& score)
{
	float distance = DistanceToPlayer(firefly,playerX,playerY);
	if (distance < catchDistance)
	{
		score += 1;
		std::cout << "Score: " << score << "\n";
		ResetFirefly(firefly);
	}
	

}
void DrawLight(sf::RenderWindow& window, sf::RectangleShape& lightBlock, float playerX, float playerY)
{
	for (int row = 0; row < lightRows; row++)
	{
		for (int column = 0; column < lightColumns; column++)
		{
			float blockX = column * lightBlockSize;
			float blockY = row * lightBlockSize;
			float dx = blockX - playerX;
			float dy = blockY - playerY;

			float distance = std::sqrt(dx * dx + dy * dy);
			if (distance < lightRadius) 
			{
				
				lightBlock.setPosition({ blockX , blockY });
				window.draw(lightBlock);
			}
		}
	}
}

	



int main()
{
	srand(unsigned(time(nullptr)));
	sf::RenderWindow window(sf::VideoMode({ windowWidth, windowHeight }), "Catch Game");
	window.setFramerateLimit(60);
	sf::Clock clock;
	sf::RectangleShape pixel({ pixelSize, pixelSize });
	sf::RectangleShape lightBlock({ lightBlockSize , lightBlockSize });
	lightBlock.setFillColor(sf::Color(60, 50, 20));

	float playerX = 270.f;
	float playerY = windowHeight - spriteRows * pixelSize - 5.f;
	bool facingLeft = false;
	float animationTimer = 0.f;
	bool isWalking = true;
	bool showStepFrame = false;
	int score = 0;

	std::vector<Firefly> fireflies;
	for (int i = 0; i < fireflyCount; i++)
	{
		Firefly newFirefly;
		ResetFirefly(newFirefly);
		newFirefly.y = -float(rand() % windowHeight);
		newFirefly.speed = fireflySpeed;
		fireflies.push_back(newFirefly);
	}

	while (window.isOpen())
	{
		
		float deltaTime = clock.restart().asSeconds();
		HandleEvents(window);
		MovePlayer(playerX, facingLeft, deltaTime, isWalking);
		for (int i = 0; i < fireflyCount; i++)
		{
			UpdateFirefly(fireflies[i], deltaTime);
			CheckCatch(fireflies[i], playerX, playerY, score);
			
		}

		animationTimer += deltaTime;
		if (animationTimer > frameTime)
		{
			animationTimer = 0.f;
			showStepFrame = !showStepFrame;
		}

		window.clear(sf::Color::Black);
		DrawLight(window, lightBlock, playerX, playerY);

		if (!isWalking)
		{
			DrawSprite(window, pixel, playerFrontSprite, playerX, playerY, facingLeft);
		}
		else if (showStepFrame)
		{
			DrawSprite(window, pixel, playerSideSpriteStep, playerX, playerY, facingLeft);
		}
		else
		{
			DrawSprite(window, pixel, playerSideSprite, playerX, playerY, facingLeft);
		}
		for (int i = 0; i < fireflyCount; i++)
		{
			float distance = DistanceToPlayer(fireflies[i], playerX, playerY);
			if (distance < lightRadius)
			{
				DrawSprite(window, pixel, fireflySprite, fireflies[i].x, fireflies[i].y, false);
			}
		}
		window.display();
	}
}
