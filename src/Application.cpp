#include "Application.h"
#include "Resources.h"
#include <algorithm>
#include <cmath>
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
    m_screenWidth = int(offsetX + 240.0f);
    m_screenHeight = int(m_settings.cellSize * m_settings.boardHeight + 50.0f);

    // Simple UI
    m_infoText.setCharacterSize(20);
    m_infoText.setFillColor(sf::Color::White);
    m_infoText.setPosition({ offsetX + 10.0f, 50.0f });

    // Controls, as a column of keys and a column of what they do
    m_keysText.setCharacterSize(16);
    m_keysText.setFillColor(sf::Color(170, 170, 170));
    m_keysText.setLineSpacing(1.4f);
    m_keysText.setPosition({ offsetX + 10.0f, 300.0f });
    m_keysText.setString("Space\nN\nC\nR\n+  -\nLeft click\nRight click\nEsc");
    m_actionsText.setCharacterSize(16);
    m_actionsText.setFillColor(sf::Color(170, 170, 170));
    m_actionsText.setLineSpacing(1.4f);
    m_actionsText.setPosition({ offsetX + 100.0f, 300.0f });
    m_actionsText.setString("Run / pause\nNext generation\nClear\nRandom\nSpeed\nDraw\nErase\nQuit");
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
    else if (const auto* text = event.getIf<sf::Event::TextEntered>())
    {
        // Read + and - as typed characters, so they work on any keyboard
        // layout and on the numeric keypad.
        if (text->unicode == '+')
        {
            changeSpeed(1);
        }
        else if (text->unicode == '-')
        {
            changeSpeed(-1);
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
        // Carry the time left over to the next step instead of dropping it,
        // or the speed would depend on the frame rate. A few steps at most
        // per frame, so a long pause doesn't fast-forward.
        m_timer += dt;
        for (int steps = 0; m_timer >= m_settings.timeStep && steps < s_maxStepsPerFrame; ++steps)
        {
            step();
            m_timer -= m_settings.timeStep;
        }
        m_timer = std::min(m_timer, m_settings.timeStep);
    }

    // Also while paused, so the count follows the cells being drawn.
    const int speed = static_cast<int>(std::lround(1.0f / m_settings.timeStep));
    m_infoText.setString(
        std::string(m_running ? "Running" : "Paused") +
        "\n\nGeneration: " + std::to_string(m_generation) +
        "\n\nPopulation: " + std::to_string(m_board->countAliveCells()) +
        "\n\nSpeed: " + std::to_string(speed) + " / s"
    );
}

void Application::render(sf::RenderTarget& target)
{
    m_board->render(target);
    target.draw(m_infoText);
    target.draw(m_keysText);
    target.draw(m_actionsText);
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

void Application::changeSpeed(int direction)
{
    // Start from the current speed, which settings.ini may have set to a
    // value that isn't in the list.
    const float speed = 1.0f / m_settings.timeStep;
    constexpr float tolerance = 0.01f;

    if (direction > 0)
    {
        for (float s : s_speeds)
        {
            if (s > speed + tolerance)
            {
                m_settings.timeStep = 1.0f / s;
                return;
            }
        }
    }
    else
    {
        for (auto it = s_speeds.rbegin(); it != s_speeds.rend(); ++it)
        {
            if (*it < speed - tolerance)
            {
                m_settings.timeStep = 1.0f / *it;
                return;
            }
        }
    }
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
