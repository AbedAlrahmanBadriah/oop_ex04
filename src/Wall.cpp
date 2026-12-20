#include "Wall.h"

Wall::Wall(GridPos pos, const sf::Texture* texture)
    : GameObject(ObjectType::Wall, pos, texture)
{
}

void Wall::draw(sf::RenderTarget& target,
                sf::Vector2f origin,
                float cellSize) const
{
    drawSprite(target, origin, cellSize);
}
