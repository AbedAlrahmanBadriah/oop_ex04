#include "Monster.h"

Monster::Monster(GridPos pos, const sf::Texture* texture)
    : GameObject(ObjectType::Monster, pos, texture)
{
}

void Monster::draw(sf::RenderTarget& target,
                   sf::Vector2f origin,
                   float cellSize) const
{
    drawSprite(target, origin, cellSize);
}
