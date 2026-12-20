#include "Diamond.h"

Diamond::Diamond(GridPos pos, const sf::Texture* texture)
    : GameObject(ObjectType::Diamond, pos, texture)
{
}

void Diamond::draw(sf::RenderTarget& target,
                   sf::Vector2f origin,
                   float cellSize) const
{
    drawSprite(target, origin, cellSize);
}
