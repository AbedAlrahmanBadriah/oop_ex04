#pragma once

#include "Types.h"

#include <SFML/Graphics/RenderWindow.hpp>

class Controller
{
public:
    Controller();
    void run();

private:
    void createWindow(unsigned int width, unsigned int height);
    void handleEvents();
    void render();

    sf::RenderWindow m_window;
    EditorState m_state;
};
