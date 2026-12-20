#pragma once

#include "Types.h"

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Texture.hpp>

#include <array>

// Single owner of all textures and the UI font loaded once from relative paths under resources/.
class ResourceManager
{
public:
    ResourceManager();

    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;
    ResourceManager(ResourceManager&&) = delete;
    ResourceManager& operator=(ResourceManager&&) = delete;

    const sf::Texture* getTexture(ObjectType type) const noexcept;
    const sf::Font& getFont() const noexcept;

private:
    static constexpr std::size_t VISIBLE_OBJECT_COUNT = OBJECT_TYPE_COUNT - 1; // Excludes Empty

    std::array<sf::Texture, VISIBLE_OBJECT_COUNT> m_textures;
    sf::Font m_font;
};
