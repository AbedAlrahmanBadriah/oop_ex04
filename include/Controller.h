#pragma once

#include "Board.h"
#include "ResourceManager.h"
#include "Types.h"

#include <SFML/Graphics/RenderWindow.hpp>

class Controller
{
public:
    Controller();
    void run();

private:
    void createWindow();
    void handleEvents();
    void render();

    ResourceManager m_resources;
    Board m_board;
    sf::RenderWindow m_window;
    EditorState m_state;
};
