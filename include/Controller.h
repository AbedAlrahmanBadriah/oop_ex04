#pragma once

#include "Board.h"
#include "ResourceManager.h"
#include "Toolbar.h"
#include "Types.h"

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>

#include <cstddef>
#include <memory>

class Controller
{
public:
    Controller();

    bool init();
    void run();

private:
    bool initBoard();
    bool promptDimensions(std::size_t& outRows, std::size_t& outCols) const;
    bool promptSingleDimension(const char* label, std::size_t& outValue) const;
    void createWindow();
    void processPendingActions();
    void render();

    void handle(const sf::Event::Closed& event);
    void handle(const sf::Event::MouseMoved& event);
    void handle(const sf::Event::MouseLeft& event);
    void handle(const sf::Event::MouseButtonPressed& event);

    template <typename T>
    void handle(const T&)
    {
    }

    ResourceManager m_resources;
    Board m_board;
    std::unique_ptr<Toolbar> m_toolbar;
    sf::RenderWindow m_window;
    EditorState m_state;
};
