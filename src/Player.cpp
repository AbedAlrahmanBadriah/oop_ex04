#include "Player.h"

Player::Player(GridPos pos, const sf::Texture* texture)
    : GameObject(ObjectType::Player, pos, texture)
{
}
