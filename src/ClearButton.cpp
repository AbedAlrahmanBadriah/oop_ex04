#include "ClearButton.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

ClearButton::ClearButton()
    : Button("Blank Page", sf::Color(240, 196, 80))
{
}

void ClearButton::onClick(EditorState& state) const
{
    state.requestClear = true;
}

bool ClearButton::isSelected(const EditorState& state) const
{
    (void)state;
    return false;
}

void ClearButton::draw(sf::RenderTarget& target,
                       const sf::Font& font,
                       const EditorState& state) const
{
    Button::drawFrame(target, isSelected(state));

    const sf::FloatRect iconArea = getIconArea();

    // Draw a blank document page icon.
    sf::RectangleShape page({20.0f, 26.0f});
    page.setPosition({iconArea.position.x + 6.0f, iconArea.position.y + 3.0f});
    page.setFillColor(sf::Color(238, 240, 245));
    page.setOutlineColor(sf::Color(110, 118, 136));
    page.setOutlineThickness(1.5f);
    target.draw(page);

    Button::drawLabel(target, font);
}
