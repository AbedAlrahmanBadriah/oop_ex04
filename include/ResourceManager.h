#pragma once

#include "Types.h"

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Texture.hpp>

#include <vector>

// Single owner of all textures and the UI font loaded once from relative paths under resources/.
class ResourceManager
{
public:
    ResourceManager();

    bool load();

    const sf::Texture* getTexture(ObjectType type) const;
    const sf::Font& getFont() const;

private:
    static const std::size_t VISIBLE_OBJECT_COUNT = 6; // Player..Gift (excludes Empty)

    std::vector<sf::Texture> m_textures;
    sf::Font m_font;
};
