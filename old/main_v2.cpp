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
const float playerStartX = 270.f;

// ----- Light -----
const float lightStartRadius = 150.f;
const float lightBlockSize = 20.f;
const int lightColumns = 40;
const int lightRows = 30;
const float lightShrinkSpeed = 7.f;
const float lightGainPerCatch = 25.f;
const float lightMaxRadius = 220.f;
const float lightLossPerCursed = 40.f;
const float lightShrinkPerPoint = 0.5f;

// ----- Fireflies -----
const float fireflySpeed = 120.f;
const float catchDistance = 30.f;
const int fireflyCount = 5;
const int cursedChance = 4;
const int fireflySpeedRange = 100;

struct Firefly
{
	float x;
	float y;
	float speed;
	bool cursed;
};

// ----- Colours -----
const sf::Color playerColor(255, 255, 255);
const sf::Color fireflyColor(255, 220, 100);
const sf::Color lightColor(60, 50, 20);
const sf::Color cursedColor(200, 30, 30);

// ----- Score -----
const float scoreMargin = 10.f;
const float scoreSpacing = 10.f;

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
const std::string restartSprite[13] =
{
	".............",
	"..#######....",
	"..########...",
	"..##....###..",
	"..##.....##..",
	"..##....###..",
	"..########...",
	"..#######....",
	"..##..###....",
	"..##...###...",
	"..##....###..",
	"..##.....##..",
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
	if (playerX > windowWidth - spriteColumns * pixelSize)
	{
		playerX = windowWidth - spriteColumns * pixelSize;
	}
}

void ResetFirefly(Firefly& firefly)
{
	firefly.y = 0.f;
	int maxX = int(windowWidth - spriteColumns * pixelSize);
	firefly.x = float(rand() % maxX);
	firefly.cursed = rand() % cursedChance == 0;
	firefly.speed = fireflySpeed + float(rand() % fireflySpeedRange);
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

void CheckCatch(Firefly& firefly, float playerX, float playerY, int& score, float& lightRadius)
{
	float distance = DistanceToPlayer(firefly, playerX, playerY);
	if (distance < catchDistance)
	{
		if (firefly.cursed)
		{
			lightRadius -= lightLossPerCursed;
			std::cout << "Cursed!" "\n";
		}
		else
		{
			score += 1;
			lightRadius += lightGainPerCatch;
			std::cout << "Score: " << score << "\n";
		}
		ResetFirefly(firefly);
	}
}

void DrawLight(sf::RenderWindow& window, sf::RectangleShape& lightBlock, float playerX, float playerY, float lightRadius)
{
	float centerX = playerX + spriteColumns * pixelSize / 2.f;
	float centerY = playerY + spriteRows * pixelSize / 2.f;

	for (int row = 0; row < lightRows; row++)
	{
		for (int column = 0; column < lightColumns; column++)
		{
			float blockX = column * lightBlockSize;
			float blockY = row * lightBlockSize;
			float dx = blockX + lightBlockSize / 2.f - centerX;
			float dy = blockY + lightBlockSize / 2.f - centerY;

			float distance = std::sqrt(dx * dx + dy * dy);
			if (distance < lightRadius)
			{
				lightBlock.setPosition({ blockX, blockY });
				window.draw(lightBlock);
			}
		}
	}
}

void UpdateLight(float& lightRadius, float deltaTime, int score)
{
	float shrinkSpeed = lightShrinkSpeed + score * lightShrinkPerPoint;
	lightRadius -= shrinkSpeed * deltaTime;
	if (lightRadius < 0.f)
	{
		lightRadius = 0.f;
	}
	if (lightRadius > lightMaxRadius)
	{
		lightRadius = lightMaxRadius;
	}
}

void ResetGame(float& playerX, int& score, float& lightRadius, bool& gameOver, std::vector<Firefly>& fireflies)
{
	playerX = playerStartX;
	score = 0;
	lightRadius = lightStartRadius;
	gameOver = false;
	for (int i = 0; i < fireflyCount; i++)
	{
		ResetFirefly(fireflies[i]);
	}
}

void DrawScore(sf::RenderWindow& window, sf::RectangleShape& pixel, int score)
{
	pixel.setFillColor(fireflyColor);
	for (int i = 0; i < score; i++)
	{
		pixel.setPosition({ scoreMargin + i * scoreSpacing, scoreMargin });
		window.draw(pixel);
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
	lightBlock.setFillColor(lightColor);

	float playerX = playerStartX;
	float playerY = windowHeight - spriteRows * pixelSize - 5.f;
	bool facingLeft = false;
	float animationTimer = 0.f;
	bool isWalking = true;
	bool showStepFrame = false;
	int score = 0;
	float lightRadius = lightStartRadius;
	bool gameOver = false;

	std::vector<Firefly> fireflies;
	for (int i = 0; i < fireflyCount; i++)
	{
		Firefly newFirefly;
		ResetFirefly(newFirefly);
		newFirefly.y = -float(rand() % windowHeight);
		fireflies.push_back(newFirefly);
	}

	while (window.isOpen())
	{
		float deltaTime = clock.restart().asSeconds();
		HandleEvents(window);

		if (!gameOver)
		{
			MovePlayer(playerX, facingLeft, deltaTime, isWalking);
			for (int i = 0; i < fireflyCount; i++)
			{
				UpdateFirefly(fireflies[i], deltaTime);
				CheckCatch(fireflies[i], playerX, playerY, score, lightRadius);
			}
			UpdateLight(lightRadius, deltaTime, score);
			if (lightRadius <= 0.f)
			{
				gameOver = true;
				isWalking = false;
				std::cout << "Game over! Score: " << score << "\n";
				std::cout << "Press R to restart" "\n";
			}
		}

		if (gameOver && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R))
		{
			ResetGame(playerX, score, lightRadius, gameOver, fireflies);
		}

		animationTimer += deltaTime;
		if (animationTimer > frameTime)
		{
			animationTimer = 0.f;
			showStepFrame = !showStepFrame;
		}

		window.clear(sf::Color::Black);
		DrawLight(window, lightBlock, playerX, playerY, lightRadius);

		pixel.setFillColor(playerColor);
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
				if (fireflies[i].cursed)
				{
					pixel.setFillColor(cursedColor);
				}
				else
				{
					pixel.setFillColor(fireflyColor);
				}
				DrawSprite(window, pixel, fireflySprite, fireflies[i].x, fireflies[i].y, false);
			}
		}

		float restartX = windowWidth / 2.f - spriteColumns * pixelSize / 2.f;
		float restartY = windowHeight / 2.f - spriteRows * pixelSize / 2.f;
		if (gameOver && showStepFrame)
		{
			pixel.setFillColor(playerColor);
			DrawSprite(window, pixel, restartSprite, restartX, restartY, false);
		}

		DrawScore(window, pixel, score);
		window.display();
	}
}
