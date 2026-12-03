#include <SFML/Graphics.hpp>
#include <iostream>
#include "StartupScreen.h"
#include "MainMenuScreen.h"
using namespace std;

const int SCREEN_STARTUP = 0;
const int SCREEN_MENU = 1;
const int SCREEN_CAMPAIGN = 2;

int main()
{
    // window fills the desktop minus roughly an inch of margin on every side
    sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
    unsigned int margin = 96;
    unsigned int winW = desktop.width - 2 * margin;
    unsigned int winH = desktop.height - 2 * margin;

    sf::RenderWindow window(sf::VideoMode(winW, winH), "Vault Heist: The Escape Network", sf::Style::Titlebar | sf::Style::Close);
    window.setPosition(sf::Vector2i(margin, margin));
    window.setFramerateLimit(60);

    StartupScreen startup((float)winW, (float)winH);
    MainMenuScreen menu((float)winW, (float)winH);
    if (!startup.load() || !menu.load())
    {
        return 1;
    }

    int currentScreen = SCREEN_STARTUP;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            if (currentScreen == SCREEN_STARTUP)
            {
                startup.handleEvent(event, window);
            }
            else if (currentScreen == SCREEN_MENU)
            {
                menu.handleEvent(event, window);
            }
        }

        if (currentScreen == SCREEN_STARTUP)
        {
            startup.update();
            if (startup.isStartPressed())
            {
                currentScreen = SCREEN_MENU;
            }
        }
        else if (currentScreen == SCREEN_MENU)
        {
            menu.update();
            if (menu.getResult() == MENU_START_CAMPAIGN)
            {
                cout << "Start Campaign - switch to the campaign map here" << endl;
                currentScreen = SCREEN_CAMPAIGN;
            }
            else if (menu.getResult() == MENU_EXIT)
            {
                window.close();
            }
        }

        window.clear();
        if (currentScreen == SCREEN_STARTUP)
        {
            startup.draw(window);
        }
        else if (currentScreen == SCREEN_MENU)
        {
            menu.draw(window);
        }
        window.display();
    }
    return 0;
}
