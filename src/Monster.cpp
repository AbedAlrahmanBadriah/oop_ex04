#include "Monster.h"

Monster::Monster(GridPos pos, const sf::Texture* texture)
    : GameObject(ObjectType::Monster, pos, texture)
{
}
