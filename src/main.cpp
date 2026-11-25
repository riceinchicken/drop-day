#include <SFML/Graphics.hpp>
#include <optional>

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Catch Game");
    window.setFramerateLimit(60);
    const float pixelSize = 20.f;
    sf::RectangleShape pixel({ pixelSize , pixelSize });
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        window.clear(sf::Color::Black);
        for (int row = 0; row < 5; row++)
        {
            for (int column = 0; column < 10; column++)
            {
                pixel.setPosition({ 400.f + column * pixelSize,200.f + row * pixelSize });
                window.draw(pixel);
            }
        }
        window.display();
    }
}
