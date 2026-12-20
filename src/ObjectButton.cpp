#include "ObjectButton.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>

#include <algorithm>

ObjectButton::ObjectButton(ObjectType type,
                           const std::string& label,
                           const sf::Texture* texture,
                           sf::Color accentColor)
    : Button(label, accentColor)
    , m_type(type)
    , m_texture(texture)
{
}

void ObjectButton::onClick(EditorState& state) const
{
    state.mode = ToolMode::Place;
    state.selectedObject = m_type;
}

bool ObjectButton::isSelected(const EditorState& state) const
{
    return state.mode == ToolMode::Place && state.selectedObject == m_type;
}

void ObjectButton::draw(sf::RenderTarget& target,
                        const sf::Font& font,
                        const EditorState& state) const
{
    Button::drawFrame(target, isSelected(state));

    const sf::FloatRect iconArea = getIconArea();

    if (m_texture != nullptr)
    {
        sf::Sprite sprite(*m_texture);
        const sf::Vector2u texSize = m_texture->getSize();
        if (texSize.x > 0 && texSize.y > 0)
        {
            const float scaleX = iconArea.size.x / static_cast<float>(texSize.x);
            const float scaleY = iconArea.size.y / static_cast<float>(texSize.y);
            const float scale = std::min(scaleX, scaleY);
            sprite.setScale({scale, scale});

            const float drawW = static_cast<float>(texSize.x) * scale;
            const float drawH = static_cast<float>(texSize.y) * scale;
            sprite.setPosition({
                iconArea.position.x + ((iconArea.size.x - drawW) * 0.5f),
                iconArea.position.y + ((iconArea.size.y - drawH) * 0.5f)
            });
            target.draw(sprite);
        }
    }
    else
    {
        // Empty cell icon
        sf::RectangleShape emptyCell({iconArea.size.x - 6.0f, iconArea.size.y - 6.0f});
        emptyCell.setPosition({iconArea.position.x + 3.0f, iconArea.position.y + 3.0f});
        emptyCell.setFillColor(sf::Color(30, 34, 42));
        emptyCell.setOutlineColor(sf::Color(150, 160, 180));
        emptyCell.setOutlineThickness(1.5f);
        target.draw(emptyCell);
    }

    Button::drawLabel(target, font);
}
