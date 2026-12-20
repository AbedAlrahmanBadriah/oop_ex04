#include "Gift.h"

Gift::Gift(GridPos pos, const sf::Texture* texture)
    : GameObject(ObjectType::Gift, pos, texture)
{
}

void Gift::draw(sf::RenderTarget& target,
                sf::Vector2f origin,
                float cellSize) const
{
    drawSprite(target, origin, cellSize);
}
