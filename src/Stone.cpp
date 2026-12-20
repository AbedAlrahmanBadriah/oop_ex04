#include "Stone.h"

Stone::Stone(GridPos pos, const sf::Texture* texture)
    : GameObject(ObjectType::Stone, pos, texture)
{
}

void Stone::draw(sf::RenderTarget& target,
                 sf::Vector2f origin,
                 float cellSize) const
{
    drawSprite(target, origin, cellSize);
}
