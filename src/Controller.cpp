#include "Controller.h"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Window/Mouse.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/WindowEnums.hpp>

#include <fstream>
#include <iostream>
#include <limits>
#include <string>

Controller::Controller()
    : m_board(0, 0)
{
}

bool Controller::init()
{
    if (!m_resources.load())
    {
        return false;
    }

    m_toolbar = std::make_unique<Toolbar>(m_resources);

    if (!initBoard())
    {
        return false;
    }

    createWindow();
    return true;
}

bool Controller::initBoard()
{
    std::ifstream existing(BOARD_FILENAME);
    if (existing.is_open())
    {
        existing.close();
        if (m_board.loadFromFile(BOARD_FILENAME, m_resources))
        {
            return true;
        }
        std::cerr << "Falling back to manual board size input.\n";
    }

    std::size_t rows = 0;
    std::size_t cols = 0;
    if (!promptDimensions(rows, cols))
    {
        return false;
    }

    m_board.reset(rows, cols);
    return true;
}

bool Controller::promptDimensions(std::size_t& outRows, std::size_t& outCols) const
{
    if (!promptSingleDimension("rows (height)", outRows))
    {
        return false;
    }
    return promptSingleDimension("cols (width)", outCols);
}

bool Controller::promptSingleDimension(const char* label, std::size_t& outValue) const
{
    while (true)
    {
        std::cout << "Enter number of " << label << " (1-" << MAX_BOARD_SIZE << "): ";

        long long value = 0;
        if (!(std::cin >> value))
        {
            if (std::cin.eof())
            {
                std::cerr << "\nError: unexpected end of input.\n";
                return false;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a whole number between 1 and "
                      << MAX_BOARD_SIZE << ".\n";
            continue;
        }

        // Reject trailing junk on the same line (e.g., "10abc").
        std::string extra;
        std::getline(std::cin, extra);
        bool hasExtra = false;
        for (std::size_t i = 0; i < extra.size(); ++i)
        {
            if (extra[i] != ' ' && extra[i] != '\t' && extra[i] != '\r')
            {
                hasExtra = true;
                break;
            }
        }

        if (hasExtra || value < 1 || value > static_cast<long long>(MAX_BOARD_SIZE))
        {
            std::cout << "Invalid input. Please enter a whole number between 1 and "
                      << MAX_BOARD_SIZE << ".\n";
            continue;
        }

        outValue = static_cast<std::size_t>(value);
        return true;
    }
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

        processPendingActions();

        if (m_window.isOpen())
        {
            render();
        }
    }
}

void Controller::processPendingActions()
{
    if (m_state.requestSave)
    {
        m_state.requestSave = false;
        if (m_board.saveToFile(BOARD_FILENAME))
        {
            std::cout << "Saved board to " << BOARD_FILENAME << ".\n";
        }
    }

    if (m_state.requestClear)
    {
        m_state.requestClear = false;
        m_window.close();

        std::size_t rows = 0;
        std::size_t cols = 0;
        if (!promptDimensions(rows, cols))
        {
            return;
        }

        m_board.reset(rows, cols);
        m_toolbar->handleHover({-1.0f, -1.0f});
        createWindow();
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
