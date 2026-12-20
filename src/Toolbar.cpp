#include "Toolbar.h"

#include "ClearButton.h"
#include "EraseButton.h"
#include "ObjectButton.h"
#include "ResourceManager.h"
#include "SaveButton.h"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

#include <cmath>

Toolbar::Toolbar(const ResourceManager& resources)
{
    m_buttons.push_back(std::make_unique<ObjectButton>(
        ObjectType::Player, "Player", resources.getTexture(ObjectType::Player), sf::Color(245, 204, 72)));
    m_buttons.push_back(std::make_unique<ObjectButton>(
        ObjectType::Monster, "Monster", resources.getTexture(ObjectType::Monster), sf::Color(236, 78, 102)));
    m_buttons.push_back(std::make_unique<ObjectButton>(
        ObjectType::Diamond, "Diamond", resources.getTexture(ObjectType::Diamond), sf::Color(88, 212, 255)));
    m_buttons.push_back(std::make_unique<ObjectButton>(
        ObjectType::Wall, "Wall", resources.getTexture(ObjectType::Wall), sf::Color(204, 104, 74)));
    m_buttons.push_back(std::make_unique<ObjectButton>(
        ObjectType::Stone, "Stone", resources.getTexture(ObjectType::Stone), sf::Color(178, 184, 194)));
    m_buttons.push_back(std::make_unique<ObjectButton>(
        ObjectType::Gift, "Gift", resources.getTexture(ObjectType::Gift), sf::Color(88, 204, 128)));
    m_buttons.push_back(std::make_unique<ObjectButton>(
        ObjectType::Empty, "Empty", resources.getTexture(ObjectType::Empty), sf::Color(166, 174, 192)));

    m_buttons.push_back(std::make_unique<EraseButton>());
    m_buttons.push_back(std::make_unique<ClearButton>());
    m_buttons.push_back(std::make_unique<SaveButton>());
}

void Toolbar::layout(unsigned int windowWidth)
{
    m_width = static_cast<float>(windowWidth);

    const float sidePadding = 12.0f;
    const float gap = 8.0f;
    const float groupGap = 18.0f;
    const float topPadding = 8.0f;
    const float buttonHeight = TOOLBAR_HEIGHT - (2.0f * topPadding);

    const std::size_t count = m_buttons.size();
    const float totalGaps = (static_cast<float>(count - 1) * gap) + groupGap;
    const float usableWidth = m_width - (2.0f * sidePadding) - totalGaps;
    const float buttonWidth = std::floor(usableWidth / static_cast<float>(count));

    float currentX = sidePadding;
    for (std::size_t i = 0; i < count; ++i)
    {
        if (i == OBJECT_TYPE_COUNT)
        {
            currentX += groupGap;
        }
        m_buttons[i]->setBounds(sf::FloatRect({currentX, topPadding}, {buttonWidth, buttonHeight}));
        currentX += buttonWidth + gap;
    }
}

bool Toolbar::handleClick(sf::Vector2f point, EditorState& state) const
{
    for (std::size_t i = 0; i < m_buttons.size(); ++i)
    {
        if (m_buttons[i]->contains(point))
        {
            m_buttons[i]->onClick(state);
            return true;
        }
    }
    return false;
}

void Toolbar::handleHover(sf::Vector2f point)
{
    for (std::size_t i = 0; i < m_buttons.size(); ++i)
    {
        m_buttons[i]->setHovered(m_buttons[i]->contains(point));
    }
}

void Toolbar::draw(sf::RenderTarget& target,
                   const sf::Font& font,
                   const EditorState& state) const
{
    sf::RectangleShape background({m_width, TOOLBAR_HEIGHT});
    background.setPosition({0.0f, 0.0f});
    background.setFillColor(sf::Color(24, 27, 34));
    target.draw(background);

    sf::RectangleShape divider({m_width, 2.0f});
    divider.setPosition({0.0f, TOOLBAR_HEIGHT - 2.0f});
    divider.setFillColor(sf::Color(62, 68, 84));
    target.draw(divider);

    for (std::size_t i = 0; i < m_buttons.size(); ++i)
    {
        m_buttons[i]->draw(target, font, state);
    }
}
