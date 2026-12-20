#pragma once

#include "Button.h"

namespace sf
{
    class Texture;
}

class ObjectButton : public Button
{
public:
    ObjectButton(ObjectType type,
                 const std::string& label,
                 const sf::Texture* texture,
                 sf::Color accentColor);

    void onClick(EditorState& state) const override;
    bool isSelected(const EditorState& state) const override;
    void draw(sf::RenderTarget& target,
              const sf::Font& font,
              const EditorState& state) const override;

private:
    ObjectType m_type;
    const sf::Texture* m_texture; // Non-owning pointer into ResourceManager (nullptr for Empty)
};
