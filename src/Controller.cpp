#include "Controller.h"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/WindowEnums.hpp>

namespace
{
    constexpr std::size_t INITIAL_PREVIEW_ROWS = 10;
    constexpr std::size_t INITIAL_PREVIEW_COLS = 15;
}

Controller::Controller()
    : m_board(INITIAL_PREVIEW_ROWS, INITIAL_PREVIEW_COLS)
{
    createWindow();
}

void Controller::createWindow()
{
    const sf::Vector2u windowSize = m_board.computeRecommendedWindowSize();
    m_window.create(
        sf::VideoMode(windowSize),
        "Level Editor",
        sf::Style::Titlebar | sf::Style::Close);
    m_window.setFramerateLimit(60);
    m_board.updateLayout(windowSize.x, windowSize.y);
}

void Controller::run()
{
    while (m_window.isOpen())
    {
        handleEvents();
        render();
    }
}

void Controller::handleEvents()
{
    while (const auto event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            m_window.close();
        }
    }
}

void Controller::render()
{
    m_window.clear(sf::Color(30, 32, 40));
    m_board.draw(m_window);
    m_window.display();
}
