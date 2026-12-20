#include "Player.h"

Player::Player(GridPos pos, const sf::Texture* texture)
    : GameObject(ObjectType::Player, pos, texture)
{
}

void Player::draw(sf::RenderTarget& target,
                  sf::Vector2f origin,
                  float cellSize) const
{
    drawSprite(target, origin, cellSize);
}
