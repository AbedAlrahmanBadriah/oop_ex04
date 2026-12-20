#pragma once

#include "GameObject.h"

class Player : public GameObject
{
public:
    Player(GridPos pos, const sf::Texture* texture);

    void draw(sf::RenderTarget& target,
              sf::Vector2f origin,
              float cellSize) const override;
};
