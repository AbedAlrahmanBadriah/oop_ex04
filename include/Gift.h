#pragma once

#include "GameObject.h"

class Gift : public GameObject
{
public:
    Gift(GridPos pos, const sf::Texture* texture);

    void draw(sf::RenderTarget& target,
              sf::Vector2f origin,
              float cellSize) const override;
};
