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
// temporary SFML drawables are constructed only inside drawSprite().
class GameObject
{
public:
    virtual ~GameObject() {}

    ObjectType getType() const { return m_type; }
    char getSymbol() const { return m_symbol; }
    GridPos getPosition() const { return m_pos; }

    virtual void draw(sf::RenderTarget& target,
                      sf::Vector2f origin,
                      float cellSize) const = 0;

    static void drawTexture(sf::RenderTarget& target,
                            const sf::Texture& texture,
                            GridPos pos,
                            sf::Vector2f origin,
                            float cellSize,
                            sf::Color tint,
                            std::uint8_t alpha);

protected:
    GameObject(ObjectType type,
               GridPos pos,
               const sf::Texture* texture);

    void drawSprite(sf::RenderTarget& target,
                    sf::Vector2f origin,
                    float cellSize) const;

    GridPos m_pos;
    ObjectType m_type;
    char m_symbol;
    const sf::Texture* m_texture; // Non-owning pointer into ResourceManager
};

std::unique_ptr<GameObject> createGameObject(ObjectType type,
                                             GridPos pos,
                                             const ResourceManager& resources);
