#pragma once

#include "GameObject.h"

class Stone final : public GameObject
{
public:
    Stone(GridPos pos, const sf::Texture* texture);
};
