#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "engine/LevelManager.h"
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
#include "ui/GraphRenderer.h"
#include "ui/RepresentationViewer.h"
#include "ui/QuestionBox.h"
#include "ui/ResultView.h"
using namespace std;

const int LEVEL_ACTION_NONE = 0;
const int LEVEL_ACTION_BACK = 1;
const int LEVEL_ACTION_NEXT = 2;

// Bottom control buttons
const int CTRL_RUN = 0;
const int CTRL_STEP = 1;
const int CTRL_RESTART = 2;
const int CTRL_BACK = 3;

class LevelScreen
{
private:
    float windowW;
    float windowH;

    sf::Font font;
    sf::Texture* bgTextures;
    bool* bgTextureLoaded;
    int bgTextureCount;
    int currentBgIndex;
    sf::Sprite bgSprite;
    bool bgLoaded;

    sf::RectangleShape* controlButtons;
    sf::Text* controlTexts;
    string* controlLabels;
    bool* controlEnabled;
    int controlCount;
    int hoveredControl;

    GraphRenderer graphRenderer;
    RepresentationViewer repViewer;
    QuestionBox questionBox;
    ResultView resultView;

    LevelData* levelData;
    LevelData* levelDataTrap;
    Level1_1* logic;
    Level1_2* logic12;
    Level2_1* logic21;
    Level2_2* logic22;
    KruskalGame* logic31;
    PrimGame* logic32;
    TopoGame* logic41;
    BipartiteGame* logic42;
    Level5_1* logic51;
    Level5_2* logic52;
    Graph* lastRenderedGraph22;
    const Graph* lastRenderedGraph41;
    const Graph* lastRenderedGraph42;
    int currentLevelKind;

    // Layout boxes
    float topBarX, topBarY, topBarW, topBarH;
    float phaseBarX, phaseBarY, phaseBarW, phaseBarH;
    float statePanelX, statePanelY, statePanelW, statePanelH;
    float rightFullX, rightFullY, rightFullW, rightFullH;
    float botBarX, botBarY, botBarW, botBarH;

    // Level 1.2 state panel controls
    sf::RectangleShape submitButton12;
    sf::Text submitButtonText12;
    bool submitHovered12;

    sf::RectangleShape yesButton12;
    sf::Text yesButtonText12;
    bool yesHovered12;

    sf::RectangleShape noButton12;
    sf::Text noButtonText12;
    bool noHovered12;

    int feedbackState12;
    string feedbackMessage12;

    // Level 2.2 decision buttons (RELAX / SKIP and YES / NO)
    sf::RectangleShape relaxButton22;
    sf::Text relaxButtonText22;
    bool relaxHovered22;

    sf::RectangleShape skipButton22;
    sf::Text skipButtonText22;
    bool skipHovered22;

    sf::RectangleShape yesButton22;
    sf::Text yesButtonText22;
    bool yesHovered22;

    sf::RectangleShape noButton22;
    sf::Text noButtonText22;
    bool noHovered22;

    // Level 5.1 SUBMIT button
    sf::RectangleShape submitButton51;
    sf::Text submitButtonText51;
    bool submitHovered51;

    // Level 5.2 buttons (PUSH FLOW, CLEAR PATH, SUBMIT)
    sf::RectangleShape pushButton52;
    sf::Text pushButtonText52;
    bool pushHovered52;

    sf::RectangleShape clearButton52;
    sf::Text clearButtonText52;
    bool clearHovered52;

    sf::RectangleShape submitButton52;
    sf::Text submitButtonText52;
    bool submitHovered52;

    int feedbackState2;

    // Act 3 & 4 decision buttons
    sf::RectangleShape acceptButton31;
    sf::Text acceptButtonText31;
    bool acceptHovered31;

    sf::RectangleShape rejectButton31;
    sf::Text rejectButtonText31;
    bool rejectHovered31;

    sf::RectangleShape impossibleButton41;
    sf::Text impossibleButtonText41;
    bool impossibleHovered41;

    sf::RectangleShape submitButton42;
    sf::Text submitButtonText42;
    bool submitHovered42;

    sf::RectangleShape notBipButton42;
    sf::Text notBipButtonText42;
    bool notBipHovered42;

    int feedbackState34;

    int action;
    bool hasError;
    string errorMessage;
    bool resultPopulated;
    bool completedThisSession;
    int bestStarsEarned;

    // Instruction popup shown every time a level opens
    bool showInstructions;
    bool instructionBtnHovered;
    sf::RectangleShape instructionOkButton;
    sf::Text instructionOkText;

    void initializeEmpty();
    void clearDynamicMemory();
    void allocateDynamicMemory();
    void copyFrom(const LevelScreen& other);
    void selectBackgroundForAct(int act);
    void fitBackground();
    void setupLayout();
    void updateControlButtons12();
    void updateControlButtons21();
    void updateControlButtons22();
    void updateControlButtons31();
    void updateControlButtons32();
    void updateControlButtons41();
    void updateControlButtons42();
    void updateControlButtons51();
    void updateControlButtons52();
    void centerText(sf::Text& text, float x, float y) const;
    void drawFittedText(sf::RenderWindow& window, string text, float cx, float cy, float maxW, unsigned int baseSize, sf::Color color) const;
    void drawWrappedText(sf::RenderWindow& window, string text, float x, float y, float maxW, unsigned int charSize, sf::Color color, float& outBottomY) const;
    void syncVisuals();
    void syncVisuals12();
    void syncVisuals21();
    void syncVisuals22();
    void syncVisuals31();
    void syncVisuals32();
    void syncVisuals41();
    void syncVisuals42();
    void syncVisuals51();
    void syncVisuals52();
    void drawTopBar(sf::RenderWindow& window) const;
    void drawPhaseBanner12(sf::RenderWindow& window) const;
    void drawPhaseBanner21(sf::RenderWindow& window) const;
    void drawPhaseBanner22(sf::RenderWindow& window) const;
    void drawPhaseBanner31(sf::RenderWindow& window) const;
    void drawPhaseBanner32(sf::RenderWindow& window) const;
    void drawPhaseBanner41(sf::RenderWindow& window) const;
    void drawPhaseBanner42(sf::RenderWindow& window) const;
    void drawPhaseBanner51(sf::RenderWindow& window) const;
    void drawPhaseBanner52(sf::RenderWindow& window) const;
    void drawStatePanel12(sf::RenderWindow& window) const;
    void drawStatePanel21(sf::RenderWindow& window) const;
    void drawStatePanel22(sf::RenderWindow& window) const;
    void drawStatePanel31(sf::RenderWindow& window) const;
    void drawStatePanel32(sf::RenderWindow& window) const;
    void drawStatePanel41(sf::RenderWindow& window) const;
    void drawStatePanel42(sf::RenderWindow& window) const;
    void drawStatePanel51(sf::RenderWindow& window) const;
    void drawStatePanel52(sf::RenderWindow& window) const;
    void drawBottomBar(sf::RenderWindow& window) const;
    void drawErrorOverlay(sf::RenderWindow& window) const;
    void drawInstructionPopup(sf::RenderWindow& window) const;

public:
    LevelScreen(float width, float height)
    {
        initializeEmpty();
        windowW = width;
        windowH = height;
        allocateDynamicMemory();
    }

    LevelScreen(const LevelScreen& other)
    {
        initializeEmpty();
        copyFrom(other);
    }

    LevelScreen& operator=(const LevelScreen& other);
    ~LevelScreen();

    bool load();
    void startLevel(LevelData* newData, Level1_1* newLogic);
    void startLevel(LevelData* newData, Level1_2* newLogic);
    void startLevel(LevelData* newData, Level2_1* newLogic);
    void startLevel(LevelData* newDataRoundA, LevelData* newDataRoundB, Level2_2* newLogic);
    void startLevel(LevelData* newData, KruskalGame* newLogic);
    void startLevel(LevelData* newData, PrimGame* newLogic);
    void startLevel(LevelData* newDataRoundA, LevelData* newDataRoundB, TopoGame* newLogic);
    void startLevel(LevelData* newDataRoundA, LevelData* newDataRoundB, BipartiteGame* newLogic);
    void startLevel(LevelData* newData, Level5_1* newLogic);
    void startLevel(LevelData* newData, Level5_2* newLogic);
    void showError(string newErrorMessage);

    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void update();
    void draw(sf::RenderWindow& window) const;

    int getAction() const;
    void resetAction();
    bool isLevelCompleted() const;
    int getEarnedStars() const;
    bool isFailureScreenShown() const;
};
