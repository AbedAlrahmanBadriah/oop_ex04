#pragma once

#include "GameObject.h"

class Gift final : public GameObject
{
public:
    Gift(GridPos pos, const sf::Texture* texture);
};
