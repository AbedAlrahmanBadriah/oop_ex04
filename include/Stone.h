#pragma once

#include "GameObject.h"

class Stone : public GameObject
{
public:
    Stone(GridPos pos, const sf::Texture* texture);

    void draw(sf::RenderTarget& target,
              sf::Vector2f origin,
              float cellSize) const override;
};
