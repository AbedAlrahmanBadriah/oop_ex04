#pragma once

#include "Button.h"
#include "Types.h"

#include <SFML/System/Vector2.hpp>

#include <memory>
#include <vector>

namespace sf
{
    class Font;
    class RenderTarget;
}

class ResourceManager;

class Toolbar
{
public:
    explicit Toolbar(const ResourceManager& resources);

    void layout(unsigned int windowWidth);
    bool handleClick(sf::Vector2f point, EditorState& state) const;
    void handleHover(sf::Vector2f point);
    void draw(sf::RenderTarget& target,
              const sf::Font& font,
              const EditorState& state) const;

private:
    std::vector<std::unique_ptr<Button>> m_buttons;
    float m_width = static_cast<float>(DEFAULT_WINDOW_WIDTH);
};
