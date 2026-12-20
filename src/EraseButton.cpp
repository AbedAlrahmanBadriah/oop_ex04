#include "EraseButton.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/System/Angle.hpp>

EraseButton::EraseButton()
    : Button("Erase", sf::Color(235, 90, 95))
{
}

void EraseButton::onClick(EditorState& state) const
{
    state.mode = ToolMode::Erase;
}

bool EraseButton::isSelected(const EditorState& state) const
{
    return state.mode == ToolMode::Erase;
}

void EraseButton::draw(sf::RenderTarget& target,
                       const sf::Font& font,
                       const EditorState& state) const
{
    Button::drawFrame(target, isSelected(state));

    const sf::FloatRect iconArea = getIconArea();
    const sf::Vector2f center(
        iconArea.position.x + (iconArea.size.x * 0.5f),
        iconArea.position.y + (iconArea.size.y * 0.5f));

    // Draw a crisp X mark to represent erasing.
    const sf::Vector2f barSize(24.0f, 4.0f);
    sf::RectangleShape bar1(barSize);
    bar1.setOrigin({barSize.x * 0.5f, barSize.y * 0.5f});
    bar1.setPosition(center);
    bar1.setRotation(sf::degrees(45.0f));
    bar1.setFillColor(sf::Color(240, 100, 105));
    target.draw(bar1);

    sf::RectangleShape bar2(barSize);
    bar2.setOrigin({barSize.x * 0.5f, barSize.y * 0.5f});
    bar2.setPosition(center);
    bar2.setRotation(sf::degrees(-45.0f));
    bar2.setFillColor(sf::Color(240, 100, 105));
    target.draw(bar2);

    Button::drawLabel(target, font);
}
