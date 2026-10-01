#pragma once

#include <SFML/Graphics.hpp>
#include "Player.h"
#include "UI.h"

class Game

{
private:
    sf::RenderWindow m_Window;

    Player m_Player1;
    Player m_Player2;

    UI m_UI;

    void processEvents();
    void update();
    void render();

public:
    Game();
    void run();
};