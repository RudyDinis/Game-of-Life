#include <SFML/Graphics.hpp>

sf::VertexArray resize(float width, float height)
{
    sf::VertexArray grid(sf::PrimitiveType::Lines);

    const float step = 40.f;

    for (float x = 0; x <= width; x += step)
    {
        sf::Vertex v1{{x, 0}, sf::Color::White};
        sf::Vertex v2{{x, height}, sf::Color::White};
        grid.append(v1);
        grid.append(v2);
    }

    for (float y = 0; y <= height; y += step)
    {
        sf::Vertex v1{{0, y}, sf::Color::White};
        sf::Vertex v2{{width, y}, sf::Color::White};
        grid.append(v1);
        grid.append(v2);
    }

    return grid;
}

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 800}), "Fixed Grid");

    sf::View view(sf::FloatRect({0.f, 0.f}, {800.f, 800.f}));
    window.setView(view);

    sf::VertexArray grid(sf::PrimitiveType::Lines);

    const float step = 40.f;

    for (float x = 0; x <= 800; x += step)
    {
        sf::Vertex v1{{x, 0}, sf::Color::White};
        sf::Vertex v2{{x, 800}, sf::Color::White};
        grid.append(v1);
        grid.append(v2);
    }

    for (float y = 0; y <= 800; y += step)
    {
        sf::Vertex v1{{0, y}, sf::Color::White};
        sf::Vertex v2{{800, y}, sf::Color::White};
        grid.append(v1);
        grid.append(v2);
    }

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (event->is<sf::Event::Resized>())
            {
                auto size = window.getSize();
                float aspect = float(size.x) / float(size.y);

                sf::View view(sf::FloatRect({0.f, 0.f}, {800.f * aspect, 800.f}));
                window.setView(view);
                grid = resize(float(size.x), float(size.y));
            }
        }

        window.clear();
        window.draw(grid);
        window.display();
    }
}