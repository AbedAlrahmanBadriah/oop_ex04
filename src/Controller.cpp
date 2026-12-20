#include "Controller.h"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Window/Mouse.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/WindowEnums.hpp>

namespace
{
    const std::size_t INITIAL_PREVIEW_ROWS = 10;
    const std::size_t INITIAL_PREVIEW_COLS = 15;
}

Controller::Controller()
    : m_board(INITIAL_PREVIEW_ROWS, INITIAL_PREVIEW_COLS)
{
}

bool Controller::init()
{
    if (!m_resources.load())
    {
        return false;
    }

    m_toolbar = std::make_unique<Toolbar>(m_resources);
    createWindow();
    return true;
}

void Controller::createWindow()
{
    const sf::Vector2u windowSize = m_board.computeRecommendedWindowSize();
    m_window.create(
        sf::VideoMode(windowSize),
        "Level Editor",
        sf::Style::Titlebar | sf::Style::Close);
    m_board.updateLayout(windowSize.x, windowSize.y);
    m_toolbar->layout(windowSize.x);
}

void Controller::run()
{
    render();
    while (m_window.isOpen())
    {
        if (const auto event = m_window.waitEvent())
        {
            event->visit([this](const auto& ev) { handle(ev); });
        }

        if (m_window.isOpen())
        {
            render();
        }
    }
}

void Controller::handle(const sf::Event::Closed& event)
{
    (void)event;
    m_window.close();
}

void Controller::handle(const sf::Event::MouseMoved& event)
{
    const sf::Vector2f pos = m_window.mapPixelToCoords(event.position);
    m_toolbar->handleHover(pos);
    m_board.handleHover(pos);
}

void Controller::handle(const sf::Event::MouseLeft& event)
{
    (void)event;
    m_toolbar->handleHover({-1.0f, -1.0f});
    m_board.clearHover();
}

void Controller::handle(const sf::Event::MouseButtonPressed& event)
{
    if (event.button != sf::Mouse::Button::Left)
    {
        return;
    }

    const sf::Vector2f pos = m_window.mapPixelToCoords(event.position);
    if (m_toolbar->handleClick(pos, m_state))
    {
        return;
    }

    m_board.handleClick(pos, m_state, m_resources);
}

void Controller::render()
{
    m_window.clear(sf::Color(30, 32, 40));
    m_toolbar->draw(m_window, m_resources.getFont(), m_state);
    m_board.draw(m_window, m_state, m_resources);
    m_window.display();
}
