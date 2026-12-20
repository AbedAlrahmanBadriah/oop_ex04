#include "GameObject.h"

#include "Diamond.h"
#include "Gift.h"
#include "Monster.h"
#include "Player.h"
#include "ResourceManager.h"
#include "Stone.h"
#include "Wall.h"

#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>

#include <algorithm>

GameObject::GameObject(ObjectType type,
                       GridPos pos,
                       const sf::Texture* texture,
                       sf::Color tint)
    : m_pos(pos)
    , m_type(type)
    , m_symbol(objectToSymbol(type))
    , m_tint(tint)
    , m_texture(texture)
{
}

void GameObject::draw(sf::RenderTarget& target,
                      sf::Vector2f origin,
                      float cellSize,
                      std::uint8_t alpha) const
{
    if (m_texture == nullptr)
    {
        return;
    }

    drawTexture(target, *m_texture, m_pos, origin, cellSize, m_tint, alpha);
}

void GameObject::drawTexture(sf::RenderTarget& target,
                             const sf::Texture& texture,
                             GridPos pos,
                             sf::Vector2f origin,
                             float cellSize,
                             sf::Color tint,
                             std::uint8_t alpha)
{
    sf::Sprite sprite(texture);

    const sf::Vector2u texSize = texture.getSize();
    if (texSize.x == 0 || texSize.y == 0)
    {
        return;
    }

    const float padding = cellSize * 0.06f;
    const float available = std::max(1.0f, cellSize - (2.0f * padding));
    const float scaleX = available / static_cast<float>(texSize.x);
    const float scaleY = available / static_cast<float>(texSize.y);
    const float scale = std::min(scaleX, scaleY);

    sprite.setScale({scale, scale});

    const float drawWidth = static_cast<float>(texSize.x) * scale;
    const float drawHeight = static_cast<float>(texSize.y) * scale;
    const float cellX = origin.x + (static_cast<float>(pos.col) * cellSize);
    const float cellY = origin.y + (static_cast<float>(pos.row) * cellSize);

    sprite.setPosition({
        cellX + ((cellSize - drawWidth) * 0.5f),
        cellY + ((cellSize - drawHeight) * 0.5f)
    });
    sprite.setColor(sf::Color(tint.r, tint.g, tint.b, alpha));

    target.draw(sprite);
}

std::unique_ptr<GameObject> createGameObject(ObjectType type,
                                             GridPos pos,
                                             const ResourceManager& resources)
{
    const sf::Texture* texture = resources.getTexture(type);
    switch (type)
    {
    case ObjectType::Player:  return std::make_unique<Player>(pos, texture);
    case ObjectType::Monster: return std::make_unique<Monster>(pos, texture);
    case ObjectType::Diamond: return std::make_unique<Diamond>(pos, texture);
    case ObjectType::Wall:    return std::make_unique<Wall>(pos, texture);
    case ObjectType::Stone:   return std::make_unique<Stone>(pos, texture);
    case ObjectType::Gift:    return std::make_unique<Gift>(pos, texture);
    case ObjectType::Empty:
    case ObjectType::Count:   return nullptr;
    }
    return nullptr;
}
