#include "Types.h"

char objectToSymbol(ObjectType type)
{
    switch (type)
    {
    case ObjectType::Player:  return '/';
    case ObjectType::Monster: return '!';
    case ObjectType::Diamond: return 'D';
    case ObjectType::Wall:    return '#';
    case ObjectType::Stone:   return '@';
    case ObjectType::Gift:    return '+';
    case ObjectType::Empty:   return EMPTY_CELL_SYMBOL;
    case ObjectType::Count:   return EMPTY_CELL_SYMBOL;
    }
    return EMPTY_CELL_SYMBOL;
}

bool symbolToObject(char symbol, ObjectType& outType)
{
    switch (symbol)
    {
    case '/': outType = ObjectType::Player;  return true;
    case '!': outType = ObjectType::Monster; return true;
    case 'D': outType = ObjectType::Diamond; return true;
    case '#': outType = ObjectType::Wall;    return true;
    case '@': outType = ObjectType::Stone;   return true;
    case '+': outType = ObjectType::Gift;    return true;
    case ' ': outType = ObjectType::Empty;   return true;
    default:  return false;
    }
}
