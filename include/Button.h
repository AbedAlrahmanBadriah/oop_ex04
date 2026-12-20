#pragma once

#include "Types.h"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>

#include <string>

namespace sf
{
    class Font;
    class RenderTarget;
}

// Abstract base class for toolbar buttons.
// Each derived button handles its own click action and drawing.
class Button
{
public:
    virtual ~Button() {}

    void setBounds(const sf::FloatRect& bounds);
    void setHovered(bool hovered);
    bool contains(sf::Vector2f point) const;

    virtual void onClick(EditorState& state) const = 0;
    virtual bool isSelected(const EditorState& state) const = 0;
    virtual void draw(sf::RenderTarget& target,
                      const sf::Font& font,
                      const EditorState& state) const = 0;

protected:
    Button(const std::string& label, sf::Color accentColor);

    void drawFrame(sf::RenderTarget& target, bool selected) const;
    void drawLabel(sf::RenderTarget& target, const sf::Font& font) const;
    sf::FloatRect getIconArea() const;

    sf::FloatRect m_bounds;
    std::string m_label;
    sf::Color m_accentColor;
    bool m_hovered = false;
};
