#include "ResourceManager.h"

#include <array>
#include <stdexcept>
#include <string>

namespace
{
    constexpr std::array<const char*, 6> TEXTURE_PATHS = {
        "resources/player.png",
        "resources/monster.png",
        "resources/diamond.png",
        "resources/wall.png",
        "resources/stone.png",
        "resources/gift.png"
    };

    constexpr const char* FONT_PATH = "resources/font.ttf";
}

ResourceManager::ResourceManager()
{
    for (std::size_t i = 0; i < VISIBLE_OBJECT_COUNT; ++i)
    {
        if (!m_textures[i].loadFromFile(TEXTURE_PATHS[i]))
        {
            throw std::runtime_error(std::string("Failed to load texture: ") + TEXTURE_PATHS[i]);
        }
        m_textures[i].setSmooth(true);
    }

    if (!m_font.openFromFile(FONT_PATH))
    {
        throw std::runtime_error(std::string("Failed to load font: ") + FONT_PATH);
    }
}

const sf::Texture* ResourceManager::getTexture(ObjectType type) const noexcept
{
    const std::size_t index = static_cast<std::size_t>(type);
    if (index >= VISIBLE_OBJECT_COUNT)
    {
        return nullptr;
    }
    return &m_textures[index];
}

const sf::Font& ResourceManager::getFont() const noexcept
{
    return m_font;
}
