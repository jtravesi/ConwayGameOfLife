#include "Application.h"

int main()
{
    Application app;

    sf::RenderWindow window(sf::VideoMode(app.windowSize()), "Conway's Game of Life",
                            sf::Style::Titlebar | sf::Style::Close);
    sf::Clock clock;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else
            {
                app.handleEvent(*event);
            }
        }

        if (!window.isOpen())
        {
            break;
        }

        app.update(clock.restart().asSeconds());

        window.clear();
        app.render(window);
        window.display();
    }

    return 0;
}
