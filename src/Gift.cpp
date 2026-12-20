#include "Gift.h"

Gift::Gift(GridPos pos, const sf::Texture* texture)
    : GameObject(ObjectType::Gift, pos, texture)
{
}
