#include "UI.h"

void UI::draw(sf::RenderWindow& window)
{
    window.draw(m_Player1LifeText);
    window.draw(m_Player2LifeText);
}