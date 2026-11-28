#include "Application.h"
#include "Resources.h"
#include <fstream>
#include <iostream>

Application::Application()
{
    // Load settings
    loadSettings();

    // Load font
    if (!m_font.openFromFile(ResourcePath("Fonts/Roboto-Light.ttf")))
    {
        sf::err() << "Failed to load font";
    }

    // Create board
    m_board = std::make_unique<Board>(
        sf::Vector2f(25.0f, 25.0f),
        m_settings.cellSize, m_settings.boardWidth, m_settings.boardHeight,
        m_settings.randomGenerated
    );

    // Window size: the board plus a side panel
    const float offsetX = m_settings.cellSize * m_settings.boardWidth + 50.0f;
    m_screenWidth = int(offsetX + 200.0f);
    m_screenHeight = int(m_settings.cellSize * m_settings.boardHeight + 50.0f);

    // Simple UI
    m_infoText.setCharacterSize(20);
    m_infoText.setFillColor(sf::Color::White);
    m_infoText.setPosition({ offsetX + 10.0f, 50.0f });
    m_infoText.setString("Generation: 0\n\nPopulation: 0");
}

sf::Vector2u Application::windowSize() const
{
    return { static_cast<unsigned int>(m_screenWidth), static_cast<unsigned int>(m_screenHeight) };
}

void Application::handleEvent(const sf::Event& event)
{
    if (const auto* key = event.getIf<sf::Event::KeyPressed>())
    {
        if (key->code == sf::Keyboard::Key::Space)
        {
            m_running = !m_running;
            m_timer = 0.0f;
        }
        else if (key->code == sf::Keyboard::Key::N && !m_running)
        {
            step();
        }
        else if (key->code == sf::Keyboard::Key::C)
        {
            m_board->clear();
            m_generation = 0;
        }
        else if (key->code == sf::Keyboard::Key::R)
        {
            m_board->randomize(m_random);
            m_generation = 0;
        }
    }
    else if (const auto* press = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (press->button == sf::Mouse::Button::Left)
        {
            m_paint = Paint::Revive;
        }
        else if (press->button == sf::Mouse::Button::Right)
        {
            m_paint = Paint::Kill;
        }
        paint(press->position);
    }
    else if (event.is<sf::Event::MouseButtonReleased>())
    {
        m_paint = Paint::None;
    }
    else if (const auto* move = event.getIf<sf::Event::MouseMoved>())
    {
        paint(move->position);
    }
}

void Application::update(float dt)
{
    if (m_running)
    {
        m_timer += dt;

        if (m_timer >= m_settings.timeStep)
        {
            step();
            m_timer = 0.0f;
        }
    }

    // Also while paused, so the count follows the cells being drawn.
    m_infoText.setString(
        "Generation: " + std::to_string(m_generation) +
        "\n\nPopulation: " + std::to_string(m_board->countAliveCells())
    );
}

void Application::render(sf::RenderTarget& target)
{
    m_board->render(target);
    target.draw(m_infoText);
}

void Application::loadSettings()
{
    std::ifstream in(ResourcePath("settings.ini"));

    if (!in)
    {
        sf::err() << "Failed to load settings.ini";
    }
    else
    {
        for (std::string s; std::getline(in, s); )
        {
            if (s == "# Cell size")
            {
                in >> m_settings.cellSize;
            }
            if (s == "# Board width")
            {
                in >> m_settings.boardWidth;
            }
            if (s == "# Board height")
            {
                in >> m_settings.boardHeight;
            }
            if (s == "# Initial patron random (1 yes, 0 not)")
            {
                in >> m_settings.randomGenerated;
            }
            if (s == "# Time step")
            {
                in >> m_settings.timeStep;
            }
        }
    }
}

void Application::step()
{
    m_board->update();
    ++m_generation;
}

void Application::paint(const sf::Vector2i& point)
{
    // Cells can be drawn at any time, running or paused.
    if (m_paint == Paint::None)
    {
        return;
    }

    m_board->setCellAt(sf::Vector2f(point), m_paint == Paint::Revive);
}
