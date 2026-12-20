#pragma once

#include "Button.h"

class SaveButton : public Button
{
public:
    SaveButton();

    void onClick(EditorState& state) const override;
    bool isSelected(const EditorState& state) const override;
    void draw(sf::RenderTarget& target,
              const sf::Font& font,
              const EditorState& state) const override;
};
