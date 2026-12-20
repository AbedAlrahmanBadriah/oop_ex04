#pragma once

#include "GameObject.h"
#include "Types.h"

#include <SFML/System/Vector2.hpp>

#include <cstddef>
#include <memory>
#include <optional>
#include <vector>

namespace sf
{
    class RenderTarget;
}

class ResourceManager;

class Board
{
public:
    Board(std::size_t rows, std::size_t cols);

    void reset(std::size_t rows, std::size_t cols);

    std::size_t getRows() const noexcept { return m_rows; }
    std::size_t getCols() const noexcept { return m_cols; }
    float getCellSize() const noexcept { return m_cellSize; }
    sf::Vector2f getOrigin() const noexcept { return m_origin; }
    std::optional<GridPos> getPlayerPos() const noexcept { return m_playerPos; }

    sf::Vector2u computeRecommendedWindowSize() const noexcept;
    void updateLayout(unsigned int windowWidth, unsigned int windowHeight) noexcept;

    bool inBounds(GridPos pos) const noexcept;
    bool isOccupied(GridPos pos) const noexcept;
    const GameObject* getObject(GridPos pos) const noexcept;

    bool placeObject(GridPos pos, ObjectType type, const ResourceManager& resources);
    bool eraseObject(GridPos pos) noexcept;

    std::optional<GridPos> screenToGrid(sf::Vector2f point) const noexcept;
    void draw(sf::RenderTarget& target) const;

private:
    float computeFittedCellSize() const noexcept;

    std::size_t m_rows{};
    std::size_t m_cols{};
    std::vector<std::vector<std::unique_ptr<GameObject>>> m_grid;
    std::optional<GridPos> m_playerPos;

    float m_cellSize = MAX_CELL_SIZE;
    sf::Vector2f m_origin{0.0f, TOOLBAR_HEIGHT};
};
