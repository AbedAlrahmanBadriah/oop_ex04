#include "Controller.h"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/WindowEnums.hpp>

Controller::Controller()
{
    createWindow(DEFAULT_WINDOW_WIDTH, DEFAULT_WINDOW_HEIGHT);
}

void Controller::createWindow(unsigned int width, unsigned int height)
{
    m_window.create(
        sf::VideoMode({width, height}),
        "Level Editor",
        sf::Style::Titlebar | sf::Style::Close);
    m_window.setFramerateLimit(60);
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
    m_window.display();
}
