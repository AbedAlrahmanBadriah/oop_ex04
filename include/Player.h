#pragma once

#include "GameObject.h"

class Player final : public GameObject
{
public:
    Player(GridPos pos, const sf::Texture* texture);
};
