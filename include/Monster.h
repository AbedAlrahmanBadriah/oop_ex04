#pragma once

#include "GameObject.h"

class Monster final : public GameObject
{
public:
    Monster(GridPos pos, const sf::Texture* texture);
};
