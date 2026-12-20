#pragma once

#include "GameObject.h"

class Monster : public GameObject
{
public:
    Monster(GridPos pos, const sf::Texture* texture);

    void draw(sf::RenderTarget& target,
              sf::Vector2f origin,
              float cellSize) const override;
};
