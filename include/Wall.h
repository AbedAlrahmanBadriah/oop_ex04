#pragma once

#include "GameObject.h"

class Wall : public GameObject
{
public:
    Wall(GridPos pos, const sf::Texture* texture);

    void draw(sf::RenderTarget& target,
              sf::Vector2f origin,
              float cellSize) const override;
};
