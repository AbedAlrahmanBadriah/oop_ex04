#include "Button.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Text.hpp>

Button::Button(const std::string& label, sf::Color accentColor)
    : m_bounds({0.0f, 0.0f}, {1.0f, 1.0f})
    , m_label(label)
    , m_accentColor(accentColor)
    , m_hovered(false)
{
}

void Button::setBounds(const sf::FloatRect& bounds)
{
    m_bounds = bounds;
}

void Button::setHovered(bool hovered)
{
    m_hovered = hovered;
}

bool Button::contains(sf::Vector2f point) const
{
    return m_bounds.contains(point);
}

void Button::drawFrame(sf::RenderTarget& target, bool selected) const
{
    sf::RectangleShape rect(m_bounds.size);
    rect.setPosition(m_bounds.position);

    if (selected)
    {
        rect.setFillColor(sf::Color(58, 72, 98));
        rect.setOutlineColor(m_accentColor);
        rect.setOutlineThickness(2.5f);
    }
    else if (m_hovered)
    {
        rect.setFillColor(sf::Color(52, 58, 74));
        rect.setOutlineColor(sf::Color(110, 120, 145));
        rect.setOutlineThickness(1.5f);
    }
    else
    {
        rect.setFillColor(sf::Color(40, 44, 56));
        rect.setOutlineColor(sf::Color(68, 74, 92));
        rect.setOutlineThickness(1.0f);
    }

    target.draw(rect);

    if (selected)
    {
        sf::RectangleShape indicator({m_bounds.size.x, 3.0f});
        indicator.setPosition({m_bounds.position.x, m_bounds.position.y + m_bounds.size.y - 3.0f});
        indicator.setFillColor(m_accentColor);
        target.draw(indicator);
    }
}

void Button::drawLabel(sf::RenderTarget& target, const sf::Font& font) const
{
    sf::Text text(font, m_label, 12);
    text.setFillColor(sf::Color(232, 236, 244));

    const sf::FloatRect bounds = text.getLocalBounds();
    const float textX = m_bounds.position.x + ((m_bounds.size.x - bounds.size.x) * 0.5f) - bounds.position.x;
    const float textY = m_bounds.position.y + m_bounds.size.y - 20.0f - bounds.position.y;
    text.setPosition({textX, textY});

    target.draw(text);
}

sf::FloatRect Button::getIconArea() const
{
    const float iconSize = 32.0f;
    const float iconX = m_bounds.position.x + ((m_bounds.size.x - iconSize) * 0.5f);
    const float iconY = m_bounds.position.y + 8.0f;
    return sf::FloatRect({iconX, iconY}, {iconSize, iconSize});
}
