#pragma once

#include <array>
#include <memory>
#include "Board.h"

class Application
{
public:
    // Read from Resources/settings.ini. These defaults are used for any
    // value the file doesn't set.
    struct Settings
    {
        float cellSize = 12.0f;
        int boardWidth = 80;
        int boardHeight = 60;
        bool randomGenerated = false;
        float timeStep = 0.1f;
    };

public:
    Application();

    // Size of the window the board and the side panel need
    sf::Vector2u windowSize() const;

    void handleEvent(const sf::Event& event);
    void update(float dt);
    void render(sf::RenderTarget& target);

private:
    void loadSettings();
    void step();  // Advances one generation
    // Moves to the next speed up (direction 1) or down (-1)
    void changeSpeed(int direction);
    void paint(const sf::Vector2i& point);


private:
    std::unique_ptr<Board> m_board{};
    std::mt19937 m_random{ std::random_device{}() };

    bool m_running{ false };  // Paused until Space is pressed
    float m_timer{ 0.0f };
    int m_generation{ 0 };
    static constexpr int s_maxStepsPerFrame = 4;
    // Speeds that + and - step through, in generations per second
    static constexpr std::array<float, 7> s_speeds{ 1.0f, 2.0f, 5.0f, 10.0f, 20.0f, 30.0f, 60.0f };

    int m_screenWidth{};
    int m_screenHeight{};

    // Mouse painting: the left button brings cells to life while held, the
    // right one kills them.
    enum class Paint { None, Revive, Kill };
    Paint m_paint{ Paint::None };

    Settings m_settings{};

    sf::Font m_font{};
    sf::Text m_infoText{ m_font };
    sf::Text m_keysText{ m_font };
    sf::Text m_actionsText{ m_font };


};
