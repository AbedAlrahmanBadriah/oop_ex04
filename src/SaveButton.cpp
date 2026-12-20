#include "SaveButton.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

SaveButton::SaveButton()
    : Button("Save", sf::Color(86, 200, 128))
{
}

void SaveButton::onClick(EditorState& state) const
{
    state.requestSave = true;
}

bool SaveButton::isSelected(const EditorState& state) const
{
    (void)state;
    return false;
}

void SaveButton::draw(sf::RenderTarget& target,
                      const sf::Font& font,
                      const EditorState& state) const
{
    Button::drawFrame(target, isSelected(state));

    const sf::FloatRect iconArea = getIconArea();
    const float left = iconArea.position.x + 4.0f;
    const float top = iconArea.position.y + 4.0f;

    // Draw a simple floppy-disk icon.
    sf::RectangleShape body({24.0f, 24.0f});
    body.setPosition({left, top});
    body.setFillColor(sf::Color(70, 168, 112));
    body.setOutlineColor(sf::Color(32, 82, 54));
    body.setOutlineThickness(1.5f);
    target.draw(body);

    sf::RectangleShape shutter({12.0f, 7.0f});
    shutter.setPosition({left + 6.0f, top + 1.0f});
    shutter.setFillColor(sf::Color(220, 226, 232));
    target.draw(shutter);

    sf::RectangleShape label({16.0f, 8.0f});
    label.setPosition({left + 4.0f, top + 14.0f});
    label.setFillColor(sf::Color(244, 246, 250));
    target.draw(label);

    Button::drawLabel(target, font);
}
