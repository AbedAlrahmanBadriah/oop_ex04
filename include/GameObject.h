#pragma once

#include "Types.h"

#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>

#include <cstdint>
#include <memory>

namespace sf
{
    class RenderTarget;
    class Texture;
}

class ResourceManager;

// Abstract base class for objects placed on the editor board.
// Holds no SFML drawable members and does not inherit from any SFML class;
// temporary SFML drawables are constructed only inside draw().
class GameObject
{
public:
    virtual ~GameObject() = default;

    ObjectType getType() const noexcept { return m_type; }
    char getSymbol() const noexcept { return m_symbol; }
    GridPos getPosition() const noexcept { return m_pos; }

    virtual void draw(sf::RenderTarget& target,
                      sf::Vector2f origin,
                      float cellSize,
                      std::uint8_t alpha = 255) const;

    static void drawTexture(sf::RenderTarget& target,
                            const sf::Texture& texture,
                            GridPos pos,
                            sf::Vector2f origin,
                            float cellSize,
                            sf::Color tint = sf::Color::White,
                            std::uint8_t alpha = 255);

protected:
    GameObject(ObjectType type,
               GridPos pos,
               const sf::Texture* texture,
               sf::Color tint = sf::Color::White);

    GridPos m_pos;
    ObjectType m_type;
    char m_symbol;
    sf::Color m_tint;
    const sf::Texture* m_texture; // Non-owning pointer into ResourceManager
};

std::unique_ptr<GameObject> createGameObject(ObjectType type,
                                             GridPos pos,
                                             const ResourceManager& resources);
