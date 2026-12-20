#pragma once

#include "GameObject.h"
#include "Types.h"

#include <SFML/System/Vector2.hpp>

#include <cstddef>
#include <memory>
#include <string>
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

    std::size_t getRows() const { return m_rows; }
    std::size_t getCols() const { return m_cols; }
    float getCellSize() const { return m_cellSize; }
    sf::Vector2f getOrigin() const { return m_origin; }
    bool getPlayerPos(GridPos& outPos) const;

    sf::Vector2u computeRecommendedWindowSize() const;
    void updateLayout(unsigned int windowWidth, unsigned int windowHeight);

    bool inBounds(GridPos pos) const;
    bool isOccupied(GridPos pos) const;
    const GameObject* getObject(GridPos pos) const;

    bool placeObject(GridPos pos, ObjectType type, const ResourceManager& resources);
    bool eraseObject(GridPos pos);

    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename, const ResourceManager& resources);

    bool handleClick(sf::Vector2f point,
                     const EditorState& state,
                     const ResourceManager& resources);
    void handleHover(sf::Vector2f point);
    void clearHover();

    bool screenToGrid(sf::Vector2f point, GridPos& outPos) const;
    void draw(sf::RenderTarget& target,
              const EditorState& state,
              const ResourceManager& resources) const;

private:
    float computeFittedCellSize() const;
    void drawHoverPreview(sf::RenderTarget& target,
                          const EditorState& state,
                          const ResourceManager& resources) const;

    std::size_t m_rows = 0;
    std::size_t m_cols = 0;
    std::vector<std::vector<std::unique_ptr<GameObject>>> m_grid;
    bool m_hasPlayer = false;
    GridPos m_playerPos;

    bool m_hasHover = false;
    GridPos m_hoverPos;

    float m_cellSize = MAX_CELL_SIZE;
    sf::Vector2f m_origin{0.0f, TOOLBAR_HEIGHT};
};
