#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include "screens/StartupScreen.h"
#include "screens/MainMenuScreen.h"
#include "screens/CampaignScreen.h"
#include "screens/LevelScreen.h"
#include "engine/LevelManager.h"
#include "engine/ScoreManager.h"
#include "engine/Validator.h"
#include "levels/Level1_1.h"
#include "levels/Level1_2.h"
#include "levels/Level2_1.h"
#include "levels/Level2_2.h"
#include "levels/Level3_1.h"
#include "levels/Level3_2.h"
#include "levels/Level4_1.h"
#include "levels/Level4_2.h"
#include "levels/Level5_1.h"
#include "levels/Level5_2.h"
using namespace std;

const int SCREEN_STARTUP = 0;
const int SCREEN_MENU = 1;
const int SCREEN_CAMPAIGN = 2;
const int SCREEN_LEVEL = 3;

int main()
{
    sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
    unsigned int margin = 96;
    unsigned int winW = desktop.width - 2 * margin;
    unsigned int winH = desktop.height - 2 * margin;

    sf::RenderWindow window(sf::VideoMode(winW, winH), "Vault Heist: The Escape Network", sf::Style::Titlebar | sf::Style::Close);
    window.setPosition(sf::Vector2i(margin, margin));
    window.setFramerateLimit(60);

    StartupScreen startup((float)winW, (float)winH);
    MainMenuScreen menu((float)winW, (float)winH);
    CampaignScreen campaign((float)winW, (float)winH);
    LevelScreen levelScreen((float)winW, (float)winH);

    if (!startup.load() || !menu.load() || !campaign.load() || !levelScreen.load())
    {
        return 1;
    }

    sf::Music gameMusic;
    bool gameMusicLoaded = gameMusic.openFromFile("assets/audio/audio_trimmed.wav");
    if (gameMusicLoaded)
    {
        gameMusic.setLoop(true);
        gameMusic.play();
    }

    sf::Music alarmMusic;
    bool alarmMusicLoaded = alarmMusic.openFromFile("assets/audio/alarm_sound.wav");
    if (alarmMusicLoaded)
    {
        alarmMusic.setLoop(true);
    }
    bool alarmPlaying = false;

    ScoreManager scoreManager;
    scoreManager.loadProgress("campaign_progress.txt");
    campaign.setScoreManager(&scoreManager);

    LevelManager levelManager;
    LevelManager trapLevelManager;
    Level1_1 level11Logic;
    level11Logic.setScoreManager(&scoreManager);
    Level1_2 level12Logic;
    level12Logic.setScoreManager(&scoreManager);
    Level2_1 level21Logic;
    level21Logic.setScoreManager(&scoreManager);
    Level2_2 level22Logic;
    level22Logic.setScoreManager(&scoreManager);
    KruskalGame level31Logic;
    level31Logic.setScoreManager(&scoreManager);
    PrimGame level32Logic;
    level32Logic.setScoreManager(&scoreManager);
    TopoGame level41Logic;
    level41Logic.setScoreManager(&scoreManager);
    BipartiteGame level42Logic;
    level42Logic.setScoreManager(&scoreManager);
    Level5_1 level51Logic;
    level51Logic.setScoreManager(&scoreManager);
    Level5_2 level52Logic;
    level52Logic.setScoreManager(&scoreManager);
    Validator validator;

    int currentScreen = SCREEN_STARTUP;
    int activeLevelIndex = -1;

    // load and start the chosen level by campaign stop index
    auto startLevelByIndex = [&](int selectedIdx)
    {
        if (selectedIdx == 0)
        {
            LevelData* data = levelManager.loadLevel("levels/level_1_1.json");
            string errorReason = "";
            if (data == nullptr)
            {
                levelScreen.showError("Could not load levels/level_1_1.json.");
            }
            else if (!validator.validateLevel(data, errorReason))
            {
                levelScreen.showError(errorReason);
            }
            else
            {
                levelScreen.startLevel(data, &level11Logic);
            }
            activeLevelIndex = 0;
            currentScreen = SCREEN_LEVEL;
        }
        else if (selectedIdx == 1)
        {
            LevelData* data = levelManager.loadLevel("levels/level_1_2.json");
            string errorReason = "";
            if (data == nullptr)
            {
                levelScreen.showError("Could not load levels/level_1_2.json.");
            }
            else if (!validator.validateLevel(data, errorReason))
            {
                levelScreen.showError(errorReason);
            }
            else
            {
                levelScreen.startLevel(data, &level12Logic);
            }
            activeLevelIndex = 1;
            currentScreen = SCREEN_LEVEL;
        }
        else if (selectedIdx == 2)
        {
            LevelData* data = levelManager.loadLevel("levels/level_2_1.json");
            string errorReason = "";
            if (data == nullptr)
            {
                levelScreen.showError("Could not load levels/level_2_1.json.");
            }
            else if (!validator.validateLevel(data, errorReason))
            {
                levelScreen.showError(errorReason);
            }
            else
            {
                levelScreen.startLevel(data, &level21Logic);
            }
            activeLevelIndex = 2;
            currentScreen = SCREEN_LEVEL;
        }
        else if (selectedIdx == 3)
        {
            LevelData* dataA = levelManager.loadLevel("levels/level_2_2.json");
            LevelData* dataB = nullptr;
            string errorReason = "";
            if (dataA == nullptr)
            {
                levelScreen.showError("Could not load levels/level_2_2.json.");
            }
            else
            {
                string trapPath = dataA->getTrapFile();
                if (trapPath == "")
                {
                    trapPath = "levels/level_2_2_trap.json";
                }
                dataB = trapLevelManager.loadLevel(trapPath);
                if (dataB == nullptr)
                {
                    levelScreen.showError("Could not load " + trapPath + ".");
                }
                else if (!validator.validateLevel(dataA, errorReason))
                {
                    levelScreen.showError(errorReason);
                }
                else if (!validator.validateLevel(dataB, errorReason))
                {
                    levelScreen.showError(errorReason);
                }
                else
                {
                    levelScreen.startLevel(dataA, dataB, &level22Logic);
                }
            }
            activeLevelIndex = 3;
            currentScreen = SCREEN_LEVEL;
        }
        else if (selectedIdx == 4 || selectedIdx == 5)
        {
            string path = (selectedIdx == 4) ? "levels/level_3_1.json" : "levels/level_3_2.json";
            LevelData* data = levelManager.loadLevel(path);
            string errorReason = "";
            if (data == nullptr)
            {
                levelScreen.showError("Could not load " + path + ".");
            }
            else if (!validator.validateLevel(data, errorReason))
            {
                levelScreen.showError(errorReason);
            }
            else if (selectedIdx == 4)
            {
                levelScreen.startLevel(data, &level31Logic);
            }
            else
            {
                levelScreen.startLevel(data, &level32Logic);
            }
            activeLevelIndex = selectedIdx;
            currentScreen = SCREEN_LEVEL;
        }
        else if (selectedIdx == 6 || selectedIdx == 7)
        {
            string path = (selectedIdx == 6) ? "levels/level_4_1.json" : "levels/level_4_2.json";
            string defaultTrap = (selectedIdx == 6) ? "levels/level_4_1_trap.json" : "levels/level_4_2_trap.json";
            LevelData* dataA = levelManager.loadLevel(path);
            LevelData* dataB = nullptr;
            string errorReason = "";
            if (dataA == nullptr)
            {
                levelScreen.showError("Could not load " + path + ".");
            }
            else
            {
                string trapPath = dataA->getTrapFile();
                if (trapPath == "")
                {
                    trapPath = defaultTrap;
                }
                dataB = trapLevelManager.loadLevel(trapPath);
                if (dataB == nullptr)
                {
                    levelScreen.showError("Could not load " + trapPath + ".");
                }
                else if (!validator.validateLevel(dataA, errorReason))
                {
                    levelScreen.showError(errorReason);
                }
                else if (!validator.validateLevel(dataB, errorReason))
                {
                    levelScreen.showError(errorReason);
                }
                else if (selectedIdx == 6)
                {
                    levelScreen.startLevel(dataA, dataB, &level41Logic);
                }
                else
                {
                    levelScreen.startLevel(dataA, dataB, &level42Logic);
                }
            }
            activeLevelIndex = selectedIdx;
            currentScreen = SCREEN_LEVEL;
        }
        else if (selectedIdx == 8)
        {
            LevelData* data = levelManager.loadLevel("levels/level_5_1.json");
            string errorReason = "";
            if (data == nullptr)
            {
                levelScreen.showError("Could not load levels/level_5_1.json.");
            }
            else if (!validator.validateLevel(data, errorReason))
            {
                levelScreen.showError(errorReason);
            }
            else
            {
                levelScreen.startLevel(data, &level51Logic);
            }
            activeLevelIndex = 8;
            currentScreen = SCREEN_LEVEL;
        }
        else if (selectedIdx == 9)
        {
            LevelData* data = levelManager.loadLevel("levels/level_5_2.json");
            string errorReason = "";
            if (data == nullptr)
            {
                levelScreen.showError("Could not load levels/level_5_2.json.");
            }
            else if (!validator.validateLevel(data, errorReason))
            {
                levelScreen.showError(errorReason);
            }
            else
            {
                levelScreen.startLevel(data, &level52Logic);
            }
            activeLevelIndex = 9;
            currentScreen = SCREEN_LEVEL;
        }
    };

    // next playable stop index across all 10 campaign levels
    auto getNextLevelIndex = [](int idx) -> int
    {
        if (idx >= 0 && idx < 9) return idx + 1;
        return -1;
    };

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                if (currentScreen == SCREEN_LEVEL && levelScreen.isLevelCompleted() && activeLevelIndex >= 0)
                {
                    scoreManager.markLevelCompleted(activeLevelIndex, levelScreen.getEarnedStars());
                    scoreManager.saveProgress("campaign_progress.txt");
                }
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
            else if (currentScreen == SCREEN_CAMPAIGN)
            {
                campaign.handleEvent(event, window);
            }
            else if (currentScreen == SCREEN_LEVEL)
            {
                levelScreen.handleEvent(event, window);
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
                menu.resetResult();
                campaign.resetAction();
                campaign.focusActiveStop();
                currentScreen = SCREEN_CAMPAIGN;
            }
            else if (menu.getResult() == MENU_EXIT)
            {
                window.close();
            }
        }
        else if (currentScreen == SCREEN_CAMPAIGN)
        {
            campaign.update();
            int campAction = campaign.getAction();
            if (campAction == CAMPAIGN_ACTION_BACK)
            {
                campaign.resetAction();
                menu.resetResult();
                currentScreen = SCREEN_MENU;
            }
            else if (campAction == CAMPAIGN_ACTION_PLAY_LEVEL)
            {
                int selectedIdx = campaign.getSelectedLevelIndex();
                campaign.resetAction();
                startLevelByIndex(selectedIdx);
            }
        }
        else if (currentScreen == SCREEN_LEVEL)
        {
            levelScreen.update();
            int lvlAction = levelScreen.getAction();
            if (lvlAction == LEVEL_ACTION_BACK)
            {
                if (levelScreen.isLevelCompleted() && activeLevelIndex >= 0)
                {
                    scoreManager.markLevelCompleted(activeLevelIndex, levelScreen.getEarnedStars());
                    scoreManager.saveProgress("campaign_progress.txt");
                }
                activeLevelIndex = -1;
                levelScreen.resetAction();
                campaign.focusActiveStop();
                currentScreen = SCREEN_CAMPAIGN;
            }
            else if (lvlAction == LEVEL_ACTION_NEXT)
            {
                int earnedStars = levelScreen.getEarnedStars();
                bool completed = levelScreen.isLevelCompleted();
                int nextIdx = getNextLevelIndex(activeLevelIndex);
                if (completed && activeLevelIndex >= 0)
                {
                    scoreManager.markLevelCompleted(activeLevelIndex, earnedStars);
                    scoreManager.saveProgress("campaign_progress.txt");
                }
                levelScreen.resetAction();
                if (completed && earnedStars >= 1 && nextIdx >= 0)
                {
                    startLevelByIndex(nextIdx);
                }
                else
                {
                    activeLevelIndex = -1;
                    campaign.focusActiveStop();
                    currentScreen = SCREEN_CAMPAIGN;
                }
            }
        }

        bool showFailure = (currentScreen == SCREEN_LEVEL && levelScreen.isFailureScreenShown());
        if (showFailure && !alarmPlaying)
        {
            if (gameMusicLoaded)
            {
                gameMusic.pause();
            }
            if (alarmMusicLoaded)
            {
                alarmMusic.play();
            }
            alarmPlaying = true;
        }
        else if (!showFailure && alarmPlaying)
        {
            if (alarmMusicLoaded)
            {
                alarmMusic.stop();
            }
            if (gameMusicLoaded)
            {
                gameMusic.play();
            }
            alarmPlaying = false;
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
        else if (currentScreen == SCREEN_CAMPAIGN)
        {
            campaign.draw(window);
        }
        else if (currentScreen == SCREEN_LEVEL)
        {
            levelScreen.draw(window);
        }
        window.display();
    }
    return 0;
}
