#pragma once

#include "GameObject.h"

class Diamond final : public GameObject
{
public:
    Diamond(GridPos pos, const sf::Texture* texture);
};
