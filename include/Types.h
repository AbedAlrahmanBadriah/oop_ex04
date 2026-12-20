#pragma once

#include <cstddef>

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
    std::size_t row = 0;
    std::size_t col = 0;

    bool operator==(const GridPos& other) const
    {
        return row == other.row && col == other.col;
    }

    bool operator!=(const GridPos& other) const
    {
        return !(*this == other);
    }
};

struct EditorState
{
    ToolMode mode = ToolMode::Place;
    ObjectType selectedObject = ObjectType::Wall;
    bool requestSave = false;
    bool requestClear = false;
};

const std::size_t OBJECT_TYPE_COUNT = static_cast<std::size_t>(ObjectType::Count);
const std::size_t TOOLBAR_BUTTON_COUNT = OBJECT_TYPE_COUNT + 3; // 7 objects + Erase + Blank Page + Save
const char EMPTY_CELL_SYMBOL = ' ';
const char BOARD_FILENAME[] = "Board.txt";

const unsigned int DEFAULT_WINDOW_WIDTH = 1000;
const unsigned int DEFAULT_WINDOW_HEIGHT = 650;
const unsigned int MIN_WINDOW_WIDTH = 960; // Fits all 10 toolbar buttons on small boards
const unsigned int MAX_CANVAS_WIDTH = 1280;
const unsigned int MAX_CANVAS_HEIGHT = 720;
const float TOOLBAR_HEIGHT = 82.0f;
const float MIN_CELL_SIZE = 16.0f;
const float MAX_CELL_SIZE = 64.0f;
const std::size_t MAX_BOARD_SIZE = 100;

char objectToSymbol(ObjectType type);
bool symbolToObject(char symbol, ObjectType& outType);
