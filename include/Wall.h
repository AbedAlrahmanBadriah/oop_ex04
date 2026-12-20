#pragma once

#include "GameObject.h"

class Wall final : public GameObject
{
public:
    Wall(GridPos pos, const sf::Texture* texture);
};
