#include "Board.h"

#include "ResourceManager.h"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>

namespace
{
    const float CANVAS_PADDING = 20.0f;
    const unsigned char PREVIEW_ALPHA = 140;
}

Board::Board(std::size_t rows, std::size_t cols)
{
    reset(rows, cols);
}

void Board::reset(std::size_t rows, std::size_t cols)
{
    m_rows = rows;
    m_cols = cols;
    m_hasPlayer = false;
    m_playerPos = GridPos{0, 0};
    m_hasHover = false;
    m_hoverPos = GridPos{0, 0};

    m_grid.clear();
    m_grid.resize(m_rows);
    for (std::size_t r = 0; r < m_rows; ++r)
    {
        m_grid[r].resize(m_cols);
    }

    m_cellSize = computeFittedCellSize();
}

bool Board::getPlayerPos(GridPos& outPos) const
{
    if (!m_hasPlayer)
    {
        return false;
    }
    outPos = m_playerPos;
    return true;
}

float Board::computeFittedCellSize() const
{
    if (m_rows == 0 || m_cols == 0)
    {
        return MAX_CELL_SIZE;
    }

    const float maxByWidth = static_cast<float>(MAX_CANVAS_WIDTH) / static_cast<float>(m_cols);
    const float maxByHeight = static_cast<float>(MAX_CANVAS_HEIGHT) / static_cast<float>(m_rows);
    float fitted = std::floor(std::min(maxByWidth, maxByHeight));

    if (fitted < MIN_CELL_SIZE)
    {
        fitted = MIN_CELL_SIZE;
    }
    if (fitted > MAX_CELL_SIZE)
    {
        fitted = MAX_CELL_SIZE;
    }
    return fitted;
}

sf::Vector2u Board::computeRecommendedWindowSize() const
{
    const float cellSize = computeFittedCellSize();
    const float boardWidth = static_cast<float>(m_cols) * cellSize;
    const float boardHeight = static_cast<float>(m_rows) * cellSize;

    const unsigned int width = std::max(
        MIN_WINDOW_WIDTH,
        static_cast<unsigned int>(std::ceil(boardWidth + (2.0f * CANVAS_PADDING))));
    const unsigned int height = static_cast<unsigned int>(
        std::ceil(TOOLBAR_HEIGHT + boardHeight + (2.0f * CANVAS_PADDING)));

    return {width, height};
}

void Board::updateLayout(unsigned int windowWidth, unsigned int windowHeight)
{
    m_cellSize = computeFittedCellSize();

    const float boardWidth = static_cast<float>(m_cols) * m_cellSize;
    const float boardHeight = static_cast<float>(m_rows) * m_cellSize;
    const float availableHeight = static_cast<float>(windowHeight) - TOOLBAR_HEIGHT;

    m_origin.x = std::floor((static_cast<float>(windowWidth) - boardWidth) * 0.5f);
    m_origin.y = TOOLBAR_HEIGHT + std::floor((availableHeight - boardHeight) * 0.5f);
}

bool Board::inBounds(GridPos pos) const
{
    return pos.row < m_rows && pos.col < m_cols;
}

bool Board::isOccupied(GridPos pos) const
{
    return inBounds(pos) && m_grid[pos.row][pos.col] != nullptr;
}

const GameObject* Board::getObject(GridPos pos) const
{
    if (!inBounds(pos))
    {
        return nullptr;
    }
    return m_grid[pos.row][pos.col].get();
}

bool Board::placeObject(GridPos pos, ObjectType type, const ResourceManager& resources)
{
    if (!inBounds(pos))
    {
        return false;
    }

    if (type == ObjectType::Empty)
    {
        return eraseObject(pos);
    }

    if (type == ObjectType::Count)
    {
        return false;
    }

    // Unique player rule: placing a second player moves the existing player.
    if (type == ObjectType::Player && m_hasPlayer && m_playerPos != pos)
    {
        m_grid[m_playerPos.row][m_playerPos.col].reset();
    }

    // Occupied cell rule: replace whatever was previously at pos.
    if (m_hasPlayer && m_playerPos == pos && type != ObjectType::Player)
    {
        m_hasPlayer = false;
    }

    m_grid[pos.row][pos.col] = createGameObject(type, pos, resources);

    if (type == ObjectType::Player)
    {
        m_hasPlayer = true;
        m_playerPos = pos;
    }

    return true;
}

bool Board::eraseObject(GridPos pos)
{
    if (!inBounds(pos) || m_grid[pos.row][pos.col] == nullptr)
    {
        return false;
    }

    if (m_hasPlayer && m_playerPos == pos)
    {
        m_hasPlayer = false;
    }

    m_grid[pos.row][pos.col].reset();
    return true;
}

bool Board::saveToFile(const std::string& filename) const
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Error: failed to open " << filename << " for writing.\n";
        return false;
    }

    file << m_rows << ' ' << m_cols << '\n';

    for (std::size_t r = 0; r < m_rows; ++r)
    {
        for (std::size_t c = 0; c < m_cols; ++c)
        {
            if (m_grid[r][c] != nullptr)
            {
                file << m_grid[r][c]->getSymbol();
            }
            else
            {
                file << EMPTY_CELL_SYMBOL;
            }
        }
        file << '\n';
    }

    if (!file.good())
    {
        std::cerr << "Error: failed while writing to " << filename << ".\n";
        return false;
    }

    return true;
}

bool Board::loadFromFile(const std::string& filename, const ResourceManager& resources)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Error: failed to open " << filename << " for reading.\n";
        return false;
    }

    std::size_t rows = 0;
    std::size_t cols = 0;
    if (!(file >> rows >> cols))
    {
        std::cerr << "Error: invalid board dimensions in " << filename << ".\n";
        return false;
    }

    if (rows == 0 || cols == 0 || rows > MAX_BOARD_SIZE || cols > MAX_BOARD_SIZE)
    {
        std::cerr << "Error: board dimensions in " << filename
                  << " must be between 1 and " << MAX_BOARD_SIZE << ".\n";
        return false;
    }

    // Consume remainder of the header line and reject unexpected trailing characters.
    std::string headerRest;
    std::getline(file, headerRest);
    for (std::size_t i = 0; i < headerRest.size(); ++i)
    {
        const char ch = headerRest[i];
        if (ch != ' ' && ch != '\t' && ch != '\r')
        {
            std::cerr << "Error: unexpected characters on first line of " << filename << ".\n";
            return false;
        }
    }

    // Validate the entire file before replacing the current board.
    std::vector<std::string> lines;
    bool foundPlayer = false;

    for (std::size_t r = 0; r < rows; ++r)
    {
        std::string line;
        if (!std::getline(file, line))
        {
            std::cerr << "Error: expected " << rows << " grid lines in " << filename
                      << ", found " << r << ".\n";
            return false;
        }

        if (!line.empty() && line[line.size() - 1] == '\r')
        {
            line.pop_back();
        }

        if (line.size() > cols)
        {
            std::cerr << "Error: row " << (r + 1) << " in " << filename
                      << " has length " << line.size() << " which exceeds " << cols << ".\n";
            return false;
        }

        // Pad short lines with spaces in case trailing empty cells were trimmed.
        if (line.size() < cols)
        {
            line.resize(cols, EMPTY_CELL_SYMBOL);
        }

        for (std::size_t c = 0; c < cols; ++c)
        {
            ObjectType type = ObjectType::Empty;
            if (!symbolToObject(line[c], type))
            {
                std::cerr << "Error: invalid symbol '" << line[c] << "' at row "
                          << (r + 1) << ", col " << (c + 1) << " in " << filename << ".\n";
                return false;
            }

            if (type == ObjectType::Player)
            {
                if (foundPlayer)
                {
                    std::cerr << "Error: multiple players found in " << filename << ".\n";
                    return false;
                }
                foundPlayer = true;
            }
        }

        lines.push_back(line);
    }

    reset(rows, cols);

    for (std::size_t r = 0; r < rows; ++r)
    {
        for (std::size_t c = 0; c < cols; ++c)
        {
            ObjectType type = ObjectType::Empty;
            if (symbolToObject(lines[r][c], type) && type != ObjectType::Empty)
            {
                placeObject(GridPos{r, c}, type, resources);
            }
        }
    }

    return true;
}

bool Board::handleClick(sf::Vector2f point,
                        const EditorState& state,
                        const ResourceManager& resources)
{
    GridPos cell;
    if (!screenToGrid(point, cell))
    {
        return false;
    }

    if (state.mode == ToolMode::Erase)
    {
        return eraseObject(cell);
    }

    return placeObject(cell, state.selectedObject, resources);
}

void Board::handleHover(sf::Vector2f point)
{
    GridPos cell;
    if (screenToGrid(point, cell))
    {
        m_hasHover = true;
        m_hoverPos = cell;
    }
    else
    {
        m_hasHover = false;
    }
}

void Board::clearHover()
{
    m_hasHover = false;
}

bool Board::screenToGrid(sf::Vector2f point, GridPos& outPos) const
{
    const float localX = point.x - m_origin.x;
    const float localY = point.y - m_origin.y;
    const float boardWidth = static_cast<float>(m_cols) * m_cellSize;
    const float boardHeight = static_cast<float>(m_rows) * m_cellSize;

    if (localX < 0.0f || localY < 0.0f || localX >= boardWidth || localY >= boardHeight)
    {
        return false;
    }

    const std::size_t col = static_cast<std::size_t>(localX / m_cellSize);
    const std::size_t row = static_cast<std::size_t>(localY / m_cellSize);

    if (!inBounds(GridPos{row, col}))
    {
        return false;
    }

    outPos = GridPos{row, col};
    return true;
}

void Board::draw(sf::RenderTarget& target,
                 const EditorState& state,
                 const ResourceManager& resources) const
{
    if (m_rows == 0 || m_cols == 0)
    {
        return;
    }

    const float boardWidth = static_cast<float>(m_cols) * m_cellSize;
    const float boardHeight = static_cast<float>(m_rows) * m_cellSize;

    // Outer frame around the editing grid.
    sf::RectangleShape border({boardWidth + 4.0f, boardHeight + 4.0f});
    border.setPosition({m_origin.x - 2.0f, m_origin.y - 2.0f});
    border.setFillColor(sf::Color(22, 24, 30));
    border.setOutlineThickness(2.0f);
    border.setOutlineColor(sf::Color(70, 76, 92));
    target.draw(border);

    sf::RectangleShape cellShape({m_cellSize, m_cellSize});
    cellShape.setOutlineThickness(-0.5f);
    cellShape.setOutlineColor(sf::Color(52, 57, 70));

    const sf::Color cellLight(42, 46, 56);
    const sf::Color cellDark(36, 40, 49);

    for (std::size_t r = 0; r < m_rows; ++r)
    {
        for (std::size_t c = 0; c < m_cols; ++c)
        {
            const float x = m_origin.x + (static_cast<float>(c) * m_cellSize);
            const float y = m_origin.y + (static_cast<float>(r) * m_cellSize);

            cellShape.setPosition({x, y});
            cellShape.setFillColor(((r + c) % 2 == 0) ? cellLight : cellDark);
            target.draw(cellShape);

            if (m_grid[r][c] != nullptr)
            {
                m_grid[r][c]->draw(target, m_origin, m_cellSize);
            }
        }
    }

    drawHoverPreview(target, state, resources);
}

void Board::drawHoverPreview(sf::RenderTarget& target,
                             const EditorState& state,
                             const ResourceManager& resources) const
{
    if (!m_hasHover || !inBounds(m_hoverPos))
    {
        return;
    }

    const float x = m_origin.x + (static_cast<float>(m_hoverPos.col) * m_cellSize);
    const float y = m_origin.y + (static_cast<float>(m_hoverPos.row) * m_cellSize);
    const bool occupied = isOccupied(m_hoverPos);

    sf::RectangleShape highlight({m_cellSize, m_cellSize});
    highlight.setPosition({x, y});
    highlight.setOutlineThickness(-2.0f);

    if (state.mode == ToolMode::Erase || state.selectedObject == ObjectType::Empty)
    {
        if (occupied)
        {
            highlight.setFillColor(sf::Color(235, 75, 80, 75));
            highlight.setOutlineColor(sf::Color(245, 95, 100));
        }
        else
        {
            highlight.setFillColor(sf::Color(255, 255, 255, 18));
            highlight.setOutlineColor(sf::Color(130, 140, 160));
        }
        target.draw(highlight);
        return;
    }

    // Place mode with a visible game object: show valid highlight and semi-transparent ghost.
    const sf::Texture* texture = resources.getTexture(state.selectedObject);
    if (texture != nullptr)
    {
        GameObject::drawTexture(
            target, *texture, m_hoverPos, m_origin, m_cellSize, sf::Color::White, PREVIEW_ALPHA);
    }

    highlight.setFillColor(sf::Color(90, 220, 150, 35));
    highlight.setOutlineColor(sf::Color(90, 220, 150));
    target.draw(highlight);
}
