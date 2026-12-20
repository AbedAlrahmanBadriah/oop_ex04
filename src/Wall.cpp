#include "Wall.h"

Wall::Wall(GridPos pos, const sf::Texture* texture)
    : GameObject(ObjectType::Wall, pos, texture)
{
}
