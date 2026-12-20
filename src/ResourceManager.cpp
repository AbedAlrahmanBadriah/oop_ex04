#include "ResourceManager.h"

#include <iostream>

namespace
{
    const char* const TEXTURE_PATHS[] = {
        "resources/player.png",
        "resources/monster.png",
        "resources/diamond.png",
        "resources/wall.png",
        "resources/stone.png",
        "resources/gift.png"
    };

    const char* const FONT_PATH = "resources/font.ttf";
}

ResourceManager::ResourceManager()
    : m_textures(VISIBLE_OBJECT_COUNT)
{
}

bool ResourceManager::load()
{
    for (std::size_t i = 0; i < VISIBLE_OBJECT_COUNT; ++i)
    {
        if (!m_textures[i].loadFromFile(TEXTURE_PATHS[i]))
        {
            std::cerr << "Error: failed to load texture: " << TEXTURE_PATHS[i] << '\n';
            return false;
        }
        m_textures[i].setSmooth(true);
    }

    if (!m_font.openFromFile(FONT_PATH))
    {
        std::cerr << "Error: failed to load font: " << FONT_PATH << '\n';
        return false;
    }

    return true;
}

const sf::Texture* ResourceManager::getTexture(ObjectType type) const
{
    const std::size_t index = static_cast<std::size_t>(type);
    if (index >= VISIBLE_OBJECT_COUNT)
    {
        return nullptr;
    }
    return &m_textures[index];
}

const sf::Font& ResourceManager::getFont() const
{
    return m_font;
}
