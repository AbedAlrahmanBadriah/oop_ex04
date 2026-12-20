#include "Stone.h"

Stone::Stone(GridPos pos, const sf::Texture* texture)
    : GameObject(ObjectType::Stone, pos, texture)
{
}
