#include "Board.h"
#include <random>

Board::Cell::Cell(const sf::Vector2f& pos, float size, bool isAlive)
    :
    m_size{ size },
    m_isAlive{ isAlive }
{
    m_cell.setPosition(pos);
    m_cell.setSize({ size, size });
    m_cell.setOutlineThickness(-1.0f);
    m_cell.setFillColor(sf::Color::White);
    m_cell.setOutlineColor(sf::Color::Black);
}

void Board::Cell::revive()
{
    m_isAlive = true;
}

void Board::Cell::kill()
{
    m_isAlive = false;
}

int Board::Cell::countAliveNeighbors(const Board& board) const
{
    const sf::Vector2f pos = m_cell.getPosition();
    const sf::Vector2i indexPos = static_cast<sf::Vector2i>(
        (pos - board.getPosition()) / m_size
    );
    const int boardWidth = board.getWidth();
    const int boardHeight = board.getHeight();
    int n = 0;

    for (int i = indexPos.x - 1; i <= indexPos.x + 1; ++i)
    {
        for (int j = indexPos.y - 1; j <= indexPos.y + 1; ++j)
        {
            if (i != indexPos.x || j != indexPos.y)
            {
                if (i >= 0 && i < boardWidth && j >= 0 && j < boardHeight)
                {
                    if (board.m_liveCells[i][j])
                    {
                        n++;
                    }
                }
            }
        }
    }

    return n;
}

void Board::Cell::render(sf::RenderTarget& target)
{
    if (m_isAlive)
    {
        target.draw(m_cell);
    }
}

void Board::Cell::update(const Board& board)
{
    const int numNeighbors = countAliveNeighbors(board);
    if (m_isAlive)
    {
        if (numNeighbors != 2 && numNeighbors != 3)
        {
            kill();
        }
    }
    else
    {
        if (numNeighbors == 3)
        {
            revive();
        }
    }
}

Board::Board(const sf::Vector2f& pos,
    float cellSize, int width, int height, bool randomGenerated)
    :
    m_pos{ pos },
    m_cellSize{ cellSize },
    m_width{ width },
    m_height{ height },
    m_cells(static_cast<std::size_t>(width), std::vector<Cell>(static_cast<std::size_t>(height))),
    m_liveCells(static_cast<std::size_t>(width), std::vector<bool>(static_cast<std::size_t>(height), false))
{
    m_border.setPosition(pos);
    m_border.setSize(sf::Vector2f(cellSize * width, cellSize * height));
    m_border.setFillColor(sf::Color::Transparent);
    m_border.setOutlineThickness(s_borderSize);
    m_border.setOutlineColor(sf::Color(120, 120, 120));

    for (int i = 0; i < width; ++i)
    {
        for (int j = 0; j < height; ++j)
        {
            m_cells[i][j] = Cell(
                { pos.x + i * cellSize, pos.y + j * cellSize }, cellSize, false
            );
        }
    }

    if (randomGenerated)
    {
        std::mt19937 random(std::random_device{}());
        randomize(random);
    }
}

void Board::render(sf::RenderTarget& target)
{
    target.draw(m_border);

    for (auto& cell : m_cells)
    {
        for (auto& cel : cell)
        {
            cel.render(target);
        }
    }
}

void Board::update()
{
    copyState();
    for (auto& cell : m_cells)
    {
        for (auto& cel : cell)
        {
            cel.update(*this);
        }
    }
}

void Board::setCellAt(const sf::Vector2f& point, bool alive)
{
    const sf::FloatRect boardBounds = sf::FloatRect(
        m_pos, { m_width * m_cellSize, m_height * m_cellSize }
    );
    if (!boardBounds.contains(point))
    {
        return;
    }

    const sf::Vector2i gridPos = sf::Vector2i(
        static_cast<int>((point.x - m_pos.x) / m_cellSize),
        static_cast<int>((point.y - m_pos.y) / m_cellSize)
    );

    if (alive)
    {
        m_cells[gridPos.x][gridPos.y].revive();
    }
    else
    {
        m_cells[gridPos.x][gridPos.y].kill();
    }
}

int Board::countAliveCells() const
{
    // Count the cells themselves: m_liveCells is the previous generation,
    // kept while computing the next one.
    int n = 0;
    for (const auto& column : m_cells)
    {
        for (const auto& cell : column)
        {
            if (cell.isAlive())
            {
                n++;
            }
        }
    }
    return n;
}

void Board::copyState()
{
    for (int i = 0; i < m_width; ++i)
    {
        for (int j = 0; j < m_height; ++j)
        {
            m_liveCells[i][j] = m_cells[i][j].isAlive();
        }
    }
}

void Board::clear()
{
    for (auto& column : m_cells)
    {
        for (auto& cell : column)
        {
            cell.kill();
        }
    }
}

void Board::randomize(std::mt19937& random)
{
    std::bernoulli_distribution alive(0.5);
    for (auto& column : m_cells)
    {
        for (auto& cell : column)
        {
            if (alive(random))
            {
                cell.revive();
            }
            else
            {
                cell.kill();
            }
        }
    }
}
