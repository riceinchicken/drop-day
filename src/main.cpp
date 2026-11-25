#include <SFML/Graphics.hpp>
#include <optional>

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Catch Game");
    window.setFramerateLimit(60);
    const float pixelSize = 5.f;
    sf::RectangleShape pixel({ pixelSize , pixelSize });
    pixel.setPosition({ 400.f,300.f });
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
        for (int i = 0; i < 10; i++)
        {
            pixel.setPosition({ 400.f + i  * pixelSize, 300.f});
            window.draw(pixel);
        }
        
        window.display();
    }
}
