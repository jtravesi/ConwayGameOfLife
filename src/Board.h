#pragma once

#include <vector>
#include <random>
#include <SFML/Graphics.hpp>

class Board
{
public:
    // Constructor
    Board(const sf::Vector2f& pos,
        float cellSize, int width, int height, bool randomGenerated);

    // Functions
    void render(sf::RenderTarget& target);
    void update();
    // Brings the cell under point to life or kills it; points outside the
    // board are ignored.
    void setCellAt(const sf::Vector2f& point, bool alive);
    int countAliveCells() const;
    void clear();
    // Brings each cell to life or kills it at random, half and half
    void randomize(std::mt19937& random);

    // Getters
    sf::Vector2f getPosition() const { return m_pos; }
    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }

private:
    void copyState();

private:
    class Cell
    {
    public:
        // Constructors
        Cell() = default;
        Cell(const sf::Vector2f& pos, float size, bool isAlive);

        // Functions
        void revive();
        void kill();
        int countAliveNeighbors(const Board& board) const;
        void render(sf::RenderTarget& target);
        void update(const Board& board);

        // Getters
        bool isAlive() const { return m_isAlive; }

    private:
        sf::RectangleShape m_cell{};
        float m_size{};
        bool m_isAlive{ false };
    };

private:
    // Border
    sf::RectangleShape m_border{};

    // Board
    sf::Vector2f m_pos{};
    float m_cellSize{};
    int m_width{};
    int m_height{};
    std::vector<std::vector<Cell>> m_cells{};

    // The previous generation, read while computing the next one so every
    // cell changes at the same time
    std::vector<std::vector<bool>> m_liveCells{};

    // Constants
    static constexpr float s_borderSize{ 2.0f };
};
