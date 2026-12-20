#pragma once

#include "GameObject.h"

class Diamond : public GameObject
{
public:
    Diamond(GridPos pos, const sf::Texture* texture);

    void draw(sf::RenderTarget& target,
              sf::Vector2f origin,
              float cellSize) const override;
};
