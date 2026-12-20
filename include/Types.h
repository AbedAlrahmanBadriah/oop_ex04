#pragma once

#include <cstddef>
#include <optional>

enum class ObjectType : std::size_t
{
    Player = 0,
    Monster,
    Diamond,
    Wall,
    Stone,
    Gift,
    Empty,
    Count
};

enum class ToolMode
{
    Place,
    Erase
};

struct GridPos
{
    std::size_t row{};
    std::size_t col{};

    bool operator==(const GridPos&) const = default;
};

struct EditorState
{
    ToolMode mode = ToolMode::Place;
    ObjectType selectedObject = ObjectType::Wall;
    bool requestSave = false;
    bool requestClear = false;
};

constexpr std::size_t OBJECT_TYPE_COUNT = static_cast<std::size_t>(ObjectType::Count);
constexpr std::size_t TOOLBAR_BUTTON_COUNT = OBJECT_TYPE_COUNT + 3; // 7 objects + Erase + Blank Page + Save
constexpr char EMPTY_CELL_SYMBOL = ' ';
constexpr char BOARD_FILENAME[] = "Board.txt";

constexpr unsigned int DEFAULT_WINDOW_WIDTH = 1000;
constexpr unsigned int DEFAULT_WINDOW_HEIGHT = 650;
constexpr unsigned int MIN_WINDOW_WIDTH = 960; // Fits all 10 toolbar buttons on small boards
constexpr unsigned int MAX_CANVAS_WIDTH = 1280;
constexpr unsigned int MAX_CANVAS_HEIGHT = 720;
constexpr float TOOLBAR_HEIGHT = 76.0f;
constexpr float MIN_CELL_SIZE = 16.0f;
constexpr float MAX_CELL_SIZE = 64.0f;

constexpr char objectToSymbol(ObjectType type) noexcept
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

constexpr std::optional<ObjectType> symbolToObject(char symbol) noexcept
{
    switch (symbol)
    {
    case '/': return ObjectType::Player;
    case '!': return ObjectType::Monster;
    case 'D': return ObjectType::Diamond;
    case '#': return ObjectType::Wall;
    case '@': return ObjectType::Stone;
    case '+': return ObjectType::Gift;
    case ' ': return ObjectType::Empty;
    default:  return std::nullopt;
    }
}
