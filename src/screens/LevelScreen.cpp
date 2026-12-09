#include "screens/LevelScreen.h"
#include "engine/Validator.h"
#include "core/MinHeap.h"
#include <iostream>
using namespace std;

void LevelScreen::initializeEmpty()
{
    windowW = 1280.0f;
    windowH = 720.0f;
    bgTextures = nullptr;
    bgTextureLoaded = nullptr;
    bgTextureCount = 0;
    currentBgIndex = 0;
    bgLoaded = false;
    controlButtons = nullptr;
    controlTexts = nullptr;
    controlLabels = nullptr;
    controlEnabled = nullptr;
    controlCount = 0;
    hoveredControl = -1;
    levelData = nullptr;
    levelDataTrap = nullptr;
    logic = nullptr;
    logic12 = nullptr;
    logic21 = nullptr;
    logic22 = nullptr;
    logic31 = nullptr;
    logic32 = nullptr;
    logic41 = nullptr;
    logic42 = nullptr;
    logic51 = nullptr;
    logic52 = nullptr;
    lastRenderedGraph22 = nullptr;
    lastRenderedGraph41 = nullptr;
    lastRenderedGraph42 = nullptr;
    currentLevelKind = LEVEL_QUIZ;
    topBarX = 0.0f;
    topBarY = 0.0f;
    topBarW = 0.0f;
    topBarH = 0.0f;
    phaseBarX = 0.0f;
    phaseBarY = 0.0f;
    phaseBarW = 0.0f;
    phaseBarH = 0.0f;
    statePanelX = 0.0f;
    statePanelY = 0.0f;
    statePanelW = 0.0f;
    statePanelH = 0.0f;
    rightFullX = 0.0f;
    rightFullY = 0.0f;
    rightFullW = 0.0f;
    rightFullH = 0.0f;
    botBarX = 0.0f;
    botBarY = 0.0f;
    botBarW = 0.0f;
    botBarH = 0.0f;
    submitHovered12 = false;
    yesHovered12 = false;
    noHovered12 = false;
    feedbackState12 = FEEDBACK_NONE;
    feedbackMessage12 = "";
    relaxHovered22 = false;
    skipHovered22 = false;
    yesHovered22 = false;
    noHovered22 = false;
    submitHovered51 = false;
    pushHovered52 = false;
    clearHovered52 = false;
    submitHovered52 = false;
    feedbackState2 = FEEDBACK_NONE;
    acceptHovered31 = false;
    rejectHovered31 = false;
    impossibleHovered41 = false;
    submitHovered42 = false;
    notBipHovered42 = false;
    feedbackState34 = FEEDBACK_NONE;
    action = LEVEL_ACTION_NONE;
    hasError = false;
    errorMessage = "";
    resultPopulated = false;
    completedThisSession = false;
    bestStarsEarned = 0;
    showInstructions = false;
    instructionBtnHovered = false;
}

void LevelScreen::clearDynamicMemory()
{
    delete[] bgTextures;
    bgTextures = nullptr;

    delete[] bgTextureLoaded;
    bgTextureLoaded = nullptr;
    bgTextureCount = 0;
    currentBgIndex = 0;

    delete[] controlButtons;
    controlButtons = nullptr;

    delete[] controlTexts;
    controlTexts = nullptr;

    delete[] controlLabels;
    controlLabels = nullptr;

    delete[] controlEnabled;
    controlEnabled = nullptr;

    controlCount = 0;
}

void LevelScreen::allocateDynamicMemory()
{
    clearDynamicMemory();

    bgTextureCount = 5;
    bgTextures = new sf::Texture[bgTextureCount];
    bgTextureLoaded = new bool[bgTextureCount];
    for (int i = 0; i < bgTextureCount; i++)
    {
        bgTextureLoaded[i] = false;
    }
    currentBgIndex = 0;

    controlCount = 4;
    controlButtons = new sf::RectangleShape[controlCount];
    controlTexts = new sf::Text[controlCount];
    controlLabels = new string[controlCount];
    controlEnabled = new bool[controlCount];

    controlLabels[CTRL_RUN] = "RUN (N/A)";
    controlLabels[CTRL_STEP] = "STEP (N/A)";
    controlLabels[CTRL_RESTART] = "RESTART";
    controlLabels[CTRL_BACK] = "BACK";

    // Level 1.1 has no algorithm to execute, so RUN and STEP are disabled
    controlEnabled[CTRL_RUN] = false;
    controlEnabled[CTRL_STEP] = false;
    controlEnabled[CTRL_RESTART] = true;
    controlEnabled[CTRL_BACK] = true;
}

void LevelScreen::copyFrom(const LevelScreen& other)
{
    windowW = other.windowW;
    windowH = other.windowH;
    font = other.font;
    bgLoaded = other.bgLoaded;
    hoveredControl = other.hoveredControl;
    graphRenderer = other.graphRenderer;
    repViewer = other.repViewer;
    questionBox = other.questionBox;
    resultView = other.resultView;
    levelData = other.levelData;
    levelDataTrap = other.levelDataTrap;
    logic = other.logic;
    logic12 = other.logic12;
    logic21 = other.logic21;
    logic22 = other.logic22;
    logic31 = other.logic31;
    logic32 = other.logic32;
    logic41 = other.logic41;
    logic42 = other.logic42;
    logic51 = other.logic51;
    logic52 = other.logic52;
    lastRenderedGraph22 = other.lastRenderedGraph22;
    lastRenderedGraph41 = other.lastRenderedGraph41;
    lastRenderedGraph42 = other.lastRenderedGraph42;
    currentLevelKind = other.currentLevelKind;
    topBarX = other.topBarX;
    topBarY = other.topBarY;
    topBarW = other.topBarW;
    topBarH = other.topBarH;
    phaseBarX = other.phaseBarX;
    phaseBarY = other.phaseBarY;
    phaseBarW = other.phaseBarW;
    phaseBarH = other.phaseBarH;
    statePanelX = other.statePanelX;
    statePanelY = other.statePanelY;
    statePanelW = other.statePanelW;
    statePanelH = other.statePanelH;
    rightFullX = other.rightFullX;
    rightFullY = other.rightFullY;
    rightFullW = other.rightFullW;
    rightFullH = other.rightFullH;
    botBarX = other.botBarX;
    botBarY = other.botBarY;
    botBarW = other.botBarW;
    botBarH = other.botBarH;
    submitHovered12 = other.submitHovered12;
    yesHovered12 = other.yesHovered12;
    noHovered12 = other.noHovered12;
    feedbackState12 = other.feedbackState12;
    feedbackMessage12 = other.feedbackMessage12;
    relaxHovered22 = other.relaxHovered22;
    skipHovered22 = other.skipHovered22;
    yesHovered22 = other.yesHovered22;
    noHovered22 = other.noHovered22;
    submitHovered51 = other.submitHovered51;
    pushHovered52 = other.pushHovered52;
    clearHovered52 = other.clearHovered52;
    submitHovered52 = other.submitHovered52;
    feedbackState2 = other.feedbackState2;
    acceptHovered31 = other.acceptHovered31;
    rejectHovered31 = other.rejectHovered31;
    impossibleHovered41 = other.impossibleHovered41;
    submitHovered42 = other.submitHovered42;
    notBipHovered42 = other.notBipHovered42;
    feedbackState34 = other.feedbackState34;
    action = other.action;
    hasError = other.hasError;
    errorMessage = other.errorMessage;
    resultPopulated = other.resultPopulated;
    completedThisSession = other.completedThisSession;
    bestStarsEarned = other.bestStarsEarned;
    showInstructions = other.showInstructions;
    instructionBtnHovered = other.instructionBtnHovered;

    allocateDynamicMemory();
    currentBgIndex = other.currentBgIndex;
    if (other.bgTextures != nullptr && other.bgTextureLoaded != nullptr &&
        bgTextures != nullptr && bgTextureLoaded != nullptr)
    {
        int limit = (other.bgTextureCount < bgTextureCount) ? other.bgTextureCount : bgTextureCount;
        for (int i = 0; i < limit; i++)
        {
            bgTextureLoaded[i] = other.bgTextureLoaded[i];
            if (bgTextureLoaded[i])
            {
                bgTextures[i] = other.bgTextures[i];
            }
        }
        if (bgLoaded && currentBgIndex >= 0 && currentBgIndex < bgTextureCount && bgTextureLoaded[currentBgIndex])
        {
            bgSprite.setTexture(bgTextures[currentBgIndex], true);
            fitBackground();
        }
    }
    graphRenderer.setFont(&font);
    repViewer.setFont(&font);
    questionBox.setFont(&font);
    resultView.setFont(&font);
    setupLayout();
}

LevelScreen& LevelScreen::operator=(const LevelScreen& other)
{
    if (this == &other)
    {
        return *this;
    }
    clearDynamicMemory();
    copyFrom(other);
    return *this;
}

LevelScreen::~LevelScreen()
{
    clearDynamicMemory();
}

void LevelScreen::centerText(sf::Text& text, float x, float y) const
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    text.setPosition(x, y);
}

// shrink text if needed so it fits inside its box
void LevelScreen::drawFittedText(sf::RenderWindow& window, string text, float cx, float cy, float maxW, unsigned int baseSize, sf::Color color) const
{
    sf::Text t;
    t.setFont(font);
    t.setString(text);
    t.setCharacterSize(baseSize);
    t.setLetterSpacing(1.0f);
    t.setFillColor(color);

    sf::FloatRect b = t.getLocalBounds();
    if (b.width > maxW && b.width > 1.0f)
    {
        unsigned int shrunk = (unsigned int)((float)baseSize * (maxW / b.width));
        if (shrunk < 10) shrunk = 10;
        t.setCharacterSize(shrunk);
    }
    centerText(t, cx, cy);
    window.draw(t);
}

// wrap long text across multiple lines inside a panel
void LevelScreen::drawWrappedText(sf::RenderWindow& window, string text, float x, float y, float maxW, unsigned int charSize, sf::Color color, float& outBottomY) const
{
    float lineStep = (float)charSize * 1.24f;
    float curY = y;
    string currentLine = "";
    string word = "";
    int len = (int)text.length();

    for (int i = 0; i <= len; i++)
    {
        char ch = (i < len) ? text[i] : ' ';
        if (ch == ' ')
        {
            string testLine = (currentLine == "") ? word : (currentLine + " " + word);
            sf::Text probe;
            probe.setFont(font);
            probe.setString(testLine);
            probe.setCharacterSize(charSize);
            probe.setLetterSpacing(1.0f);

            if (probe.getLocalBounds().width > maxW && currentLine != "")
            {
                sf::Text drawLine;
                drawLine.setFont(font);
                drawLine.setString(currentLine);
                drawLine.setCharacterSize(charSize);
                drawLine.setLetterSpacing(1.0f);
                drawLine.setFillColor(color);
                drawLine.setPosition(x, curY);
                window.draw(drawLine);

                curY += lineStep;
                currentLine = word;
            }
            else
            {
                currentLine = testLine;
            }
            word = "";
        }
        else
        {
            word += ch;
        }
    }

    if (currentLine != "")
    {
        sf::Text drawLine;
        drawLine.setFont(font);
        drawLine.setString(currentLine);
        drawLine.setCharacterSize(charSize);
        drawLine.setLetterSpacing(1.0f);
        drawLine.setFillColor(color);
        drawLine.setPosition(x, curY);
        window.draw(drawLine);
        curY += lineStep;
    }

    outBottomY = curY;
}

// switch level background image to match the act
void LevelScreen::selectBackgroundForAct(int act)
{
    int idx = act - 1;
    if (idx < 0 || idx >= bgTextureCount)
    {
        idx = 0;
    }

    if (bgTextures != nullptr && bgTextureLoaded != nullptr && bgTextureLoaded[idx])
    {
        currentBgIndex = idx;
        bgSprite.setTexture(bgTextures[idx], true);
        bgLoaded = true;
        fitBackground();
    }
    else
    {
        bgLoaded = false;
    }
}

// "cover" scaling matching StartupScreen and MainMenuScreen
void LevelScreen::fitBackground()
{
    if (!bgLoaded || bgTextures == nullptr || currentBgIndex < 0 || currentBgIndex >= bgTextureCount)
    {
        return;
    }
    sf::Vector2u size = bgTextures[currentBgIndex].getSize();
    if (size.x == 0 || size.y == 0)
    {
        return;
    }
    float scaleX = windowW / (float)size.x;
    float scaleY = windowH / (float)size.y;
    float scale = (scaleY > scaleX) ? scaleY : scaleX;
    bgSprite.setScale(scale, scale);
    bgSprite.setPosition((windowW - (float)size.x * scale) / 2.0f,
        (windowH - (float)size.y * scale) / 2.0f);
}

// set positions for HUD bars, graph, side panel, and briefing popup
void LevelScreen::setupLayout()
{
    float marginX = windowW * 0.018f;
    float marginY = windowH * 0.018f;
    float gap = windowW * 0.012f;

    topBarX = marginX;
    topBarY = marginY;
    topBarW = windowW - 2.0f * marginX;
    topBarH = windowH * 0.100f;

    phaseBarX = marginX;
    phaseBarY = topBarY + topBarH + marginY * 0.55f;
    phaseBarW = topBarW;
    phaseBarH = windowH * 0.056f;

    botBarH = windowH * 0.086f;
    botBarX = marginX;
    botBarY = windowH - marginY - botBarH;
    botBarW = windowW - 2.0f * marginX;

    bool hasBanner = (currentLevelKind == LEVEL_TRAVERSAL || currentLevelKind == LEVEL_DIJKSTRA ||
        currentLevelKind == LEVEL_BELLMAN || currentLevelKind == LEVEL_KRUSKAL || currentLevelKind == LEVEL_PRIM ||
        currentLevelKind == LEVEL_KAHN || currentLevelKind == LEVEL_BIPARTITE ||
        currentLevelKind == LEVEL_CUTPOINTS || currentLevelKind == LEVEL_MAXFLOW);
    float midTop = hasBanner
        ? (phaseBarY + phaseBarH + marginY * 0.55f)
        : (topBarY + topBarH + marginY * 0.75f);
    float midBot = botBarY - marginY * 0.65f;
    float midH = midBot - midTop;

    float leftRatio = (currentLevelKind == LEVEL_DIJKSTRA || currentLevelKind == LEVEL_BELLMAN ||
        currentLevelKind == LEVEL_KRUSKAL || currentLevelKind == LEVEL_PRIM ||
        currentLevelKind == LEVEL_KAHN || currentLevelKind == LEVEL_BIPARTITE) ? 0.50f : 0.54f;
    float leftW = (topBarW - gap) * leftRatio;
    float rightW = (topBarW - gap) - leftW;
    float rightX = marginX + leftW + gap;

    float repFraction = (currentLevelKind == LEVEL_TRAVERSAL) ? 0.53f : 0.50f;
    float repH = (midH - marginY * 0.65f) * repFraction;
    float qH = (midH - marginY * 0.65f) - repH;

    graphRenderer.setArea(marginX, midTop, leftW, midH);
    repViewer.setArea(rightX, midTop, rightW, repH);
    questionBox.setArea(rightX, midTop + repH + marginY * 0.65f, rightW, qH);

    statePanelX = rightX;
    statePanelY = midTop + repH + marginY * 0.65f;
    statePanelW = rightW;
    statePanelH = qH;

    rightFullX = rightX;
    rightFullY = midTop;
    rightFullW = rightW;
    rightFullH = midH;

    // Level 1.2 SUBMIT button (bottom-right of state panel)
    float sPad = 14.0f;
    float subW = (statePanelW - 2.0f * sPad) * 0.34f;
    if (subW < 110.0f) subW = 110.0f;
    float subH = statePanelH * 0.16f;
    if (subH < 32.0f) subH = 32.0f;
    if (subH > 44.0f) subH = 44.0f;
    float subX = statePanelX + statePanelW - sPad - subW;
    float subY = statePanelY + statePanelH - sPad - subH;

    submitButton12.setSize(sf::Vector2f(subW, subH));
    submitButton12.setPosition(subX, subY);
    submitButtonText12.setFont(font);
    submitButtonText12.setString("SUBMIT");
    unsigned int sbSize = (unsigned int)(subH * 0.55f);
    if (sbSize < 15) sbSize = 15;
    submitButtonText12.setCharacterSize(sbSize);
    submitButtonText12.setLetterSpacing(2.5f);
    centerText(submitButtonText12, subX + subW / 2.0f, subY + subH / 2.0f);

    // Level 1.2 YES / NO buttons (for CYCLE stage 0)
    float ynGap = 14.0f;
    float ynW = (statePanelW - 2.0f * sPad - ynGap) * 0.5f;
    float ynH = statePanelH * 0.19f;
    if (ynH < 36.0f) ynH = 36.0f;
    if (ynH > 48.0f) ynH = 48.0f;
    float ynY = statePanelY + statePanelH * 0.44f;

    yesButton12.setSize(sf::Vector2f(ynW, ynH));
    yesButton12.setPosition(statePanelX + sPad, ynY);
    yesButtonText12.setFont(font);
    yesButtonText12.setString("YES  (CYCLE EXISTS)");
    yesButtonText12.setCharacterSize(sbSize);
    yesButtonText12.setLetterSpacing(2.0f);
    centerText(yesButtonText12, statePanelX + sPad + ynW / 2.0f, ynY + ynH / 2.0f);

    noButton12.setSize(sf::Vector2f(ynW, ynH));
    noButton12.setPosition(statePanelX + sPad + ynW + ynGap, ynY);
    noButtonText12.setFont(font);
    noButtonText12.setString("NO  (NO CYCLE)");
    noButtonText12.setCharacterSize(sbSize);
    noButtonText12.setLetterSpacing(2.0f);
    centerText(noButtonText12, statePanelX + sPad + ynW + ynGap + ynW / 2.0f, ynY + ynH / 2.0f);

    // Level 2.2 decision buttons (RELAX / SKIP and YES / NO)
    float b22Pad = 14.0f;
    float b22Gap = 14.0f;
    float b22W = (rightFullW - 2.0f * b22Pad - b22Gap) * 0.5f;
    float b22H = 40.0f;
    float b22Y = rightFullY + 78.0f;
    unsigned int b22Font = 19;

    relaxButton22.setSize(sf::Vector2f(b22W, b22H));
    relaxButton22.setPosition(rightFullX + b22Pad, b22Y);
    relaxButtonText22.setFont(font);
    relaxButtonText22.setString("RELAX  (UPDATE DISTANCE)");
    relaxButtonText22.setCharacterSize(b22Font);
    relaxButtonText22.setLetterSpacing(1.8f);
    centerText(relaxButtonText22, rightFullX + b22Pad + b22W / 2.0f, b22Y + b22H / 2.0f);

    skipButton22.setSize(sf::Vector2f(b22W, b22H));
    skipButton22.setPosition(rightFullX + b22Pad + b22W + b22Gap, b22Y);
    skipButtonText22.setFont(font);
    skipButtonText22.setString("SKIP  (KEEP CURRENT)");
    skipButtonText22.setCharacterSize(b22Font);
    skipButtonText22.setLetterSpacing(1.8f);
    centerText(skipButtonText22, rightFullX + b22Pad + b22W + b22Gap + b22W / 2.0f, b22Y + b22H / 2.0f);

    yesButton22.setSize(sf::Vector2f(b22W, b22H));
    yesButton22.setPosition(rightFullX + b22Pad, b22Y);
    yesButtonText22.setFont(font);
    yesButtonText22.setString("YES  (NEGATIVE CYCLE)");
    yesButtonText22.setCharacterSize(b22Font);
    yesButtonText22.setLetterSpacing(1.8f);
    centerText(yesButtonText22, rightFullX + b22Pad + b22W / 2.0f, b22Y + b22H / 2.0f);

    noButton22.setSize(sf::Vector2f(b22W, b22H));
    noButton22.setPosition(rightFullX + b22Pad + b22W + b22Gap, b22Y);
    noButtonText22.setFont(font);
    noButtonText22.setString("NO  (NO NEGATIVE CYCLE)");
    noButtonText22.setCharacterSize(b22Font);
    noButtonText22.setLetterSpacing(1.8f);
    centerText(noButtonText22, rightFullX + b22Pad + b22W + b22Gap + b22W / 2.0f, b22Y + b22H / 2.0f);

    // Level 5.1 SUBMIT button (bottom-right above feedback box in rightFull panel)
    float s51W = 150.0f;
    float s51H = 38.0f;
    float s51X = rightFullX + rightFullW - 14.0f - s51W;
    float s51Y = rightFullY + rightFullH - 14.0f - 68.0f - 10.0f - s51H;
    submitButton51.setSize(sf::Vector2f(s51W, s51H));
    submitButton51.setPosition(s51X, s51Y);
    submitButtonText51.setFont(font);
    submitButtonText51.setString("SUBMIT");
    submitButtonText51.setCharacterSize(19);
    submitButtonText51.setLetterSpacing(2.5f);
    centerText(submitButtonText51, s51X + s51W / 2.0f, s51Y + s51H / 2.0f);

    // Level 5.2 buttons: PUSH FLOW, CLEAR PATH (path stage), SUBMIT (cut stage)
    float b52Pad = 14.0f;
    float b52Gap = 12.0f;
    float b52W = (rightFullW - 2.0f * b52Pad - b52Gap) * 0.5f;
    float b52H = 38.0f;
    float b52Y = rightFullY + rightFullH - b52Pad - 68.0f - 10.0f - b52H;

    pushButton52.setSize(sf::Vector2f(b52W, b52H));
    pushButton52.setPosition(rightFullX + b52Pad, b52Y);
    pushButtonText52.setFont(font);
    pushButtonText52.setString("PUSH FLOW");
    pushButtonText52.setCharacterSize(19);
    pushButtonText52.setLetterSpacing(2.2f);
    centerText(pushButtonText52, rightFullX + b52Pad + b52W / 2.0f, b52Y + b52H / 2.0f);

    clearButton52.setSize(sf::Vector2f(b52W, b52H));
    clearButton52.setPosition(rightFullX + b52Pad + b52W + b52Gap, b52Y);
    clearButtonText52.setFont(font);
    clearButtonText52.setString("CLEAR PATH");
    clearButtonText52.setCharacterSize(19);
    clearButtonText52.setLetterSpacing(2.2f);
    centerText(clearButtonText52, rightFullX + b52Pad + b52W + b52Gap + b52W / 2.0f, b52Y + b52H / 2.0f);

    submitButton52.setSize(sf::Vector2f(170.0f, b52H));
    submitButton52.setPosition(rightFullX + rightFullW - b52Pad - 170.0f, b52Y);
    submitButtonText52.setFont(font);
    submitButtonText52.setString("SUBMIT");
    submitButtonText52.setCharacterSize(19);
    submitButtonText52.setLetterSpacing(2.5f);
    centerText(submitButtonText52, rightFullX + rightFullW - b52Pad - 85.0f, b52Y + b52H / 2.0f);

    // Act 3 & 4 decision buttons inside rightFull panel
    float b34Pad = 14.0f;
    float b34Gap = 14.0f;
    float b34W = (rightFullW - 2.0f * b34Pad - b34Gap) * 0.5f;
    float b34H = 40.0f;
    float b34Y = rightFullY + 42.0f;
    unsigned int b34Font = 18;

    acceptButton31.setSize(sf::Vector2f(b34W, b34H));
    acceptButton31.setPosition(rightFullX + b34Pad, b34Y);
    acceptButtonText31.setFont(font);
    acceptButtonText31.setString("ACCEPT  (MERGE SETS)");
    acceptButtonText31.setCharacterSize(b34Font);
    acceptButtonText31.setLetterSpacing(1.8f);
    centerText(acceptButtonText31, rightFullX + b34Pad + b34W / 2.0f, b34Y + b34H / 2.0f);

    rejectButton31.setSize(sf::Vector2f(b34W, b34H));
    rejectButton31.setPosition(rightFullX + b34Pad + b34W + b34Gap, b34Y);
    rejectButtonText31.setFont(font);
    rejectButtonText31.setString("REJECT  (CYCLE / SAME SET)");
    rejectButtonText31.setCharacterSize(b34Font);
    rejectButtonText31.setLetterSpacing(1.8f);
    centerText(rejectButtonText31, rightFullX + b34Pad + b34W + b34Gap + b34W / 2.0f, b34Y + b34H / 2.0f);

    float b41W = rightFullW - 2.0f * b34Pad;
    impossibleButton41.setSize(sf::Vector2f(b41W, b34H));
    impossibleButton41.setPosition(rightFullX + b34Pad, b34Y);
    impossibleButtonText41.setFont(font);
    impossibleButtonText41.setString("IMPOSSIBLE  (DIRECTED CYCLE EXISTS)");
    impossibleButtonText41.setCharacterSize(b34Font);
    impossibleButtonText41.setLetterSpacing(2.0f);
    centerText(impossibleButtonText41, rightFullX + b34Pad + b41W / 2.0f, b34Y + b34H / 2.0f);

    submitButton42.setSize(sf::Vector2f(b34W, b34H));
    submitButton42.setPosition(rightFullX + b34Pad, b34Y);
    submitButtonText42.setFont(font);
    submitButtonText42.setString("SUBMIT TEAMS");
    submitButtonText42.setCharacterSize(b34Font);
    submitButtonText42.setLetterSpacing(1.8f);
    centerText(submitButtonText42, rightFullX + b34Pad + b34W / 2.0f, b34Y + b34H / 2.0f);

    notBipButton42.setSize(sf::Vector2f(b34W, b34H));
    notBipButton42.setPosition(rightFullX + b34Pad + b34W + b34Gap, b34Y);
    notBipButtonText42.setFont(font);
    notBipButtonText42.setString("NOT BIPARTITE  (CONFLICT)");
    notBipButtonText42.setCharacterSize(b34Font);
    notBipButtonText42.setLetterSpacing(1.8f);
    centerText(notBipButtonText42, rightFullX + b34Pad + b34W + b34Gap + b34W / 2.0f, b34Y + b34H / 2.0f);

    resultView.setWindowSize(windowW, windowH);

    // Layout instruction popup START MISSION button
    float popW = windowW * 0.72f;
    if (popW < 680.0f) popW = 680.0f;
    if (popW > 1060.0f) popW = 1060.0f;
    if (popW > windowW - 40.0f) popW = windowW - 40.0f;

    float popH = windowH * 0.78f;
    if (popH < 440.0f) popH = 440.0f;
    if (popH > 650.0f) popH = 650.0f;
    if (popH > windowH - 36.0f) popH = windowH - 36.0f;

    float popX = (windowW - popW) / 2.0f;
    float popY = (windowH - popH) / 2.0f;

    float okW = 230.0f;
    float okH = 42.0f;
    float okX = popX + (popW - okW) / 2.0f;
    float okY = popY + popH - okH - 34.0f;

    instructionOkButton.setSize(sf::Vector2f(okW, okH));
    instructionOkButton.setPosition(okX, okY);
    instructionOkText.setFont(font);
    instructionOkText.setString("START MISSION");
    instructionOkText.setCharacterSize(21);
    instructionOkText.setLetterSpacing(2.5f);
    centerText(instructionOkText, okX + okW / 2.0f, okY + okH / 2.0f);

    // Layout bottom-right control buttons: RUN (N/A), STEP (N/A), RESTART, BACK
    if (controlButtons != nullptr && controlTexts != nullptr)
    {
        float btnGap = 10.0f;
        float btnH = botBarH * 0.68f;
        float btnW = botBarW * 0.115f;
        if (btnW < 105.0f) btnW = 105.0f;
        if (btnW > 165.0f) btnW = 165.0f;

        float totalBtnsW = (float)controlCount * btnW + (float)(controlCount - 1) * btnGap;
        float startX = botBarX + botBarW - 14.0f - totalBtnsW;
        float by = botBarY + (botBarH - btnH) / 2.0f;

        for (int i = 0; i < controlCount; i++)
        {
            float bx = startX + (float)i * (btnW + btnGap);
            controlButtons[i].setSize(sf::Vector2f(btnW, btnH));
            controlButtons[i].setPosition(bx, by);

            controlTexts[i].setFont(font);
            controlTexts[i].setString(controlLabels[i]);
            unsigned int tSize = (unsigned int)(btnH * 0.50f);
            if (tSize < 14) tSize = 14;
            if (tSize > 22) tSize = 22;
            controlTexts[i].setCharacterSize(tSize);
            controlTexts[i].setLetterSpacing(2.0f);
            centerText(controlTexts[i], bx + btnW / 2.0f, by + btnH / 2.0f);
        }
    }
}

bool LevelScreen::load()
{
    if (!font.loadFromFile("assets/fonts/BebasNeue-Regular.ttf"))
    {
        cout << "LevelScreen error: could not load font assets/fonts/BebasNeue-Regular.ttf" << endl;
        return false;
    }

    if (bgTextures != nullptr && bgTextureLoaded != nullptr)
    {
        for (int i = 0; i < bgTextureCount; i++)
        {
            string bgPath = "assets/backgrounds/level_bg_act" + to_string(i + 1) + ".png";
            if (bgTextures[i].loadFromFile(bgPath))
            {
                bgTextures[i].setSmooth(true);
                bgTextureLoaded[i] = true;
            }
            else
            {
                cout << "LevelScreen warning: could not load " << bgPath << endl;
                bgTextureLoaded[i] = false;
            }
        }
    }
    selectBackgroundForAct(1);

    graphRenderer.setFont(&font);
    repViewer.setFont(&font);
    questionBox.setFont(&font);
    resultView.setFont(&font);
    setupLayout();
    return true;
}

void LevelScreen::startLevel(LevelData* newData, Level1_1* newLogic)
{
    if (levelData != newData)
    {
        completedThisSession = false;
        bestStarsEarned = 0;
    }

    levelData = newData;
    levelDataTrap = nullptr;
    logic = newLogic;
    logic12 = nullptr;
    logic21 = nullptr;
    logic22 = nullptr;
    logic31 = nullptr;
    logic32 = nullptr;
    logic41 = nullptr;
    logic42 = nullptr;
    logic51 = nullptr;
    logic52 = nullptr;
    lastRenderedGraph22 = nullptr;
    lastRenderedGraph41 = nullptr;
    lastRenderedGraph42 = nullptr;
    currentLevelKind = LEVEL_QUIZ;
    hasError = false;
    errorMessage = "";
    action = LEVEL_ACTION_NONE;
    resultPopulated = false;
    hoveredControl = -1;

    if (levelData == nullptr || logic == nullptr || levelData->getGraph() == nullptr)
    {
        showError("Level data could not be loaded.");
        return;
    }

    selectBackgroundForAct(levelData->getAct());

    // Level 1.1 has no algorithm to execute, so RUN and STEP are disabled
    if (controlLabels != nullptr && controlEnabled != nullptr)
    {
        controlLabels[CTRL_RUN] = "RUN (N/A)";
        controlLabels[CTRL_STEP] = "STEP (N/A)";
        controlEnabled[CTRL_RUN] = false;
        controlEnabled[CTRL_STEP] = false;
    }
    setupLayout();

    logic->setLevelData(levelData);
    logic->start();

    graphRenderer.setGraph(levelData->getGraph());
    graphRenderer.setShowWeights(levelData->getShowWeights());
    graphRenderer.setShowDistances(false);
    graphRenderer.setShowFlowLabels(false);
    repViewer.setGraph(levelData->getGraph());
    repViewer.setListOnlyMode(false);
    repViewer.setActiveTab(TAB_LIST);

    if (logic->getQuestionCount() > 0)
    {
        questionBox.loadQuestion(0, logic->getQuestionCount(),
            logic->getCurrentQuestion(), levelData->getGraph());
    }

    showInstructions = true;
    instructionBtnHovered = false;
    syncVisuals();
}

void LevelScreen::startLevel(LevelData* newData, Level1_2* newLogic)
{
    if (levelData != newData)
    {
        completedThisSession = false;
        bestStarsEarned = 0;
    }

    levelData = newData;
    levelDataTrap = nullptr;
    logic = nullptr;
    logic12 = newLogic;
    logic21 = nullptr;
    logic22 = nullptr;
    logic31 = nullptr;
    logic32 = nullptr;
    logic41 = nullptr;
    logic42 = nullptr;
    logic51 = nullptr;
    logic52 = nullptr;
    lastRenderedGraph22 = nullptr;
    lastRenderedGraph41 = nullptr;
    lastRenderedGraph42 = nullptr;
    currentLevelKind = LEVEL_TRAVERSAL;
    hasError = false;
    errorMessage = "";
    action = LEVEL_ACTION_NONE;
    resultPopulated = false;
    hoveredControl = -1;

    if (levelData == nullptr || logic12 == nullptr || levelData->getGraph() == nullptr)
    {
        showError("Level data could not be loaded.");
        return;
    }

    selectBackgroundForAct(levelData->getAct());

    feedbackState12 = FEEDBACK_NONE;
    feedbackMessage12 = "";
    submitHovered12 = false;
    yesHovered12 = false;
    noHovered12 = false;

    logic12->setLevelData(levelData);
    logic12->start();

    graphRenderer.setGraph(levelData->getGraph());
    graphRenderer.setShowWeights(levelData->getShowWeights());
    graphRenderer.setShowDistances(false);
    graphRenderer.setShowFlowLabels(false);
    repViewer.setGraph(levelData->getGraph());
    repViewer.setListOnlyMode(true);
    repViewer.setActiveTab(TAB_LIST);

    setupLayout();
    updateControlButtons12();
    showInstructions = true;
    instructionBtnHovered = false;
    syncVisuals();
}

void LevelScreen::startLevel(LevelData* newData, Level2_1* newLogic)
{
    if (levelData != newData)
    {
        completedThisSession = false;
        bestStarsEarned = 0;
    }

    levelData = newData;
    levelDataTrap = nullptr;
    logic = nullptr;
    logic12 = nullptr;
    logic21 = newLogic;
    logic22 = nullptr;
    logic31 = nullptr;
    logic32 = nullptr;
    logic41 = nullptr;
    logic42 = nullptr;
    logic51 = nullptr;
    logic52 = nullptr;
    lastRenderedGraph22 = nullptr;
    lastRenderedGraph41 = nullptr;
    lastRenderedGraph42 = nullptr;
    currentLevelKind = LEVEL_DIJKSTRA;
    hasError = false;
    errorMessage = "";
    action = LEVEL_ACTION_NONE;
    resultPopulated = false;
    hoveredControl = -1;
    feedbackState2 = FEEDBACK_NONE;

    if (levelData == nullptr || logic21 == nullptr || levelData->getGraph() == nullptr)
    {
        showError("Level data could not be loaded.");
        return;
    }

    selectBackgroundForAct(levelData->getAct());

    logic21->setLevelData(levelData);
    logic21->start();

    graphRenderer.setGraph(levelData->getGraph());
    graphRenderer.setShowWeights(true);
    graphRenderer.setShowDistances(true);
    graphRenderer.setShowFlowLabels(false);

    setupLayout();
    updateControlButtons21();
    showInstructions = true;
    instructionBtnHovered = false;
    syncVisuals();
}

void LevelScreen::startLevel(LevelData* newDataRoundA, LevelData* newDataRoundB, Level2_2* newLogic)
{
    if (levelData != newDataRoundA)
    {
        completedThisSession = false;
        bestStarsEarned = 0;
    }

    levelData = newDataRoundA;
    levelDataTrap = newDataRoundB;
    logic = nullptr;
    logic12 = nullptr;
    logic21 = nullptr;
    logic22 = newLogic;
    logic31 = nullptr;
    logic32 = nullptr;
    logic41 = nullptr;
    logic42 = nullptr;
    logic51 = nullptr;
    logic52 = nullptr;
    lastRenderedGraph22 = nullptr;
    lastRenderedGraph41 = nullptr;
    lastRenderedGraph42 = nullptr;
    currentLevelKind = LEVEL_BELLMAN;
    hasError = false;
    errorMessage = "";
    action = LEVEL_ACTION_NONE;
    resultPopulated = false;
    hoveredControl = -1;
    feedbackState2 = FEEDBACK_NONE;
    relaxHovered22 = false;
    skipHovered22 = false;
    yesHovered22 = false;
    noHovered22 = false;

    if (levelData == nullptr || levelDataTrap == nullptr || logic22 == nullptr ||
        levelData->getGraph() == nullptr || levelDataTrap->getGraph() == nullptr)
    {
        showError("Bellman-Ford level data could not be loaded.");
        return;
    }

    selectBackgroundForAct(levelData->getAct());

    logic22->setLevelData(levelData, levelDataTrap);
    logic22->start();

    lastRenderedGraph22 = logic22->getCurrentGraph();
    graphRenderer.setGraph(lastRenderedGraph22);
    graphRenderer.setShowWeights(true);
    graphRenderer.setShowDistances(true);
    graphRenderer.setShowFlowLabels(false);

    setupLayout();
    updateControlButtons22();
    showInstructions = true;
    instructionBtnHovered = false;
    syncVisuals();
}

void LevelScreen::startLevel(LevelData* newData, KruskalGame* newLogic)
{
    if (levelData != newData)
    {
        completedThisSession = false;
        bestStarsEarned = 0;
    }

    levelData = newData;
    levelDataTrap = nullptr;
    logic = nullptr;
    logic12 = nullptr;
    logic21 = nullptr;
    logic22 = nullptr;
    logic31 = newLogic;
    logic32 = nullptr;
    logic41 = nullptr;
    logic42 = nullptr;
    logic51 = nullptr;
    logic52 = nullptr;
    lastRenderedGraph22 = nullptr;
    lastRenderedGraph41 = nullptr;
    lastRenderedGraph42 = nullptr;
    currentLevelKind = LEVEL_KRUSKAL;
    hasError = false;
    errorMessage = "";
    action = LEVEL_ACTION_NONE;
    resultPopulated = false;
    hoveredControl = -1;
    feedbackState34 = FEEDBACK_NONE;
    acceptHovered31 = false;
    rejectHovered31 = false;

    if (levelData == nullptr || logic31 == nullptr || levelData->getGraph() == nullptr)
    {
        showError("Kruskal level data could not be loaded.");
        return;
    }

    selectBackgroundForAct(levelData->getAct());
    logic31->setLevelData(levelData);
    logic31->start();

    graphRenderer.setGraph(levelData->getGraph());
    graphRenderer.setShowWeights(true);
    graphRenderer.setShowDistances(false);
    graphRenderer.setShowFlowLabels(false);

    setupLayout();
    updateControlButtons31();
    showInstructions = true;
    instructionBtnHovered = false;
    syncVisuals();
}

void LevelScreen::startLevel(LevelData* newData, PrimGame* newLogic)
{
    if (levelData != newData)
    {
        completedThisSession = false;
        bestStarsEarned = 0;
    }

    levelData = newData;
    levelDataTrap = nullptr;
    logic = nullptr;
    logic12 = nullptr;
    logic21 = nullptr;
    logic22 = nullptr;
    logic31 = nullptr;
    logic32 = newLogic;
    logic41 = nullptr;
    logic42 = nullptr;
    logic51 = nullptr;
    logic52 = nullptr;
    lastRenderedGraph22 = nullptr;
    lastRenderedGraph41 = nullptr;
    lastRenderedGraph42 = nullptr;
    currentLevelKind = LEVEL_PRIM;
    hasError = false;
    errorMessage = "";
    action = LEVEL_ACTION_NONE;
    resultPopulated = false;
    hoveredControl = -1;
    feedbackState34 = FEEDBACK_NONE;

    if (levelData == nullptr || logic32 == nullptr || levelData->getGraph() == nullptr)
    {
        showError("Prim level data could not be loaded.");
        return;
    }

    selectBackgroundForAct(levelData->getAct());
    logic32->setLevelData(levelData);
    logic32->start();

    graphRenderer.setGraph(levelData->getGraph());
    graphRenderer.setShowWeights(true);
    graphRenderer.setShowDistances(false);
    graphRenderer.setShowFlowLabels(false);

    setupLayout();
    updateControlButtons32();
    showInstructions = true;
    instructionBtnHovered = false;
    syncVisuals();
}

void LevelScreen::startLevel(LevelData* newDataRoundA, LevelData* newDataRoundB, TopoGame* newLogic)
{
    if (levelData != newDataRoundA)
    {
        completedThisSession = false;
        bestStarsEarned = 0;
    }

    levelData = newDataRoundA;
    levelDataTrap = newDataRoundB;
    logic = nullptr;
    logic12 = nullptr;
    logic21 = nullptr;
    logic22 = nullptr;
    logic31 = nullptr;
    logic32 = nullptr;
    logic41 = newLogic;
    logic42 = nullptr;
    logic51 = nullptr;
    logic52 = nullptr;
    lastRenderedGraph22 = nullptr;
    lastRenderedGraph41 = nullptr;
    lastRenderedGraph42 = nullptr;
    currentLevelKind = LEVEL_KAHN;
    hasError = false;
    errorMessage = "";
    action = LEVEL_ACTION_NONE;
    resultPopulated = false;
    hoveredControl = -1;
    feedbackState34 = FEEDBACK_NONE;
    impossibleHovered41 = false;

    if (levelData == nullptr || logic41 == nullptr || levelData->getGraph() == nullptr)
    {
        showError("Kahn topological sort level data could not be loaded.");
        return;
    }

    selectBackgroundForAct(levelData->getAct());
    logic41->setLevelData(levelData, levelDataTrap);
    logic41->start();

    lastRenderedGraph41 = logic41->getCurrentGraph();
    graphRenderer.setGraph(const_cast<Graph*>(lastRenderedGraph41));
    graphRenderer.setShowWeights(false);
    graphRenderer.setShowDistances(true);
    graphRenderer.setShowFlowLabels(false);

    setupLayout();
    updateControlButtons41();
    showInstructions = true;
    instructionBtnHovered = false;
    syncVisuals();
}

void LevelScreen::startLevel(LevelData* newDataRoundA, LevelData* newDataRoundB, BipartiteGame* newLogic)
{
    if (levelData != newDataRoundA)
    {
        completedThisSession = false;
        bestStarsEarned = 0;
    }

    levelData = newDataRoundA;
    levelDataTrap = newDataRoundB;
    logic = nullptr;
    logic12 = nullptr;
    logic21 = nullptr;
    logic22 = nullptr;
    logic31 = nullptr;
    logic32 = nullptr;
    logic41 = nullptr;
    logic42 = newLogic;
    logic51 = nullptr;
    logic52 = nullptr;
    lastRenderedGraph22 = nullptr;
    lastRenderedGraph41 = nullptr;
    lastRenderedGraph42 = nullptr;
    currentLevelKind = LEVEL_BIPARTITE;
    hasError = false;
    errorMessage = "";
    action = LEVEL_ACTION_NONE;
    resultPopulated = false;
    hoveredControl = -1;
    feedbackState34 = FEEDBACK_NONE;
    submitHovered42 = false;
    notBipHovered42 = false;

    if (levelData == nullptr || logic42 == nullptr || levelData->getGraph() == nullptr)
    {
        showError("Bipartite check level data could not be loaded.");
        return;
    }

    selectBackgroundForAct(levelData->getAct());
    logic42->setLevelData(levelData, levelDataTrap);
    logic42->start();

    lastRenderedGraph42 = logic42->getCurrentGraph();
    graphRenderer.setGraph(const_cast<Graph*>(lastRenderedGraph42));
    graphRenderer.setShowWeights(false);
    graphRenderer.setShowDistances(false);
    graphRenderer.setShowFlowLabels(false);

    setupLayout();
    updateControlButtons42();
    showInstructions = true;
    instructionBtnHovered = false;
    syncVisuals();
}

void LevelScreen::startLevel(LevelData* newData, Level5_1* newLogic)
{
    if (levelData != newData)
    {
        completedThisSession = false;
        bestStarsEarned = 0;
    }

    levelData = newData;
    levelDataTrap = nullptr;
    logic = nullptr;
    logic12 = nullptr;
    logic21 = nullptr;
    logic22 = nullptr;
    logic31 = nullptr;
    logic32 = nullptr;
    logic41 = nullptr;
    logic42 = nullptr;
    logic51 = newLogic;
    logic52 = nullptr;
    lastRenderedGraph22 = nullptr;
    lastRenderedGraph41 = nullptr;
    lastRenderedGraph42 = nullptr;
    currentLevelKind = LEVEL_CUTPOINTS;
    hasError = false;
    errorMessage = "";
    action = LEVEL_ACTION_NONE;
    resultPopulated = false;
    hoveredControl = -1;
    submitHovered51 = false;
    pushHovered52 = false;
    clearHovered52 = false;
    submitHovered52 = false;
    feedbackState2 = FEEDBACK_NONE;

    if (levelData == nullptr || logic51 == nullptr || levelData->getGraph() == nullptr)
    {
        showError("Cut-points level data could not be loaded.");
        return;
    }

    selectBackgroundForAct(levelData->getAct());

    logic51->setLevelData(levelData);
    logic51->start();

    graphRenderer.setGraph(levelData->getGraph());
    graphRenderer.setShowWeights(false);
    graphRenderer.setShowFlowLabels(false);
    graphRenderer.setShowDistances(true);

    setupLayout();
    updateControlButtons51();
    showInstructions = true;
    instructionBtnHovered = false;
    syncVisuals();
}

// update RUN/STEP button labels and enabled state for level 5.1
void LevelScreen::updateControlButtons51()
{
    if (logic51 == nullptr || controlLabels == nullptr || controlEnabled == nullptr ||
        controlButtons == nullptr || controlTexts == nullptr)
    {
        return;
    }

    bool allowAlgoControls = (logic51->getPhase() == PHASE_NUMBER) && (logic51->getStatus() == STATUS_PLAYING);

    controlLabels[CTRL_RUN] = allowAlgoControls ? "RUN" : "RUN (N/A)";
    controlLabels[CTRL_STEP] = allowAlgoControls ? "STEP" : "STEP (N/A)";
    controlEnabled[CTRL_RUN] = allowAlgoControls;
    controlEnabled[CTRL_STEP] = allowAlgoControls;

    for (int i = 0; i < 2; i++)
    {
        controlTexts[i].setString(controlLabels[i]);
        sf::Vector2f pos = controlButtons[i].getPosition();
        sf::Vector2f sz = controlButtons[i].getSize();
        centerText(controlTexts[i], pos.x + sz.x / 2.0f, pos.y + sz.y / 2.0f);
    }
}

void LevelScreen::startLevel(LevelData* newData, Level5_2* newLogic)
{
    if (levelData != newData)
    {
        completedThisSession = false;
        bestStarsEarned = 0;
    }

    levelData = newData;
    levelDataTrap = nullptr;
    logic = nullptr;
    logic12 = nullptr;
    logic21 = nullptr;
    logic22 = nullptr;
    logic51 = nullptr;
    logic52 = newLogic;
    logic31 = nullptr;
    logic32 = nullptr;
    logic41 = nullptr;
    logic42 = nullptr;
    lastRenderedGraph22 = nullptr;
    lastRenderedGraph41 = nullptr;
    lastRenderedGraph42 = nullptr;
    currentLevelKind = LEVEL_MAXFLOW;
    hasError = false;
    errorMessage = "";
    action = LEVEL_ACTION_NONE;
    resultPopulated = false;
    hoveredControl = -1;
    pushHovered52 = false;
    clearHovered52 = false;
    submitHovered52 = false;
    feedbackState2 = FEEDBACK_NONE;

    if (levelData == nullptr || logic52 == nullptr || levelData->getGraph() == nullptr)
    {
        showError("Max-flow level data could not be loaded.");
        return;
    }

    selectBackgroundForAct(levelData->getAct());

    logic52->setLevelData(levelData);
    logic52->start();

    graphRenderer.setGraph(levelData->getGraph());
    graphRenderer.setShowWeights(false);
    graphRenderer.setShowDistances(false);
    graphRenderer.setShowFlowLabels(true);

    setupLayout();
    updateControlButtons52();
    showInstructions = true;
    instructionBtnHovered = false;
    syncVisuals();
}

// update RUN/STEP button labels and enabled state for level 5.2
void LevelScreen::updateControlButtons52()
{
    if (logic52 == nullptr || controlLabels == nullptr || controlEnabled == nullptr ||
        controlButtons == nullptr || controlTexts == nullptr)
    {
        return;
    }

    bool allowAlgoControls = (logic52->getStage() == STAGE_PATH) && (logic52->getStatus() == STATUS_PLAYING);

    controlLabels[CTRL_RUN] = allowAlgoControls ? "RUN" : "RUN (N/A)";
    controlLabels[CTRL_STEP] = allowAlgoControls ? "STEP" : "STEP (N/A)";
    controlEnabled[CTRL_RUN] = allowAlgoControls;
    controlEnabled[CTRL_STEP] = allowAlgoControls;

    for (int i = 0; i < 2; i++)
    {
        controlTexts[i].setString(controlLabels[i]);
        sf::Vector2f pos = controlButtons[i].getPosition();
        sf::Vector2f sz = controlButtons[i].getSize();
        centerText(controlTexts[i], pos.x + sz.x / 2.0f, pos.y + sz.y / 2.0f);
    }
}

// update RUN/STEP button labels and enabled state for level 2.1
void LevelScreen::updateControlButtons21()
{
    if (logic21 == nullptr || controlLabels == nullptr || controlEnabled == nullptr ||
        controlButtons == nullptr || controlTexts == nullptr)
    {
        return;
    }

    bool allowAlgoControls = (logic21->getPhase() == PHASE_DIJKSTRA) && (logic21->getStatus() == STATUS_PLAYING);

    controlLabels[CTRL_RUN] = allowAlgoControls ? "RUN" : "RUN (N/A)";
    controlLabels[CTRL_STEP] = allowAlgoControls ? "STEP" : "STEP (N/A)";
    controlEnabled[CTRL_RUN] = allowAlgoControls;
    controlEnabled[CTRL_STEP] = allowAlgoControls;

    for (int i = 0; i < 2; i++)
    {
        controlTexts[i].setString(controlLabels[i]);
        sf::Vector2f pos = controlButtons[i].getPosition();
        sf::Vector2f sz = controlButtons[i].getSize();
        centerText(controlTexts[i], pos.x + sz.x / 2.0f, pos.y + sz.y / 2.0f);
    }
}

// update RUN/STEP button labels and enabled state for level 2.2
void LevelScreen::updateControlButtons22()
{
    if (logic22 == nullptr || controlLabels == nullptr || controlEnabled == nullptr ||
        controlButtons == nullptr || controlTexts == nullptr)
    {
        return;
    }

    bool allowAlgoControls = (logic22->getStage() == STAGE_PASSES) && (logic22->getStatus() == STATUS_PLAYING);

    controlLabels[CTRL_RUN] = allowAlgoControls ? "RUN" : "RUN (N/A)";
    controlLabels[CTRL_STEP] = allowAlgoControls ? "STEP" : "STEP (N/A)";
    controlEnabled[CTRL_RUN] = allowAlgoControls;
    controlEnabled[CTRL_STEP] = allowAlgoControls;

    for (int i = 0; i < 2; i++)
    {
        controlTexts[i].setString(controlLabels[i]);
        sf::Vector2f pos = controlButtons[i].getPosition();
        sf::Vector2f sz = controlButtons[i].getSize();
        centerText(controlTexts[i], pos.x + sz.x / 2.0f, pos.y + sz.y / 2.0f);
    }
}

// update RUN/STEP button labels and enabled state for level 1.2
void LevelScreen::updateControlButtons12()
{
    if (logic12 == nullptr || controlLabels == nullptr || controlEnabled == nullptr ||
        controlButtons == nullptr || controlTexts == nullptr)
    {
        return;
    }

    int ph = logic12->getPhase();
    bool allowAlgoControls = (ph == PHASE_BFS || ph == PHASE_DFS) && (logic12->getStatus() == STATUS_PLAYING);

    controlLabels[CTRL_RUN] = allowAlgoControls ? "RUN" : "RUN (N/A)";
    controlLabels[CTRL_STEP] = allowAlgoControls ? "STEP" : "STEP (N/A)";
    controlEnabled[CTRL_RUN] = allowAlgoControls;
    controlEnabled[CTRL_STEP] = allowAlgoControls;

    for (int i = 0; i < 2; i++)
    {
        controlTexts[i].setString(controlLabels[i]);
        sf::Vector2f pos = controlButtons[i].getPosition();
        sf::Vector2f sz = controlButtons[i].getSize();
        centerText(controlTexts[i], pos.x + sz.x / 2.0f, pos.y + sz.y / 2.0f);
    }
}

// update RUN/STEP button labels and enabled state for level 3.1
void LevelScreen::updateControlButtons31()
{
    if (logic31 == nullptr || controlLabels == nullptr || controlEnabled == nullptr ||
        controlButtons == nullptr || controlTexts == nullptr)
    {
        return;
    }
    bool allow = (logic31->getStatus() == STATUS_PLAYING) && !logic31->isFinished();
    controlLabels[CTRL_RUN] = allow ? "RUN" : "RUN (N/A)";
    controlLabels[CTRL_STEP] = allow ? "STEP" : "STEP (N/A)";
    controlEnabled[CTRL_RUN] = allow;
    controlEnabled[CTRL_STEP] = allow;
    for (int i = 0; i < 2; i++)
    {
        controlTexts[i].setString(controlLabels[i]);
        sf::Vector2f pos = controlButtons[i].getPosition();
        sf::Vector2f sz = controlButtons[i].getSize();
        centerText(controlTexts[i], pos.x + sz.x / 2.0f, pos.y + sz.y / 2.0f);
    }
}

// update RUN/STEP button labels and enabled state for level 3.2
void LevelScreen::updateControlButtons32()
{
    if (logic32 == nullptr || controlLabels == nullptr || controlEnabled == nullptr ||
        controlButtons == nullptr || controlTexts == nullptr)
    {
        return;
    }
    bool allow = (logic32->getStatus() == STATUS_PLAYING) && !logic32->isFinished();
    controlLabels[CTRL_RUN] = allow ? "RUN" : "RUN (N/A)";
    controlLabels[CTRL_STEP] = allow ? "STEP" : "STEP (N/A)";
    controlEnabled[CTRL_RUN] = allow;
    controlEnabled[CTRL_STEP] = allow;
    for (int i = 0; i < 2; i++)
    {
        controlTexts[i].setString(controlLabels[i]);
        sf::Vector2f pos = controlButtons[i].getPosition();
        sf::Vector2f sz = controlButtons[i].getSize();
        centerText(controlTexts[i], pos.x + sz.x / 2.0f, pos.y + sz.y / 2.0f);
    }
}

// update RUN/STEP button labels and enabled state for level 4.1
void LevelScreen::updateControlButtons41()
{
    if (logic41 == nullptr || controlLabels == nullptr || controlEnabled == nullptr ||
        controlButtons == nullptr || controlTexts == nullptr)
    {
        return;
    }
    bool allow = (logic41->getStatus() == STATUS_PLAYING);
    controlLabels[CTRL_RUN] = allow ? "RUN" : "RUN (N/A)";
    controlLabels[CTRL_STEP] = allow ? "STEP" : "STEP (N/A)";
    controlEnabled[CTRL_RUN] = allow;
    controlEnabled[CTRL_STEP] = allow;
    for (int i = 0; i < 2; i++)
    {
        controlTexts[i].setString(controlLabels[i]);
        sf::Vector2f pos = controlButtons[i].getPosition();
        sf::Vector2f sz = controlButtons[i].getSize();
        centerText(controlTexts[i], pos.x + sz.x / 2.0f, pos.y + sz.y / 2.0f);
    }
}

// update RUN/STEP button labels and enabled state for level 4.2
void LevelScreen::updateControlButtons42()
{
    if (logic42 == nullptr || controlLabels == nullptr || controlEnabled == nullptr ||
        controlButtons == nullptr || controlTexts == nullptr)
    {
        return;
    }
    bool allow = (logic42->getStatus() == STATUS_PLAYING);
    controlLabels[CTRL_RUN] = allow ? "RUN" : "RUN (N/A)";
    controlLabels[CTRL_STEP] = allow ? "STEP" : "STEP (N/A)";
    controlEnabled[CTRL_RUN] = allow;
    controlEnabled[CTRL_STEP] = allow;
    for (int i = 0; i < 2; i++)
    {
        controlTexts[i].setString(controlLabels[i]);
        sf::Vector2f pos = controlButtons[i].getPosition();
        sf::Vector2f sz = controlButtons[i].getSize();
        centerText(controlTexts[i], pos.x + sz.x / 2.0f, pos.y + sz.y / 2.0f);
    }
}

void LevelScreen::showError(string newErrorMessage)
{
    hasError = true;
    errorMessage = newErrorMessage;
    action = LEVEL_ACTION_NONE;
    levelData = nullptr;
    levelDataTrap = nullptr;
    logic = nullptr;
    logic12 = nullptr;
    logic21 = nullptr;
    logic22 = nullptr;
    logic31 = nullptr;
    logic32 = nullptr;
    logic41 = nullptr;
    logic42 = nullptr;
    logic51 = nullptr;
    logic52 = nullptr;
    lastRenderedGraph22 = nullptr;
    lastRenderedGraph41 = nullptr;
    lastRenderedGraph42 = nullptr;
    completedThisSession = false;
    bestStarsEarned = 0;
    showInstructions = false;
    instructionBtnHovered = false;
}

// update graph node/edge colors and labels from level state
void LevelScreen::syncVisuals()
{
    if (currentLevelKind == LEVEL_TRAVERSAL)
    {
        syncVisuals12();
        return;
    }
    if (currentLevelKind == LEVEL_DIJKSTRA)
    {
        syncVisuals21();
        return;
    }
    if (currentLevelKind == LEVEL_BELLMAN)
    {
        syncVisuals22();
        return;
    }
    if (currentLevelKind == LEVEL_KRUSKAL)
    {
        syncVisuals31();
        return;
    }
    if (currentLevelKind == LEVEL_PRIM)
    {
        syncVisuals32();
        return;
    }
    if (currentLevelKind == LEVEL_KAHN)
    {
        syncVisuals41();
        return;
    }
    if (currentLevelKind == LEVEL_BIPARTITE)
    {
        syncVisuals42();
        return;
    }
    if (currentLevelKind == LEVEL_CUTPOINTS)
    {
        syncVisuals51();
        return;
    }
    if (currentLevelKind == LEVEL_MAXFLOW)
    {
        syncVisuals52();
        return;
    }

    if (levelData == nullptr || logic == nullptr || levelData->getGraph() == nullptr)
    {
        return;
    }

    graphRenderer.clearStates();
    graphRenderer.clearEdgeStates();

    if (logic->getStatus() != STATUS_PLAYING || logic->getQuestionCount() <= 0)
    {
        graphRenderer.setFocusVertices(-1, -1);
        repViewer.setHighlight(-1, -1, -1);
        return;
    }

    const Question& q = logic->getCurrentQuestion();
    int hovered = graphRenderer.getHoveredVertex();
    int fb = questionBox.getFeedbackState();

    if (q.type == Q_DEGREE)
    {
        int state = VSTATE_CURRENT;
        string badge = "TARGET";
        if (fb == FEEDBACK_CORRECT)
        {
            state = VSTATE_CORRECT;
            badge = "OK";
        }
        else if (fb == FEEDBACK_WRONG)
        {
            state = VSTATE_WRONG;
            badge = "X";
        }
        graphRenderer.setVertexState(q.vertexA, state, badge);
        graphRenderer.setFocusVertices(q.vertexA, -1);
        repViewer.setHighlight((hovered >= 0) ? hovered : q.vertexA, -1, -1);
    }
    else if (q.type == Q_NEIGHBOURS)
    {
        graphRenderer.setVertexState(q.vertexA, VSTATE_CURRENT, "TARGET");
        int selCount = logic->getSelectionCount();
        for (int i = 0; i < selCount; i++)
        {
            int sv = logic->getSelectedVertex(i);
            if (fb == FEEDBACK_CORRECT)
            {
                graphRenderer.setVertexState(sv, VSTATE_CORRECT, "OK");
            }
            else if (fb == FEEDBACK_WRONG)
            {
                graphRenderer.setVertexState(sv, VSTATE_WRONG, "X");
            }
            else
            {
                graphRenderer.setVertexState(sv, VSTATE_CANDIDATE, "SEL");
            }
        }
        graphRenderer.setFocusVertices(q.vertexA, -1);
        repViewer.setHighlight((hovered >= 0) ? hovered : q.vertexA, -1, -1);
    }
    else if (q.type == Q_MATRIX)
    {
        int state = VSTATE_CURRENT;
        string badgeR = "ROW " + to_string(q.row);
        string badgeC = "COL " + to_string(q.col);
        if (fb == FEEDBACK_CORRECT)
        {
            state = VSTATE_CORRECT;
            badgeR = "OK";
            badgeC = "OK";
        }
        else if (fb == FEEDBACK_WRONG)
        {
            state = VSTATE_WRONG;
            badgeR = "X";
            badgeC = "X";
        }
        graphRenderer.setVertexState(q.row, state, badgeR);
        graphRenderer.setVertexState(q.col, state, badgeC);
        graphRenderer.setFocusVertices(q.row, q.col);
        repViewer.setHighlight(hovered, q.row, q.col);
    }
    else
    {
        // Q_CHOICE: mark already-inspected graph neutrally, highlight whatever vertex is hovered
        graphRenderer.setFocusVertices(-1, -1);
        repViewer.setHighlight(hovered, -1, -1);
    }
}

void LevelScreen::syncVisuals12()
{
    if (levelData == nullptr || logic12 == nullptr || levelData->getGraph() == nullptr)
    {
        return;
    }

    Graph* graph = levelData->getGraph();
    int V = graph->getVertexCount();
    graphRenderer.clearStates();
    graphRenderer.clearEdgeStates();

    int ph = logic12->getPhase();
    int hovered = graphRenderer.getHoveredVertex();

    if (ph == PHASE_BFS)
    {
        for (int v = 0; v < V; v++)
        {
            if (logic12->isVisited(v))
            {
                graphRenderer.setVertexState(v, VSTATE_PROCESSED, "V");
            }
        }
        int qCount = logic12->getQueueCount();
        for (int i = 0; i < qCount; i++)
        {
            int qv = logic12->getQueueItem(i);
            graphRenderer.setVertexState(qv, VSTATE_CANDIDATE, "Q");
        }
        int cur = logic12->getCurrentVertex();
        if (cur >= 0)
        {
            graphRenderer.setVertexState(cur, VSTATE_CURRENT, "CUR");
        }
        int wrongV = logic12->getLastWrongVertex();
        if (wrongV >= 0)
        {
            graphRenderer.setVertexState(wrongV, VSTATE_WRONG, "X");
        }
        graphRenderer.setFocusVertices(cur, -1);
        repViewer.setHighlight(cur, -1, -1);
    }
    else if (ph == PHASE_DFS)
    {
        for (int v = 0; v < V; v++)
        {
            if (logic12->isVisited(v))
            {
                graphRenderer.setVertexState(v, VSTATE_PROCESSED, "V");
            }
        }
        int sCount = logic12->getStackCount();
        for (int i = 0; i < sCount; i++)
        {
            int sv = logic12->getStackItem(i);
            graphRenderer.setVertexState(sv, VSTATE_CANDIDATE, "S");
        }
        int cur = logic12->getCurrentVertex();
        if (cur >= 0)
        {
            graphRenderer.setVertexState(cur, VSTATE_CURRENT, "CUR");
        }
        int wrongV = logic12->getLastWrongVertex();
        if (wrongV >= 0)
        {
            graphRenderer.setVertexState(wrongV, VSTATE_WRONG, "X");
        }
        graphRenderer.setFocusVertices(cur, -1);
        repViewer.setHighlight(cur, -1, -1);
    }
    else if (ph == PHASE_COMPONENTS)
    {
        for (int v = 0; v < V; v++)
        {
            char letter = logic12->getVertexFoundLetter(v);
            if (letter != '\0')
            {
                string badgeStr = "";
                badgeStr += letter;
                graphRenderer.setVertexState(v, VSTATE_CORRECT, badgeStr);
            }
            else if (logic12->isVertexSelected(v))
            {
                graphRenderer.setVertexState(v, VSTATE_CANDIDATE, "SEL");
            }
        }
        graphRenderer.setFocusVertices(-1, -1);
        repViewer.setHighlight(hovered, -1, -1);
    }
    else if (ph == PHASE_CYCLE)
    {
        for (int v = 0; v < V; v++)
        {
            char letter = logic12->getVertexFoundLetter(v);
            if (letter != '\0')
            {
                string badgeStr = "";
                badgeStr += letter;
                graphRenderer.setVertexState(v, VSTATE_PROCESSED, badgeStr);
            }
        }

        int wrongE = logic12->getLastWrongEdge();
        if (wrongE >= 0)
        {
            graphRenderer.setEdgeState(wrongE, ESTATE_REJECTED, "X");
        }
        int accE = logic12->getAcceptedCycleEdge();
        if (accE >= 0)
        {
            graphRenderer.setEdgeState(accE, ESTATE_ACCEPTED, "OK");
        }

        graphRenderer.setFocusVertices(-1, -1);
        repViewer.setHighlight(hovered, -1, -1);
    }

    updateControlButtons12();
}

void LevelScreen::syncVisuals21()
{
    if (levelData == nullptr || logic21 == nullptr || levelData->getGraph() == nullptr)
    {
        return;
    }

    Graph* graph = levelData->getGraph();
    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    graphRenderer.clearStates();
    graphRenderer.clearEdgeStates();
    graphRenderer.clearDistanceLabels();
    graphRenderer.setShowWeights(true);
    graphRenderer.setShowDistances(true);
    graphRenderer.setShowFlowLabels(false);

    for (int v = 0; v < V; v++)
    {
        int d = logic21->getDist(v);
        graphRenderer.setVertexDistanceLabel(v, (d == INF) ? "INF" : to_string(d));
    }

    int ph = logic21->getPhase();
    if (ph == PHASE_DIJKSTRA)
    {
        for (int v = 0; v < V; v++)
        {
            if (logic21->isSettled(v))
            {
                graphRenderer.setVertexState(v, VSTATE_PROCESSED, "S");
            }
        }

        int lastSet = logic21->getLastSettledVertex();
        if (lastSet >= 0)
        {
            graphRenderer.setVertexState(lastSet, VSTATE_CURRENT, "S");
        }
        else
        {
            graphRenderer.setVertexState(logic21->getSource(), VSTATE_CURRENT, "START");
        }

        int wrongV = logic21->getLastWrongVertex();
        if (wrongV >= 0)
        {
            graphRenderer.setVertexState(wrongV, VSTATE_WRONG, "X");
        }

        graphRenderer.setFocusVertices(lastSet, -1);
    }
    else
    {
        for (int v = 0; v < V; v++)
        {
            if (logic21->isSettled(v))
            {
                graphRenderer.setVertexState(v, VSTATE_PROCESSED, "S");
            }
        }

        int tgt = logic21->getTarget();
        graphRenderer.setVertexState(tgt, VSTATE_CORRECT, "GOAL");

        int curV = logic21->getCurrentVertex();
        graphRenderer.setVertexState(curV, VSTATE_CURRENT, "CUR");

        int wrongV = logic21->getLastWrongVertex();
        if (wrongV >= 0)
        {
            graphRenderer.setVertexState(wrongV, VSTATE_WRONG, "X");
        }

        for (int e = 0; e < E; e++)
        {
            int ord = logic21->getEdgeWalkOrder(e);
            if (ord > 0)
            {
                graphRenderer.setEdgeState(e, ESTATE_TRAIL, to_string(ord));
            }
        }

        graphRenderer.setFocusVertices(curV, -1);
    }

    updateControlButtons21();
}

void LevelScreen::syncVisuals22()
{
    if (logic22 == nullptr || logic22->getCurrentGraph() == nullptr)
    {
        return;
    }

    Graph* graph = logic22->getCurrentGraph();
    if (graph != lastRenderedGraph22)
    {
        lastRenderedGraph22 = graph;
        graphRenderer.setGraph(graph);
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    graphRenderer.clearStates();
    graphRenderer.clearEdgeStates();
    graphRenderer.clearDistanceLabels();
    graphRenderer.setShowWeights(true);
    graphRenderer.setShowDistances(true);
    graphRenderer.setShowFlowLabels(false);

    for (int v = 0; v < V; v++)
    {
        int d = logic22->getDist(v);
        graphRenderer.setVertexDistanceLabel(v, (d == INF) ? "INF" : to_string(d));
    }

    int src = (logic22->getCurrentData() != nullptr) ? logic22->getCurrentData()->getSource() : 0;
    graphRenderer.setVertexState(src, VSTATE_PROCESSED, "SRC");

    int curStage = logic22->getStage();
    int curEdge = logic22->getEdgeIndex();

    for (int e = 0; e < E; e++)
    {
        int fb = logic22->getEdgeFeedback(e);
        if (curStage == STAGE_PASSES && e == curEdge)
        {
            if (fb == BF_EDGE_WRONG)
            {
                graphRenderer.setEdgeState(e, ESTATE_REJECTED, "X");
            }
            else
            {
                graphRenderer.setEdgeState(e, ESTATE_CURRENT, "NOW");
            }
        }
        else if (fb == BF_EDGE_RELAXED)
        {
            graphRenderer.setEdgeState(e, ESTATE_ACCEPTED, "OK");
        }
        else if (fb == BF_EDGE_SKIPPED)
        {
            graphRenderer.setEdgeState(e, ESTATE_SKIPPED, "SKIP");
        }
        else if (fb == BF_EDGE_WRONG)
        {
            graphRenderer.setEdgeState(e, ESTATE_REJECTED, "X");
        }
    }

    if (curStage == STAGE_PASSES && curEdge >= 0 && curEdge < E)
    {
        Edge ce = graph->getEdge(curEdge);
        graphRenderer.setVertexState(ce.from, VSTATE_CURRENT, "FROM");
        graphRenderer.setVertexState(ce.to, VSTATE_CANDIDATE, "TO");
    }

    graphRenderer.setFocusVertices(-1, -1);
    updateControlButtons22();
}

// highlight Kruskal sorted edges and Union-Find sets on the graph
void LevelScreen::syncVisuals31()
{
    if (logic31 == nullptr || logic31->getGraph() == nullptr) return;
    const Graph* graph = logic31->getGraph();
    int V = graph->getVertexCount();
    int sortedCount = logic31->getSortedEdgeCount();
    int curEdgeId = logic31->getCurrentEdgeId();
    int wrongEdgeId = logic31->getLastWrongEdge();

    graphRenderer.clearStates();
    graphRenderer.clearEdgeStates();
    graphRenderer.setShowWeights(true);
    graphRenderer.setShowDistances(false);
    graphRenderer.setShowFlowLabels(false);

    for (int v = 0; v < V; v++)
    {
        int root = logic31->getComponentOf(v);
        graphRenderer.setVertexState(v, VSTATE_PROCESSED, "S" + to_string(root));
    }

    for (int i = 0; i < sortedCount; i++)
    {
        Edge e = logic31->getSortedEdge(i);
        int dec = logic31->getEdgeDecision(i);
        if (dec == KruskalGame::DEC_ACCEPTED)
        {
            graphRenderer.setEdgeState(e.id, ESTATE_ACCEPTED, "OK");
        }
        else if (dec == KruskalGame::DEC_REJECTED)
        {
            graphRenderer.setEdgeState(e.id, ESTATE_REJECTED, "REJ");
        }
        else if (e.id == curEdgeId)
        {
            if (e.id == wrongEdgeId && feedbackState34 == FEEDBACK_WRONG)
            {
                graphRenderer.setEdgeState(e.id, ESTATE_REJECTED, "X");
            }
            else
            {
                graphRenderer.setEdgeState(e.id, ESTATE_CURRENT, "NOW");
            }
            graphRenderer.setVertexState(e.from, VSTATE_CURRENT, "S" + to_string(logic31->getComponentOf(e.from)));
            graphRenderer.setVertexState(e.to, VSTATE_CANDIDATE, "S" + to_string(logic31->getComponentOf(e.to)));
        }
    }

    graphRenderer.setFocusVertices(-1, -1);
    updateControlButtons31();
}

// highlight Prim tree nodes and frontier crossing edges on the graph
void LevelScreen::syncVisuals32()
{
    if (logic32 == nullptr || logic32->getGraph() == nullptr) return;
    const Graph* graph = logic32->getGraph();
    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();
    int startV = logic32->getStartVertex();
    int wrongE = logic32->getLastWrongEdge();

    graphRenderer.clearStates();
    graphRenderer.clearEdgeStates();
    graphRenderer.setShowWeights(true);
    graphRenderer.setShowDistances(false);
    graphRenderer.setShowFlowLabels(false);

    for (int v = 0; v < V; v++)
    {
        if (logic32->isInTree(v))
        {
            graphRenderer.setVertexState(v, VSTATE_CORRECT, (v == startV) ? "START" : "IN");
        }
    }

    for (int e = 0; e < E; e++)
    {
        if (logic32->isEdgeChosen(e))
        {
            graphRenderer.setEdgeState(e, ESTATE_ACCEPTED, "OK");
        }
        else if (e == wrongE && feedbackState34 == FEEDBACK_WRONG)
        {
            graphRenderer.setEdgeState(e, ESTATE_REJECTED, "X");
        }
        else if (logic32->isCandidate(e))
        {
            int candidateWeight = graph->getEdge(e).weight;
            if (candidateWeight == logic32->getCheapestWeight())
            {
                graphRenderer.setEdgeState(e, ESTATE_CURRENT, "MIN");
            }
            else
            {
                graphRenderer.setEdgeState(e, GraphRenderer::EDGE_STATE_CANDIDATE, "CAND");
            }
        }
        else
        {
            Edge ed = graph->getEdge(e);
            if (logic32->isInTree(ed.from) && logic32->isInTree(ed.to))
            {
                graphRenderer.setEdgeState(e, ESTATE_SKIPPED, "IN");
            }
        }
    }

    graphRenderer.setFocusVertices(-1, -1);
    updateControlButtons32();
}

// show Kahn indegrees, ready tasks, and placed vertices on the graph
void LevelScreen::syncVisuals41()
{
    if (logic41 == nullptr || logic41->getCurrentGraph() == nullptr) return;
    const Graph* graph = logic41->getCurrentGraph();
    if (graph != lastRenderedGraph41)
    {
        lastRenderedGraph41 = graph;
        graphRenderer.setGraph(const_cast<Graph*>(graph));
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    graphRenderer.clearStates();
    graphRenderer.clearEdgeStates();
    graphRenderer.clearDistanceLabels();
    graphRenderer.setShowWeights(false);
    graphRenderer.setShowDistances(true);
    graphRenderer.setShowFlowLabels(false);

    for (int v = 0; v < V; v++)
    {
        if (logic41->isPlaced(v))
        {
            graphRenderer.setVertexState(v, VSTATE_CORRECT, "DONE");
            graphRenderer.setVertexDistanceLabel(v, "PLACED");
        }
        else if (logic41->isAvailable(v))
        {
            graphRenderer.setVertexState(v, VSTATE_CANDIDATE, "IN:0");
            graphRenderer.setVertexDistanceLabel(v, "IN:0");
        }
        else
        {
            graphRenderer.setVertexDistanceLabel(v, "IN:" + to_string(logic41->getIndegree(v)));
        }
    }

    int wrongV = logic41->getLastWrongVertex();
    if (wrongV >= 0 && feedbackState34 == FEEDBACK_WRONG)
    {
        graphRenderer.setVertexState(wrongV, VSTATE_WRONG, "X");
    }

    for (int e = 0; e < E; e++)
    {
        Edge ed = graph->getEdge(e);
        if (logic41->isPlaced(ed.from))
        {
            graphRenderer.setEdgeState(e, ESTATE_ACCEPTED, "DONE");
        }
    }

    graphRenderer.setFocusVertices(-1, -1);
    updateControlButtons41();
}

// color crew nodes Red/Blue and mark valid or conflicting edges
void LevelScreen::syncVisuals42()
{
    if (logic42 == nullptr || logic42->getCurrentGraph() == nullptr) return;
    const Graph* graph = logic42->getCurrentGraph();
    if (graph != lastRenderedGraph42)
    {
        lastRenderedGraph42 = graph;
        graphRenderer.setGraph(const_cast<Graph*>(graph));
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    graphRenderer.clearStates();
    graphRenderer.clearEdgeStates();
    graphRenderer.setShowWeights(false);
    graphRenderer.setShowDistances(false);
    graphRenderer.setShowFlowLabels(false);

    for (int v = 0; v < V; v++)
    {
        int c = logic42->getColor(v);
        if (c == 0)
        {
            graphRenderer.setVertexState(v, VSTATE_WRONG, "RED");
        }
        else if (c == 1)
        {
            graphRenderer.setVertexState(v, VSTATE_CANDIDATE, "BLUE");
        }
    }

    for (int e = 0; e < E; e++)
    {
        Edge ed = graph->getEdge(e);
        int cA = logic42->getColor(ed.from);
        int cB = logic42->getColor(ed.to);
        if (cA != -1 && cB != -1)
        {
            if (cA == cB)
            {
                graphRenderer.setEdgeState(e, ESTATE_REJECTED, "CONFLICT");
            }
            else
            {
                graphRenderer.setEdgeState(e, ESTATE_ACCEPTED, "OK");
            }
        }
    }

    graphRenderer.setFocusVertices(-1, -1);
    updateControlButtons42();
}

void LevelScreen::syncVisuals51()
{
    if (levelData == nullptr || logic51 == nullptr || levelData->getGraph() == nullptr)
    {
        return;
    }

    Graph* graph = levelData->getGraph();
    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();
    int ph = logic51->getPhase();
    int st = logic51->getStatus();

    graphRenderer.clearStates();
    graphRenderer.clearEdgeStates();
    graphRenderer.clearDistanceLabels();

    // Label each district with disc/low once shown by the DFS replay
    for (int v = 0; v < V; v++)
    {
        if (logic51->discShown(v))
        {
            string dl = to_string(logic51->getDisc(v)) + "/";
            dl += logic51->lowShown(v) ? to_string(logic51->getLow(v)) : "?";
            graphRenderer.setVertexDistanceLabel(v, dl);
        }
    }

    if (ph == PHASE_NUMBER)
    {
        int lastV = logic51->getLastEventVertex();
        int lastKind = logic51->getLastEventKind();
        for (int v = 0; v < V; v++)
        {
            if (v == lastV)
            {
                graphRenderer.setVertexState(v, VSTATE_CURRENT, (lastKind == EVENT_DISCOVER) ? "DISC" : "LOW");
            }
            else if (logic51->lowShown(v))
            {
                graphRenderer.setVertexState(v, VSTATE_PROCESSED, "DONE");
            }
            else if (logic51->discShown(v))
            {
                graphRenderer.setVertexState(v, VSTATE_CANDIDATE, "DFS");
            }
        }
    }
    else if (ph == PHASE_BRIDGES)
    {
        for (int e = 0; e < E; e++)
        {
            if (logic51->isEdgeSelected(e))
            {
                if (logic51->wasLastWrong())
                {
                    graphRenderer.setEdgeState(e, ESTATE_REJECTED, "X");
                }
                else
                {
                    graphRenderer.setEdgeState(e, ESTATE_CURRENT, "SEL");
                }
            }
        }
    }
    else if (ph == PHASE_CUTS)
    {
        // Keep confirmed bridges green with "BRIDGE" badge
        for (int e = 0; e < E; e++)
        {
            if (logic51->isBridge(e))
            {
                graphRenderer.setEdgeState(e, ESTATE_ACCEPTED, "BRIDGE");
            }
        }

        // Highlight player-selected weak points (green once confirmed, red on wrong submit, gold while selecting)
        for (int v = 0; v < V; v++)
        {
            if (st == STATUS_WON && logic51->isCutVertex(v))
            {
                graphRenderer.setVertexState(v, VSTATE_CORRECT, "WEAK POINT");
            }
            else if (logic51->isVertexSelected(v))
            {
                if (logic51->wasLastWrong())
                {
                    graphRenderer.setVertexState(v, VSTATE_WRONG, "X");
                }
                else
                {
                    graphRenderer.setVertexState(v, VSTATE_CURRENT, "SEL");
                }
            }
        }
    }

    graphRenderer.setFocusVertices(-1, -1);
    updateControlButtons51();
}

void LevelScreen::syncVisuals52()
{
    if (levelData == nullptr || logic52 == nullptr || levelData->getGraph() == nullptr)
    {
        return;
    }

    Graph* graph = levelData->getGraph();
    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();
    int stg = logic52->getStage();
    int src = logic52->getSource();
    int snk = logic52->getSink();

    graphRenderer.clearStates();
    graphRenderer.clearEdgeStates();
    graphRenderer.clearFlowLabels();

    // Label every directed street with "flow/capacity"
    for (int e = 0; e < E; e++)
    {
        Edge ed = graph->getEdge(e);
        int f = logic52->getFlowOn(ed.from, ed.to);
        graphRenderer.setEdgeFlowLabel(e, to_string(f) + "/" + to_string(ed.capacity));
    }

    if (stg == STAGE_PATH)
    {
        // Mark source and sink subtly before they are added to the chosen path
        graphRenderer.setVertexState(src, VSTATE_CANDIDATE, "SRC");
        graphRenderer.setVertexState(snk, VSTATE_PROCESSED, "SINK");

        int pLen = logic52->getPathLength();
        for (int i = 0; i < pLen; i++)
        {
            int v = logic52->getPathVertex(i);
            graphRenderer.setVertexState(v, VSTATE_CURRENT, to_string(i + 1));
        }

        for (int i = 0; i < pLen - 1; i++)
        {
            int u = logic52->getPathVertex(i);
            int v = logic52->getPathVertex(i + 1);
            for (int e = 0; e < E; e++)
            {
                Edge ed = graph->getEdge(e);
                if (ed.from == u && ed.to == v)
                {
                    graphRenderer.setEdgeState(e, ESTATE_CURRENT, to_string(i + 1));
                    break;
                }
                if (ed.from == v && ed.to == u)
                {
                    graphRenderer.setEdgeState(e, ESTATE_CURRENT, to_string(i + 1) + " REV");
                    break;
                }
            }
        }
    }
    else
    {
        // Cut stage: selected source-side districts are gold with "S", crossing streets are red with "CUT"
        for (int v = 0; v < V; v++)
        {
            if (logic52->isInSide(v))
            {
                graphRenderer.setVertexState(v, VSTATE_CURRENT, "S");
            }
            else if (v == snk)
            {
                graphRenderer.setVertexState(v, VSTATE_PROCESSED, "SINK");
            }
        }

        for (int e = 0; e < E; e++)
        {
            Edge ed = graph->getEdge(e);
            if (logic52->isInSide(ed.from) && !logic52->isInSide(ed.to))
            {
                graphRenderer.setEdgeState(e, ESTATE_REJECTED, "CUT");
            }
        }
    }

    graphRenderer.setFocusVertices(-1, -1);
    updateControlButtons52();
}

void LevelScreen::handleEvent(const sf::Event& event, const sf::RenderWindow& window)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
    {
        action = LEVEL_ACTION_BACK;
        return;
    }

    // If showing an error overlay, allow BACK button click
    if (hasError)
    {
        if (event.type == sf::Event::MouseMoved && controlButtons != nullptr)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
            hoveredControl = controlButtons[CTRL_BACK].getGlobalBounds().contains(mouse) ? CTRL_BACK : -1;
        }
        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left && controlButtons != nullptr)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
            if (controlButtons[CTRL_BACK].getGlobalBounds().contains(mouse))
            {
                action = LEVEL_ACTION_BACK;
            }
        }
        return;
    }

    // If showing the level instruction popup, consume input until dismissed
    if (showInstructions)
    {
        if (event.type == sf::Event::KeyPressed &&
            (event.key.code == sf::Keyboard::Return || event.key.code == sf::Keyboard::Space))
        {
            showInstructions = false;
            instructionBtnHovered = false;
        }
        else if (event.type == sf::Event::MouseMoved)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
            instructionBtnHovered = instructionOkButton.getGlobalBounds().contains(mouse);
        }
        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
            if (instructionOkButton.getGlobalBounds().contains(mouse))
            {
                showInstructions = false;
                instructionBtnHovered = false;
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_KRUSKAL)
    {
        if (logic31 == nullptr || levelData == nullptr) return;

        if (logic31->getStatus() != STATUS_PLAYING)
        {
            int resAction = resultView.handleEvent(event, window);
            if (resAction == RESULT_RETRY) startLevel(levelData, logic31);
            else if (resAction == RESULT_NEXT) action = LEVEL_ACTION_NEXT;
            else if (resAction == RESULT_BACK) action = LEVEL_ACTION_BACK;
            return;
        }

        if (event.type == sf::Event::MouseMoved)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
            acceptHovered31 = acceptButton31.getGlobalBounds().contains(mouse);
            rejectHovered31 = rejectButton31.getGlobalBounds().contains(mouse);
            hoveredControl = -1;
            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        hoveredControl = i;
                        break;
                    }
                }
            }
        }
        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        if (i == CTRL_RUN) { logic31->run(); feedbackState34 = FEEDBACK_NONE; syncVisuals31(); }
                        else if (i == CTRL_STEP) { logic31->step(); feedbackState34 = FEEDBACK_CORRECT; syncVisuals31(); }
                        else if (i == CTRL_RESTART) startLevel(levelData, logic31);
                        else if (i == CTRL_BACK) action = LEVEL_ACTION_BACK;
                        return;
                    }
                }
            }

            if (acceptButton31.getGlobalBounds().contains(mouse))
            {
                bool ok = logic31->submitDecision(true);
                feedbackState34 = ok ? FEEDBACK_CORRECT : FEEDBACK_WRONG;
                syncVisuals31();
                return;
            }
            if (rejectButton31.getGlobalBounds().contains(mouse))
            {
                bool ok = logic31->submitDecision(false);
                feedbackState34 = ok ? FEEDBACK_CORRECT : FEEDBACK_WRONG;
                syncVisuals31();
                return;
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_PRIM)
    {
        if (logic32 == nullptr || levelData == nullptr) return;

        if (logic32->getStatus() != STATUS_PLAYING)
        {
            int resAction = resultView.handleEvent(event, window);
            if (resAction == RESULT_RETRY) startLevel(levelData, logic32);
            else if (resAction == RESULT_NEXT) action = LEVEL_ACTION_NEXT;
            else if (resAction == RESULT_BACK) action = LEVEL_ACTION_BACK;
            return;
        }

        if (event.type == sf::Event::MouseMoved)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
            hoveredControl = -1;
            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        hoveredControl = i;
                        break;
                    }
                }
            }
            int hitE = graphRenderer.hitTestEdge(mouse);
            if (hitE != graphRenderer.getHoveredEdge())
            {
                graphRenderer.setHoveredEdge(hitE);
            }
        }
        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        if (i == CTRL_RUN) { logic32->run(); feedbackState34 = FEEDBACK_NONE; syncVisuals32(); }
                        else if (i == CTRL_STEP) { logic32->step(); feedbackState34 = FEEDBACK_CORRECT; syncVisuals32(); }
                        else if (i == CTRL_RESTART) startLevel(levelData, logic32);
                        else if (i == CTRL_BACK) action = LEVEL_ACTION_BACK;
                        return;
                    }
                }
            }

            int hitE = graphRenderer.hitTestEdge(mouse);
            if (hitE >= 0)
            {
                bool ok = logic32->submitEdge(hitE);
                feedbackState34 = ok ? FEEDBACK_CORRECT : FEEDBACK_WRONG;
                syncVisuals32();
                return;
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_KAHN)
    {
        if (logic41 == nullptr || levelData == nullptr) return;

        if (logic41->getStatus() != STATUS_PLAYING)
        {
            int resAction = resultView.handleEvent(event, window);
            if (resAction == RESULT_RETRY) startLevel(levelData, levelDataTrap, logic41);
            else if (resAction == RESULT_NEXT) action = LEVEL_ACTION_NEXT;
            else if (resAction == RESULT_BACK) action = LEVEL_ACTION_BACK;
            return;
        }

        if (event.type == sf::Event::MouseMoved)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
            impossibleHovered41 = impossibleButton41.getGlobalBounds().contains(mouse);
            hoveredControl = -1;
            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        hoveredControl = i;
                        break;
                    }
                }
            }
            int hitV = graphRenderer.hitTest(mouse);
            if (hitV != graphRenderer.getHoveredVertex())
            {
                graphRenderer.setHoveredVertex(hitV);
                syncVisuals41();
            }
        }
        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        if (i == CTRL_RUN) { logic41->run(); feedbackState34 = FEEDBACK_NONE; syncVisuals41(); }
                        else if (i == CTRL_STEP) { logic41->step(); feedbackState34 = FEEDBACK_CORRECT; syncVisuals41(); }
                        else if (i == CTRL_RESTART) startLevel(levelData, levelDataTrap, logic41);
                        else if (i == CTRL_BACK) action = LEVEL_ACTION_BACK;
                        return;
                    }
                }
            }

            if (impossibleButton41.getGlobalBounds().contains(mouse))
            {
                bool ok = logic41->claimImpossible();
                feedbackState34 = ok ? FEEDBACK_CORRECT : FEEDBACK_WRONG;
                syncVisuals41();
                return;
            }

            int hitV = graphRenderer.hitTest(mouse);
            if (hitV >= 0)
            {
                bool ok = logic41->submitVertex(hitV);
                feedbackState34 = ok ? FEEDBACK_CORRECT : FEEDBACK_WRONG;
                syncVisuals41();
                return;
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_BIPARTITE)
    {
        if (logic42 == nullptr || levelData == nullptr) return;

        if (logic42->getStatus() != STATUS_PLAYING)
        {
            int resAction = resultView.handleEvent(event, window);
            if (resAction == RESULT_RETRY) startLevel(levelData, levelDataTrap, logic42);
            else if (resAction == RESULT_NEXT) action = LEVEL_ACTION_NEXT;
            else if (resAction == RESULT_BACK) action = LEVEL_ACTION_BACK;
            return;
        }

        if (event.type == sf::Event::MouseMoved)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
            submitHovered42 = submitButton42.getGlobalBounds().contains(mouse);
            notBipHovered42 = notBipButton42.getGlobalBounds().contains(mouse);
            hoveredControl = -1;
            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        hoveredControl = i;
                        break;
                    }
                }
            }
            int hitV = graphRenderer.hitTest(mouse);
            if (hitV != graphRenderer.getHoveredVertex())
            {
                graphRenderer.setHoveredVertex(hitV);
                syncVisuals42();
            }
        }
        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        if (i == CTRL_RUN) { logic42->run(); feedbackState34 = FEEDBACK_NONE; syncVisuals42(); }
                        else if (i == CTRL_STEP) { logic42->step(); feedbackState34 = FEEDBACK_CORRECT; syncVisuals42(); }
                        else if (i == CTRL_RESTART) startLevel(levelData, levelDataTrap, logic42);
                        else if (i == CTRL_BACK) action = LEVEL_ACTION_BACK;
                        return;
                    }
                }
            }

            if (submitButton42.getGlobalBounds().contains(mouse))
            {
                string reason;
                bool ok = logic42->submitColoring(reason);
                feedbackState34 = ok ? FEEDBACK_CORRECT : FEEDBACK_WRONG;
                syncVisuals42();
                return;
            }
            if (notBipButton42.getGlobalBounds().contains(mouse))
            {
                bool ok = logic42->claimNotBipartite();
                feedbackState34 = ok ? FEEDBACK_CORRECT : FEEDBACK_WRONG;
                syncVisuals42();
                return;
            }

            int hitV = graphRenderer.hitTest(mouse);
            if (hitV >= 0)
            {
                logic42->toggleVertexColor(hitV);
                feedbackState34 = FEEDBACK_NONE;
                syncVisuals42();
                return;
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_MAXFLOW)
    {
        if (logic52 == nullptr || levelData == nullptr)
        {
            return;
        }

        if (logic52->getStatus() != STATUS_PLAYING)
        {
            int resAction = resultView.handleEvent(event, window);
            if (resAction == RESULT_RETRY)
            {
                startLevel(levelData, logic52);
            }
            else if (resAction == RESULT_BACK)
            {
                action = LEVEL_ACTION_BACK;
            }
            else if (resAction == RESULT_NEXT)
            {
                action = LEVEL_ACTION_NEXT;
            }
            return;
        }

        int stg = logic52->getStage();
        if (event.type == sf::Event::MouseMoved)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
            pushHovered52 = (stg == STAGE_PATH) && pushButton52.getGlobalBounds().contains(mouse);
            clearHovered52 = (stg == STAGE_PATH) && clearButton52.getGlobalBounds().contains(mouse);
            submitHovered52 = (stg == STAGE_CUT) && submitButton52.getGlobalBounds().contains(mouse);

            hoveredControl = -1;
            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        hoveredControl = i;
                        break;
                    }
                }
            }

            graphRenderer.setHoveredEdge(-1);
            int hitV = graphRenderer.hitTest(mouse);
            if (hitV != graphRenderer.getHoveredVertex())
            {
                graphRenderer.setHoveredVertex(hitV);
                syncVisuals52();
            }
        }
        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));

            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        if (i == CTRL_RUN)
                        {
                            logic52->run();
                            feedbackState2 = FEEDBACK_NONE;
                            syncVisuals52();
                        }
                        else if (i == CTRL_STEP)
                        {
                            logic52->step();
                            feedbackState2 = FEEDBACK_CORRECT;
                            syncVisuals52();
                        }
                        else if (i == CTRL_RESTART)
                        {
                            startLevel(levelData, logic52);
                        }
                        else if (i == CTRL_BACK)
                        {
                            action = LEVEL_ACTION_BACK;
                        }
                        return;
                    }
                }
            }

            if (stg == STAGE_PATH)
            {
                if (pushButton52.getGlobalBounds().contains(mouse))
                {
                    int res = logic52->pushFlow();
                    feedbackState2 = (res == ANSWER_CORRECT) ? FEEDBACK_CORRECT : FEEDBACK_WRONG;
                    syncVisuals52();
                    return;
                }
                if (clearButton52.getGlobalBounds().contains(mouse))
                {
                    logic52->clearPath();
                    feedbackState2 = FEEDBACK_NONE;
                    syncVisuals52();
                    return;
                }

                int hitV = graphRenderer.hitTest(mouse);
                if (hitV >= 0)
                {
                    int res = logic52->clickDistrict(hitV);
                    feedbackState2 = (res == ANSWER_CORRECT) ? FEEDBACK_CORRECT : FEEDBACK_WRONG;
                    syncVisuals52();
                    return;
                }
            }
            else if (stg == STAGE_CUT)
            {
                if (submitButton52.getGlobalBounds().contains(mouse))
                {
                    int res = logic52->submitCut();
                    feedbackState2 = (res == ANSWER_CORRECT) ? FEEDBACK_CORRECT : FEEDBACK_WRONG;
                    syncVisuals52();
                    return;
                }

                int hitV = graphRenderer.hitTest(mouse);
                if (hitV >= 0)
                {
                    logic52->toggleSide(hitV);
                    feedbackState2 = FEEDBACK_NONE;
                    syncVisuals52();
                    return;
                }
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_CUTPOINTS)
    {
        if (logic51 == nullptr || levelData == nullptr)
        {
            return;
        }

        if (logic51->getStatus() != STATUS_PLAYING)
        {
            int resAction = resultView.handleEvent(event, window);
            if (resAction == RESULT_RETRY)
            {
                startLevel(levelData, logic51);
            }
            else if (resAction == RESULT_BACK)
            {
                action = LEVEL_ACTION_BACK;
            }
            else if (resAction == RESULT_NEXT)
            {
                action = LEVEL_ACTION_NEXT;
            }
            return;
        }

        int ph = logic51->getPhase();
        if (event.type == sf::Event::MouseMoved)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
            submitHovered51 = (ph == PHASE_BRIDGES || ph == PHASE_CUTS) && submitButton51.getGlobalBounds().contains(mouse);

            hoveredControl = -1;
            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        hoveredControl = i;
                        break;
                    }
                }
            }

            if (ph == PHASE_BRIDGES)
            {
                graphRenderer.setHoveredVertex(-1);
                int hitE = graphRenderer.hitTestEdge(mouse);
                if (hitE != graphRenderer.getHoveredEdge())
                {
                    graphRenderer.setHoveredEdge(hitE);
                }
            }
            else if (ph == PHASE_CUTS)
            {
                graphRenderer.setHoveredEdge(-1);
                int hitV = graphRenderer.hitTest(mouse);
                if (hitV != graphRenderer.getHoveredVertex())
                {
                    graphRenderer.setHoveredVertex(hitV);
                    syncVisuals51();
                }
            }
            else
            {
                graphRenderer.setHoveredEdge(-1);
                graphRenderer.setHoveredVertex(-1);
            }
        }
        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));

            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        if (i == CTRL_RUN)
                        {
                            logic51->run();
                            feedbackState2 = FEEDBACK_NONE;
                            syncVisuals51();
                        }
                        else if (i == CTRL_STEP)
                        {
                            logic51->step();
                            feedbackState2 = FEEDBACK_NONE;
                            syncVisuals51();
                        }
                        else if (i == CTRL_RESTART)
                        {
                            startLevel(levelData, logic51);
                        }
                        else if (i == CTRL_BACK)
                        {
                            action = LEVEL_ACTION_BACK;
                        }
                        return;
                    }
                }
            }

            if ((ph == PHASE_BRIDGES || ph == PHASE_CUTS) && submitButton51.getGlobalBounds().contains(mouse))
            {
                int res = logic51->submit();
                feedbackState2 = (res == ANSWER_CORRECT) ? FEEDBACK_CORRECT : FEEDBACK_WRONG;
                syncVisuals51();
                return;
            }

            if (ph == PHASE_BRIDGES)
            {
                int hitE = graphRenderer.hitTestEdge(mouse);
                if (hitE >= 0)
                {
                    logic51->toggleEdge(hitE);
                    feedbackState2 = FEEDBACK_NONE;
                    syncVisuals51();
                    return;
                }
            }
            else if (ph == PHASE_CUTS)
            {
                int hitV = graphRenderer.hitTest(mouse);
                if (hitV >= 0)
                {
                    logic51->toggleVertex(hitV);
                    feedbackState2 = FEEDBACK_NONE;
                    syncVisuals51();
                    return;
                }
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_DIJKSTRA)
    {
        if (logic21 == nullptr || levelData == nullptr)
        {
            return;
        }

        if (logic21->getStatus() != STATUS_PLAYING)
        {
            int resAction = resultView.handleEvent(event, window);
            if (resAction == RESULT_RETRY)
            {
                startLevel(levelData, logic21);
            }
            else if (resAction == RESULT_BACK)
            {
                action = LEVEL_ACTION_BACK;
            }
            else if (resAction == RESULT_NEXT)
            {
                action = LEVEL_ACTION_NEXT;
            }
            return;
        }

        if (event.type == sf::Event::MouseMoved)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
            hoveredControl = -1;
            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        hoveredControl = i;
                        break;
                    }
                }
            }

            int hitV = graphRenderer.hitTest(mouse);
            if (hitV != graphRenderer.getHoveredVertex())
            {
                graphRenderer.setHoveredVertex(hitV);
                syncVisuals21();
            }
        }
        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));

            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        if (i == CTRL_RUN)
                        {
                            logic21->run();
                            feedbackState2 = FEEDBACK_NONE;
                            syncVisuals21();
                        }
                        else if (i == CTRL_STEP)
                        {
                            logic21->step();
                            feedbackState2 = FEEDBACK_CORRECT;
                            syncVisuals21();
                        }
                        else if (i == CTRL_RESTART)
                        {
                            startLevel(levelData, logic21);
                        }
                        else if (i == CTRL_BACK)
                        {
                            action = LEVEL_ACTION_BACK;
                        }
                        return;
                    }
                }
            }

            int hitV = graphRenderer.hitTest(mouse);
            if (hitV >= 0)
            {
                int res = logic21->pickVertex(hitV);
                feedbackState2 = (res == ANSWER_CORRECT) ? FEEDBACK_CORRECT : FEEDBACK_WRONG;
                syncVisuals21();
                return;
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_BELLMAN)
    {
        if (logic22 == nullptr || levelData == nullptr || levelDataTrap == nullptr)
        {
            return;
        }

        if (logic22->getStatus() != STATUS_PLAYING)
        {
            int resAction = resultView.handleEvent(event, window);
            if (resAction == RESULT_RETRY)
            {
                startLevel(levelData, levelDataTrap, logic22);
            }
            else if (resAction == RESULT_BACK)
            {
                action = LEVEL_ACTION_BACK;
            }
            else if (resAction == RESULT_NEXT)
            {
                action = LEVEL_ACTION_NEXT;
            }
            return;
        }

        int stg = logic22->getStage();
        if (event.type == sf::Event::MouseMoved)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));

            relaxHovered22 = (stg == STAGE_PASSES) && relaxButton22.getGlobalBounds().contains(mouse);
            skipHovered22 = (stg == STAGE_PASSES) && skipButton22.getGlobalBounds().contains(mouse);
            yesHovered22 = (stg == STAGE_QUESTION) && yesButton22.getGlobalBounds().contains(mouse);
            noHovered22 = (stg == STAGE_QUESTION) && noButton22.getGlobalBounds().contains(mouse);

            hoveredControl = -1;
            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        hoveredControl = i;
                        break;
                    }
                }
            }
        }
        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));

            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        if (i == CTRL_RUN)
                        {
                            logic22->run();
                            feedbackState2 = FEEDBACK_NONE;
                            syncVisuals22();
                        }
                        else if (i == CTRL_STEP)
                        {
                            logic22->step();
                            feedbackState2 = FEEDBACK_CORRECT;
                            syncVisuals22();
                        }
                        else if (i == CTRL_RESTART)
                        {
                            startLevel(levelData, levelDataTrap, logic22);
                        }
                        else if (i == CTRL_BACK)
                        {
                            action = LEVEL_ACTION_BACK;
                        }
                        return;
                    }
                }
            }

            if (stg == STAGE_PASSES)
            {
                if (relaxButton22.getGlobalBounds().contains(mouse))
                {
                    int res = logic22->decide(true);
                    feedbackState2 = (res == ANSWER_CORRECT) ? FEEDBACK_CORRECT : FEEDBACK_WRONG;
                    syncVisuals22();
                    return;
                }
                if (skipButton22.getGlobalBounds().contains(mouse))
                {
                    int res = logic22->decide(false);
                    feedbackState2 = (res == ANSWER_CORRECT) ? FEEDBACK_CORRECT : FEEDBACK_WRONG;
                    syncVisuals22();
                    return;
                }
            }
            else if (stg == STAGE_QUESTION)
            {
                if (yesButton22.getGlobalBounds().contains(mouse))
                {
                    int res = logic22->answerNegativeCycle(true);
                    feedbackState2 = (res == ANSWER_CORRECT) ? FEEDBACK_CORRECT : FEEDBACK_WRONG;
                    syncVisuals22();
                    return;
                }
                if (noButton22.getGlobalBounds().contains(mouse))
                {
                    int res = logic22->answerNegativeCycle(false);
                    feedbackState2 = (res == ANSWER_CORRECT) ? FEEDBACK_CORRECT : FEEDBACK_WRONG;
                    syncVisuals22();
                    return;
                }
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_TRAVERSAL)
    {
        if (logic12 == nullptr || levelData == nullptr)
        {
            return;
        }

        // If level finished (won or lost), route events to ResultView
        if (logic12->getStatus() != STATUS_PLAYING)
        {
            int resAction = resultView.handleEvent(event, window);
            if (resAction == RESULT_RETRY)
            {
                startLevel(levelData, logic12);
            }
            else if (resAction == RESULT_BACK)
            {
                action = LEVEL_ACTION_BACK;
            }
            else if (resAction == RESULT_NEXT)
            {
                action = LEVEL_ACTION_NEXT;
            }
            return;
        }

        int ph = logic12->getPhase();

        if (event.type == sf::Event::MouseMoved)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));

            submitHovered12 = (ph == PHASE_COMPONENTS) && submitButton12.getGlobalBounds().contains(mouse);
            yesHovered12 = (ph == PHASE_CYCLE && logic12->getCycleStage() == 0) && yesButton12.getGlobalBounds().contains(mouse);
            noHovered12 = (ph == PHASE_CYCLE && logic12->getCycleStage() == 0) && noButton12.getGlobalBounds().contains(mouse);

            hoveredControl = -1;
            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        hoveredControl = i;
                        break;
                    }
                }
            }

            if (ph == PHASE_CYCLE && logic12->getCycleStage() == 1)
            {
                graphRenderer.setHoveredVertex(-1);
                int hitE = graphRenderer.hitTestEdge(mouse);
                if (hitE != graphRenderer.getHoveredEdge())
                {
                    graphRenderer.setHoveredEdge(hitE);
                }
            }
            else
            {
                graphRenderer.setHoveredEdge(-1);
                int hitV = graphRenderer.hitTest(mouse);
                if (hitV != graphRenderer.getHoveredVertex())
                {
                    graphRenderer.setHoveredVertex(hitV);
                    syncVisuals12();
                }
            }
        }
        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));

            // Bottom control buttons: RUN, STEP, RESTART, BACK
            if (controlButtons != nullptr)
            {
                for (int i = 0; i < controlCount; i++)
                {
                    if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                    {
                        if (i == CTRL_RUN)
                        {
                            logic12->run();
                            feedbackState12 = FEEDBACK_NONE;
                            feedbackMessage12 = "";
                            syncVisuals12();
                        }
                        else if (i == CTRL_STEP)
                        {
                            logic12->step();
                            feedbackState12 = FEEDBACK_NONE;
                            feedbackMessage12 = "";
                            syncVisuals12();
                        }
                        else if (i == CTRL_RESTART)
                        {
                            startLevel(levelData, logic12);
                        }
                        else if (i == CTRL_BACK)
                        {
                            action = LEVEL_ACTION_BACK;
                        }
                        return;
                    }
                }
            }

            // Phase-specific state panel buttons
            if (ph == PHASE_COMPONENTS && submitButton12.getGlobalBounds().contains(mouse))
            {
                if (logic12->getSelectionCount() > 0)
                {
                    int prevPhase = logic12->getPhase();
                    int res = logic12->submitComponent();
                    if (res == ANSWER_CORRECT)
                    {
                        feedbackState12 = FEEDBACK_CORRECT;
                        if (logic12->getPhase() != prevPhase)
                        {
                            feedbackMessage12 = "OK - All groups found! Now check for a cycle.";
                        }
                        else
                        {
                            feedbackMessage12 = "OK - Connected group confirmed!";
                        }
                    }
                    else
                    {
                        feedbackState12 = FEEDBACK_WRONG;
                        feedbackMessage12 = "X - Not a complete connected group. Try again. (+1 heat)";
                    }
                    syncVisuals12();
                }
                return;
            }

            if (ph == PHASE_CYCLE && logic12->getCycleStage() == 0)
            {
                if (yesButton12.getGlobalBounds().contains(mouse))
                {
                    int res = logic12->answerCycleQuestion(true);
                    if (res == ANSWER_CORRECT)
                    {
                        feedbackState12 = FEEDBACK_CORRECT;
                        feedbackMessage12 = "OK - Yes, a cycle exists! Click one street on a cycle.";
                    }
                    else
                    {
                        feedbackState12 = FEEDBACK_WRONG;
                        feedbackMessage12 = "X - Not quite. Try again. (+1 heat)";
                    }
                    syncVisuals12();
                    return;
                }
                if (noButton12.getGlobalBounds().contains(mouse))
                {
                    int res = logic12->answerCycleQuestion(false);
                    if (res == ANSWER_CORRECT)
                    {
                        feedbackState12 = FEEDBACK_CORRECT;
                        feedbackMessage12 = "OK - Correct! There is no cycle.";
                    }
                    else
                    {
                        feedbackState12 = FEEDBACK_WRONG;
                        feedbackMessage12 = "X - Not quite. Try again. (+1 heat)";
                    }
                    syncVisuals12();
                    return;
                }
            }

            // Graph canvas clicks
            if (ph == PHASE_CYCLE && logic12->getCycleStage() == 1)
            {
                int hitE = graphRenderer.hitTestEdge(mouse);
                if (hitE >= 0)
                {
                    int res = logic12->pickEdge(hitE);
                    if (res == ANSWER_CORRECT)
                    {
                        feedbackState12 = FEEDBACK_CORRECT;
                        feedbackMessage12 = "OK - That street is part of a cycle!";
                    }
                    else
                    {
                        feedbackState12 = FEEDBACK_WRONG;
                        feedbackMessage12 = "X - That street is not on a cycle. Try again. (+1 heat)";
                    }
                    syncVisuals12();
                    return;
                }
            }
            else if (ph == PHASE_BFS || ph == PHASE_DFS || ph == PHASE_COMPONENTS)
            {
                int hitV = graphRenderer.hitTest(mouse);
                if (hitV >= 0)
                {
                    int prevPhase = logic12->getPhase();
                    int res = logic12->pickVertex(hitV);
                    if (prevPhase == PHASE_BFS || prevPhase == PHASE_DFS)
                    {
                        if (res == ANSWER_CORRECT)
                        {
                            if (logic12->getPhase() != prevPhase)
                            {
                                feedbackState12 = FEEDBACK_CORRECT;
                                if (prevPhase == PHASE_BFS)
                                {
                                    feedbackMessage12 = "OK - BFS finished! Starting DFS from the start district.";
                                }
                                else
                                {
                                    feedbackMessage12 = "OK - DFS finished! Select each connected group.";
                                }
                            }
                            else
                            {
                                feedbackState12 = FEEDBACK_NONE;
                                feedbackMessage12 = "";
                            }
                        }
                        else
                        {
                            feedbackState12 = FEEDBACK_WRONG;
                            feedbackMessage12 = "X - Not that one. Try again. (+1 heat)";
                        }
                    }
                    else if (prevPhase == PHASE_COMPONENTS)
                    {
                        if (feedbackState12 == FEEDBACK_WRONG)
                        {
                            feedbackState12 = FEEDBACK_NONE;
                            feedbackMessage12 = "";
                        }
                    }
                    syncVisuals12();
                    return;
                }
            }
        }
        return;
    }

    if (logic == nullptr || levelData == nullptr)
    {
        return;
    }

    // If level finished (won or lost), route events to ResultView
    if (logic->getStatus() != STATUS_PLAYING)
    {
        int resAction = resultView.handleEvent(event, window);
        if (resAction == RESULT_RETRY)
        {
            startLevel(levelData, logic);
        }
        else if (resAction == RESULT_BACK)
        {
            action = LEVEL_ACTION_BACK;
        }
        else if (resAction == RESULT_NEXT)
        {
            action = LEVEL_ACTION_NEXT;
        }
        return;
    }

    // Representation tabs
    repViewer.handleEvent(event, window);

    // QuestionBox controls
    int qResult = questionBox.handleEvent(event, window, logic);
    if (qResult == QBOX_NEXT_PRESSED)
    {
        if (logic->getStatus() == STATUS_PLAYING)
        {
            questionBox.loadQuestion(logic->getCurrentQuestionIndex(),
                logic->getQuestionCount(), logic->getCurrentQuestion(), levelData->getGraph());
        }
        syncVisuals();
        return;
    }
    else if (qResult != QBOX_NONE)
    {
        syncVisuals();
    }

    // Graph canvas hover & click (for neighbours selection and highlight inspection)
    if (event.type == sf::Event::MouseMoved)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
        int hit = graphRenderer.hitTest(mouse);
        if (hit != graphRenderer.getHoveredVertex())
        {
            graphRenderer.setHoveredVertex(hit);
            syncVisuals();
        }

        hoveredControl = -1;
        if (controlButtons != nullptr)
        {
            for (int i = 0; i < controlCount; i++)
            {
                if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                {
                    hoveredControl = i;
                    break;
                }
            }
        }
    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));

        int hit = graphRenderer.hitTest(mouse);
        if (hit >= 0)
        {
            logic->toggleVertex(hit);
            if (questionBox.getFeedbackState() == FEEDBACK_WRONG)
            {
                questionBox.clearFeedback();
            }
            syncVisuals();
            return;
        }

        if (controlButtons != nullptr)
        {
            for (int i = 0; i < controlCount; i++)
            {
                if (controlEnabled[i] && controlButtons[i].getGlobalBounds().contains(mouse))
                {
                    if (i == CTRL_RESTART)
                    {
                        startLevel(levelData, logic);
                    }
                    else if (i == CTRL_BACK)
                    {
                        action = LEVEL_ACTION_BACK;
                    }
                    break;
                }
            }
        }
    }
}

void LevelScreen::update()
{
    if (hasError)
    {
        return;
    }

    if (currentLevelKind == LEVEL_KRUSKAL)
    {
        if (logic31 == nullptr) return;
        if (logic31->getStatus() != STATUS_PLAYING && !resultPopulated)
        {
            resultView.populate(logic31);
            resultView.setNextLevelAvailable(logic31->getStatus() == STATUS_WON && logic31->getStars() >= 1);
            resultPopulated = true;
            if (logic31->getStatus() == STATUS_WON)
            {
                completedThisSession = true;
                int earned = logic31->getStars();
                if (earned > bestStarsEarned) bestStarsEarned = earned;
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_PRIM)
    {
        if (logic32 == nullptr) return;
        if (logic32->getStatus() != STATUS_PLAYING && !resultPopulated)
        {
            resultView.populate(logic32);
            resultView.setNextLevelAvailable(logic32->getStatus() == STATUS_WON && logic32->getStars() >= 1);
            resultPopulated = true;
            if (logic32->getStatus() == STATUS_WON)
            {
                completedThisSession = true;
                int earned = logic32->getStars();
                if (earned > bestStarsEarned) bestStarsEarned = earned;
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_KAHN)
    {
        if (logic41 == nullptr) return;
        if (logic41->getStatus() != STATUS_PLAYING && !resultPopulated)
        {
            resultView.populate(logic41);
            resultView.setNextLevelAvailable(logic41->getStatus() == STATUS_WON && logic41->getStars() >= 1);
            resultPopulated = true;
            if (logic41->getStatus() == STATUS_WON)
            {
                completedThisSession = true;
                int earned = logic41->getStars();
                if (earned > bestStarsEarned) bestStarsEarned = earned;
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_BIPARTITE)
    {
        if (logic42 == nullptr) return;
        if (logic42->getStatus() != STATUS_PLAYING && !resultPopulated)
        {
            resultView.populate(logic42);
            resultView.setNextLevelAvailable(logic42->getStatus() == STATUS_WON && logic42->getStars() >= 1);
            resultPopulated = true;
            if (logic42->getStatus() == STATUS_WON)
            {
                completedThisSession = true;
                int earned = logic42->getStars();
                if (earned > bestStarsEarned) bestStarsEarned = earned;
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_MAXFLOW)
    {
        if (logic52 == nullptr)
        {
            return;
        }
        if (logic52->getStatus() != STATUS_PLAYING && !resultPopulated)
        {
            resultView.populate(logic52);
            resultView.setNextLevelAvailable(false);
            resultPopulated = true;
            if (logic52->getStatus() == STATUS_WON)
            {
                completedThisSession = true;
                int earned = logic52->getStars();
                if (earned > bestStarsEarned)
                {
                    bestStarsEarned = earned;
                }
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_CUTPOINTS)
    {
        if (logic51 == nullptr)
        {
            return;
        }
        if (logic51->getStatus() != STATUS_PLAYING && !resultPopulated)
        {
            resultView.populate(logic51);
            resultView.setNextLevelAvailable(logic51->getStatus() == STATUS_WON && logic51->getStars() >= 1);
            resultPopulated = true;
            if (logic51->getStatus() == STATUS_WON)
            {
                completedThisSession = true;
                int earned = logic51->getStars();
                if (earned > bestStarsEarned)
                {
                    bestStarsEarned = earned;
                }
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_DIJKSTRA)
    {
        if (logic21 == nullptr)
        {
            return;
        }
        if (logic21->getStatus() != STATUS_PLAYING && !resultPopulated)
        {
            resultView.populate(logic21);
            resultView.setNextLevelAvailable(logic21->getStatus() == STATUS_WON && logic21->getStars() >= 1);
            resultPopulated = true;
            if (logic21->getStatus() == STATUS_WON)
            {
                completedThisSession = true;
                int earned = logic21->getStars();
                if (earned > bestStarsEarned)
                {
                    bestStarsEarned = earned;
                }
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_BELLMAN)
    {
        if (logic22 == nullptr)
        {
            return;
        }
        if (logic22->getStatus() != STATUS_PLAYING && !resultPopulated)
        {
            resultView.populate(logic22);
            resultView.setNextLevelAvailable(logic22->getStatus() == STATUS_WON && logic22->getStars() >= 1);
            resultPopulated = true;
            if (logic22->getStatus() == STATUS_WON)
            {
                completedThisSession = true;
                int earned = logic22->getStars();
                if (earned > bestStarsEarned)
                {
                    bestStarsEarned = earned;
                }
            }
        }
        return;
    }

    if (currentLevelKind == LEVEL_TRAVERSAL)
    {
        if (logic12 == nullptr)
        {
            return;
        }
        if (logic12->getStatus() != STATUS_PLAYING && !resultPopulated)
        {
            resultView.populate(logic12);
            resultView.setNextLevelAvailable(logic12->getStatus() == STATUS_WON && logic12->getStars() >= 1);
            resultPopulated = true;
            if (logic12->getStatus() == STATUS_WON)
            {
                completedThisSession = true;
                int earned = logic12->getStars();
                if (earned > bestStarsEarned)
                {
                    bestStarsEarned = earned;
                }
            }
        }
        return;
    }

    if (logic == nullptr)
    {
        return;
    }

    if (logic->getStatus() != STATUS_PLAYING && !resultPopulated)
    {
        resultView.populate(logic);
        resultView.setNextLevelAvailable(logic->getStatus() == STATUS_WON && logic->getStars() >= 1);
        resultPopulated = true;
        if (logic->getStatus() == STATUS_WON)
        {
            completedThisSession = true;
            int earned = logic->getStars();
            if (earned > bestStarsEarned)
            {
                bestStarsEarned = earned;
            }
        }
    }
}

// draw top HUD bar with title, objective, and progress
void LevelScreen::drawTopBar(sf::RenderWindow& window) const
{
    sf::RectangleShape bar(sf::Vector2f(topBarW, topBarH));
    bar.setPosition(topBarX, topBarY);
    bar.setFillColor(sf::Color(10, 5, 7, 145));
    bar.setOutlineThickness(1.8f);
    bar.setOutlineColor(sf::Color(226, 30, 24, 195));
    window.draw(bar);

    // Left crimson structural accent strip
    sf::RectangleShape accent(sf::Vector2f(5.0f, topBarH - 8.0f));
    accent.setPosition(topBarX + 4.0f, topBarY + 4.0f);
    accent.setFillColor(sf::Color(226, 30, 24));
    window.draw(accent);

    string lvlId = (levelData != nullptr) ? levelData->getId() : "1.1";
    string lvlTitle = (levelData != nullptr) ? levelData->getTitle() : "MAP THE CITY";
    string lvlObj = (levelData != nullptr) ? levelData->getObjective() : "";

    sf::Text title;
    title.setFont(font);
    title.setString("LEVEL " + lvlId + "  |  " + lvlTitle);
    unsigned int tSize = (unsigned int)(topBarH * 0.44f);
    if (tSize < 20) tSize = 20;
    if (tSize > 34) tSize = 34;
    title.setCharacterSize(tSize);
    title.setLetterSpacing(3.5f);
    title.setFillColor(sf::Color(246, 240, 234));
    title.setPosition(topBarX + 20.0f, topBarY + topBarH * 0.08f);
    window.draw(title);

    sf::Text obj;
    obj.setFont(font);
    obj.setString("OBJECTIVE: " + lvlObj);
    unsigned int oSize = (unsigned int)(topBarH * 0.27f);
    if (oSize < 14) oSize = 14;
    if (oSize > 21) oSize = 21;
    obj.setCharacterSize(oSize);
    obj.setLetterSpacing(1.5f);
    obj.setFillColor(sf::Color(215, 200, 195));
    obj.setPosition(topBarX + 20.0f, topBarY + topBarH * 0.56f);
    window.draw(obj);

    if (currentLevelKind == LEVEL_QUIZ && logic != nullptr && logic->getQuestionCount() > 0)
    {
        int solvedCount = 0;
        for (int i = 0; i < logic->getQuestionCount(); i++)
        {
            if (logic->isQuestionSolved(i))
            {
                solvedCount++;
            }
        }
        sf::Text prog;
        prog.setFont(font);
        prog.setString("SOLVED: " + to_string(solvedCount) + " / " + to_string(logic->getQuestionCount()));
        prog.setCharacterSize(oSize + 2);
        prog.setLetterSpacing(2.5f);
        prog.setFillColor(sf::Color(250, 208, 72));
        sf::FloatRect pb = prog.getLocalBounds();
        prog.setOrigin(pb.left + pb.width, pb.top + pb.height / 2.0f);
        prog.setPosition(topBarX + topBarW - 20.0f, topBarY + topBarH / 2.0f);
        window.draw(prog);
    }
    else if (currentLevelKind == LEVEL_TRAVERSAL && logic12 != nullptr)
    {
        int ph = logic12->getPhase();
        string phaseName = "BFS";
        if (ph == PHASE_DFS) phaseName = "DFS";
        else if (ph == PHASE_COMPONENTS) phaseName = "COMPONENTS";
        else if (ph == PHASE_CYCLE) phaseName = "CYCLE CHECK";

        sf::Text prog;
        prog.setFont(font);
        prog.setString("PHASE " + to_string(ph + 1) + " OF 4: " + phaseName);
        prog.setCharacterSize(oSize + 2);
        prog.setLetterSpacing(2.5f);
        prog.setFillColor(sf::Color(250, 208, 72));
        sf::FloatRect pb = prog.getLocalBounds();
        prog.setOrigin(pb.left + pb.width, pb.top + pb.height / 2.0f);
        prog.setPosition(topBarX + topBarW - 20.0f, topBarY + topBarH / 2.0f);
        window.draw(prog);
    }
    else if (currentLevelKind == LEVEL_DIJKSTRA && logic21 != nullptr)
    {
        string statusStr = (logic21->getPhase() == PHASE_DIJKSTRA)
            ? "PHASE 1 OF 2: DIJKSTRA"
            : ("PHASE 2 OF 2: ESCAPE ROUTE  |  COST: " + to_string(logic21->getRouteCost()));

        sf::Text prog;
        prog.setFont(font);
        prog.setString(statusStr);
        prog.setCharacterSize(oSize + 2);
        prog.setLetterSpacing(2.5f);
        prog.setFillColor(sf::Color(250, 208, 72));
        sf::FloatRect pb = prog.getLocalBounds();
        prog.setOrigin(pb.left + pb.width, pb.top + pb.height / 2.0f);
        prog.setPosition(topBarX + topBarW - 20.0f, topBarY + topBarH / 2.0f);
        window.draw(prog);
    }
    else if (currentLevelKind == LEVEL_BELLMAN && logic22 != nullptr)
    {
        string roundStr = (logic22->getRound() == 0) ? "ROUND A OF 2" : "ROUND B OF 2";
        string passStr = logic22->isFinalCheckPass()
            ? "FINAL CHECK PASS"
            : ("PASS " + to_string(logic22->getPassNumber()) + " OF " + to_string(logic22->getTotalPasses()));

        sf::Text prog;
        prog.setFont(font);
        prog.setString(roundStr + "  |  " + passStr);
        prog.setCharacterSize(oSize + 2);
        prog.setLetterSpacing(2.5f);
        prog.setFillColor(sf::Color(250, 208, 72));
        sf::FloatRect pb = prog.getLocalBounds();
        prog.setOrigin(pb.left + pb.width, pb.top + pb.height / 2.0f);
        prog.setPosition(topBarX + topBarW - 20.0f, topBarY + topBarH / 2.0f);
        window.draw(prog);
    }
    else if (currentLevelKind == LEVEL_KRUSKAL && logic31 != nullptr && logic31->getGraph() != nullptr)
    {
        int V = logic31->getGraph()->getVertexCount();
        sf::Text prog;
        prog.setFont(font);
        prog.setString("MST: " + to_string(logic31->getAcceptedCount()) + " / " + to_string(V > 0 ? V - 1 : 0) +
            " EDGES  |  WEIGHT: " + to_string(logic31->getTotalWeight()));
        prog.setCharacterSize(oSize + 2);
        prog.setLetterSpacing(2.5f);
        prog.setFillColor(sf::Color(250, 208, 72));
        sf::FloatRect pb = prog.getLocalBounds();
        prog.setOrigin(pb.left + pb.width, pb.top + pb.height / 2.0f);
        prog.setPosition(topBarX + topBarW - 20.0f, topBarY + topBarH / 2.0f);
        window.draw(prog);
    }
    else if (currentLevelKind == LEVEL_PRIM && logic32 != nullptr && logic32->getGraph() != nullptr)
    {
        int V = logic32->getGraph()->getVertexCount();
        sf::Text prog;
        prog.setFont(font);
        prog.setString("TREE: " + to_string(logic32->getTreeSize()) + " / " + to_string(V) +
            " NODES  |  WEIGHT: " + to_string(logic32->getTotalWeight()));
        prog.setCharacterSize(oSize + 2);
        prog.setLetterSpacing(2.5f);
        prog.setFillColor(sf::Color(250, 208, 72));
        sf::FloatRect pb = prog.getLocalBounds();
        prog.setOrigin(pb.left + pb.width, pb.top + pb.height / 2.0f);
        prog.setPosition(topBarX + topBarW - 20.0f, topBarY + topBarH / 2.0f);
        window.draw(prog);
    }
    else if (currentLevelKind == LEVEL_KAHN && logic41 != nullptr && logic41->getCurrentGraph() != nullptr)
    {
        int V = logic41->getCurrentGraph()->getVertexCount();
        string roundStr = (logic41->getRound() == 0) ? "ROUND A OF 2" : "ROUND B OF 2";
        sf::Text prog;
        prog.setFont(font);
        prog.setString(roundStr + "  |  PLACED: " + to_string(logic41->getPlacedCount()) + " / " + to_string(V));
        prog.setCharacterSize(oSize + 2);
        prog.setLetterSpacing(2.5f);
        prog.setFillColor(sf::Color(250, 208, 72));
        sf::FloatRect pb = prog.getLocalBounds();
        prog.setOrigin(pb.left + pb.width, pb.top + pb.height / 2.0f);
        prog.setPosition(topBarX + topBarW - 20.0f, topBarY + topBarH / 2.0f);
        window.draw(prog);
    }
    else if (currentLevelKind == LEVEL_BIPARTITE && logic42 != nullptr && logic42->getCurrentGraph() != nullptr)
    {
        int V = logic42->getCurrentGraph()->getVertexCount();
        string roundStr = (logic42->getRound() == 0) ? "ROUND A OF 2" : "ROUND B OF 2";
        sf::Text prog;
        prog.setFont(font);
        prog.setString(roundStr + "  |  ASSIGNED: " + to_string(logic42->getColoredCount()) + " / " + to_string(V));
        prog.setCharacterSize(oSize + 2);
        prog.setLetterSpacing(2.5f);
        prog.setFillColor(sf::Color(250, 208, 72));
        sf::FloatRect pb = prog.getLocalBounds();
        prog.setOrigin(pb.left + pb.width, pb.top + pb.height / 2.0f);
        prog.setPosition(topBarX + topBarW - 20.0f, topBarY + topBarH / 2.0f);
        window.draw(prog);
    }
}

// draw phase banner strip for level 2.1
void LevelScreen::drawPhaseBanner21(sf::RenderWindow& window) const
{
    if (logic21 == nullptr)
    {
        return;
    }

    sf::RectangleShape bar(sf::Vector2f(phaseBarW, phaseBarH));
    bar.setPosition(phaseBarX, phaseBarY);
    bar.setFillColor(sf::Color(10, 5, 7, 145));
    bar.setOutlineThickness(1.6f);
    bar.setOutlineColor(sf::Color(226, 30, 24, 195));
    window.draw(bar);

    string line = (logic21->getPhase() == PHASE_DIJKSTRA)
        ? "DIJKSTRA: click the unsettled district with the smallest distance so far. The game then updates its neighbours."
        : "ESCAPE: drive from Vault District to Airfield. Each street adds its cost to your heat. Use the table to choose the cheapest route.";

    sf::Text txt;
    txt.setFont(font);
    txt.setString(line);
    unsigned int pSize = (unsigned int)(phaseBarH * 0.48f);
    if (pSize < 14) pSize = 14;
    if (pSize > 21) pSize = 21;
    txt.setCharacterSize(pSize);
    txt.setLetterSpacing(1.2f);
    txt.setFillColor(sf::Color(255, 228, 140));

    sf::FloatRect tb = txt.getLocalBounds();
    float maxW = phaseBarW - 28.0f;
    if (tb.width > maxW && tb.width > 1.0f)
    {
        unsigned int shrunk = (unsigned int)((float)pSize * (maxW / tb.width));
        if (shrunk < 11) shrunk = 11;
        txt.setCharacterSize(shrunk);
        tb = txt.getLocalBounds();
    }
    txt.setOrigin(tb.left, tb.top + tb.height / 2.0f);
    txt.setPosition(phaseBarX + 14.0f, phaseBarY + phaseBarH / 2.0f);
    window.draw(txt);
}

// draw phase banner strip for level 2.2
void LevelScreen::drawPhaseBanner22(sf::RenderWindow& window) const
{
    if (logic22 == nullptr)
    {
        return;
    }

    sf::RectangleShape bar(sf::Vector2f(phaseBarW, phaseBarH));
    bar.setPosition(phaseBarX, phaseBarY);
    bar.setFillColor(sf::Color(10, 5, 7, 145));
    bar.setOutlineThickness(1.6f);
    bar.setOutlineColor(sf::Color(226, 30, 24, 195));
    window.draw(bar);

    string roundStr = (logic22->getRound() == 0) ? "ROUND A of 2" : "ROUND B of 2";
    string passStr = logic22->isFinalCheckPass()
        ? "FINAL CHECK PASS"
        : ("PASS " + to_string(logic22->getPassNumber()) + " of " + to_string(logic22->getTotalPasses()));

    string instruction = (logic22->getStage() == STAGE_PASSES)
        ? "Look at the highlighted street. Would travelling it give a cheaper route to its destination? Press RELAX if yes, SKIP if no."
        : "Can any street still be relaxed? Is there a reachable negative cycle?";

    sf::Text txt;
    txt.setFont(font);
    txt.setString(roundStr + "  |  " + passStr + "  |  " + instruction);
    unsigned int pSize = (unsigned int)(phaseBarH * 0.46f);
    if (pSize < 13) pSize = 13;
    if (pSize > 20) pSize = 20;
    txt.setCharacterSize(pSize);
    txt.setLetterSpacing(1.1f);
    txt.setFillColor(sf::Color(255, 228, 140));

    sf::FloatRect tb = txt.getLocalBounds();
    float maxW = phaseBarW - 28.0f;
    if (tb.width > maxW && tb.width > 1.0f)
    {
        unsigned int shrunk = (unsigned int)((float)pSize * (maxW / tb.width));
        if (shrunk < 10) shrunk = 10;
        txt.setCharacterSize(shrunk);
        tb = txt.getLocalBounds();
    }
    txt.setOrigin(tb.left, tb.top + tb.height / 2.0f);
    txt.setPosition(phaseBarX + 14.0f, phaseBarY + phaseBarH / 2.0f);
    window.draw(txt);
}

// draw phase banner strip for level 1.2
void LevelScreen::drawPhaseBanner12(sf::RenderWindow& window) const
{
    if (logic12 == nullptr || levelData == nullptr || levelData->getGraph() == nullptr)
    {
        return;
    }

    sf::RectangleShape bar(sf::Vector2f(phaseBarW, phaseBarH));
    bar.setPosition(phaseBarX, phaseBarY);
    bar.setFillColor(sf::Color(10, 5, 7, 145));
    bar.setOutlineThickness(1.6f);
    bar.setOutlineColor(sf::Color(226, 30, 24, 195));
    window.draw(bar);

    Graph* graph = levelData->getGraph();
    string startName = graph->getVertex(logic12->getStartVertex()).label;
    int ph = logic12->getPhase();

    string phaseTag = "";
    string instruction = "";
    if (ph == PHASE_BFS)
    {
        phaseTag = "PHASE 1 OF 4: BFS  |  ";
        instruction = "BFS from " + startName + ". Click the next district that BFS discovers (nearest first, in the order shown in the list).";
    }
    else if (ph == PHASE_DFS)
    {
        phaseTag = "PHASE 2 OF 4: DFS  |  ";
        instruction = "DFS from " + startName + ". Click the next district DFS visits (go as deep as possible, then backtrack).";
    }
    else if (ph == PHASE_COMPONENTS)
    {
        phaseTag = "PHASE 3 OF 4: CONNECTED COMPONENTS  |  ";
        instruction = "Select every district of one connected group, then press SUBMIT. Repeat until all groups are found.";
    }
    else
    {
        phaseTag = "PHASE 4 OF 4: CYCLE CHECK  |  ";
        if (logic12->getCycleStage() == 0)
        {
            instruction = "Is there a cycle? Answer YES or NO. Then click one street that is part of a cycle.";
        }
        else
        {
            instruction = "Click one street (edge) on the map that is part of a cycle.";
        }
    }

    sf::Text txt;
    txt.setFont(font);
    txt.setString(phaseTag + instruction);
    unsigned int pSize = (unsigned int)(phaseBarH * 0.48f);
    if (pSize < 14) pSize = 14;
    if (pSize > 21) pSize = 21;
    txt.setCharacterSize(pSize);
    txt.setLetterSpacing(1.3f);
    txt.setFillColor(sf::Color(255, 228, 140));

    sf::FloatRect tb = txt.getLocalBounds();
    float maxW = phaseBarW - 28.0f;
    if (tb.width > maxW && tb.width > 1.0f)
    {
        unsigned int shrunk = (unsigned int)((float)pSize * (maxW / tb.width));
        if (shrunk < 11) shrunk = 11;
        txt.setCharacterSize(shrunk);
        tb = txt.getLocalBounds();
    }
    txt.setOrigin(tb.left, tb.top + tb.height / 2.0f);
    txt.setPosition(phaseBarX + 14.0f, phaseBarY + phaseBarH / 2.0f);
    window.draw(txt);
}

// draw right-side state panel, buttons, and feedback for level 1.2
void LevelScreen::drawStatePanel12(sf::RenderWindow& window) const
{
    sf::RectangleShape panel(sf::Vector2f(statePanelW, statePanelH));
    panel.setPosition(statePanelX, statePanelY);
    panel.setFillColor(sf::Color(10, 6, 8, 148));
    panel.setOutlineThickness(1.8f);
    panel.setOutlineColor(sf::Color(200, 26, 24, 195));
    window.draw(panel);

    if (logic12 == nullptr || levelData == nullptr || levelData->getGraph() == nullptr)
    {
        return;
    }

    Graph* graph = levelData->getGraph();
    float pad = 14.0f;
    float innerW = statePanelW - 2.0f * pad;
    int ph = logic12->getPhase();

    unsigned int hdrSize = (unsigned int)(statePanelH * 0.100f);
    if (hdrSize < 20) hdrSize = 20;
    if (hdrSize > 26) hdrSize = 26;

    unsigned int bodySize = (unsigned int)(statePanelH * 0.085f);
    if (bodySize < 18) bodySize = 18;
    if (bodySize > 23) bodySize = 23;

    if (ph == PHASE_BFS || ph == PHASE_DFS)
    {
        bool isBfs = (ph == PHASE_BFS);
        sf::Text hdr;
        hdr.setFont(font);
        hdr.setString(isBfs ? "QUEUE (FRONT ON THE LEFT)" : "STACK (TOP ON THE RIGHT, HIGHLIGHTED)");
        hdr.setCharacterSize(hdrSize);
        hdr.setLetterSpacing(2.2f);
        hdr.setFillColor(sf::Color(226, 30, 24));
        hdr.setPosition(statePanelX + pad, statePanelY + 8.0f);
        window.draw(hdr);

        // Draw queue or stack slots as horizontal boxes
        int itemCount = isBfs ? logic12->getQueueCount() : logic12->getStackCount();
        float slotTop = statePanelY + 14.0f + (float)hdrSize * 1.25f;
        float slotH = statePanelH * 0.22f;
        if (slotH < 34.0f) slotH = 34.0f;
        if (slotH > 48.0f) slotH = 48.0f;

        if (itemCount == 0)
        {
            sf::Text emptyTxt;
            emptyTxt.setFont(font);
            emptyTxt.setString("(empty)");
            emptyTxt.setCharacterSize(bodySize);
            emptyTxt.setFillColor(sf::Color(180, 174, 170));
            emptyTxt.setPosition(statePanelX + pad, slotTop + 8.0f);
            window.draw(emptyTxt);
        }
        else
        {
            float gap = 8.0f;
            float slotW = (innerW - gap * (float)(itemCount - 1)) / (float)itemCount;
            if (slotW > 135.0f) slotW = 135.0f;

            for (int i = 0; i < itemCount; i++)
            {
                int vid = isBfs ? logic12->getQueueItem(i) : logic12->getStackItem(i);
                bool isActiveEnd = isBfs ? (i == 0) : (i == itemCount - 1);

                float sx = statePanelX + pad + (float)i * (slotW + gap);
                sf::RectangleShape box(sf::Vector2f(slotW, slotH));
                box.setPosition(sx, slotTop);
                if (isActiveEnd)
                {
                    box.setFillColor(sf::Color(175, 130, 22, 220));
                    box.setOutlineThickness(2.2f);
                    box.setOutlineColor(sf::Color(255, 215, 80));
                }
                else
                {
                    box.setFillColor(sf::Color(35, 95, 168, 200));
                    box.setOutlineThickness(1.5f);
                    box.setOutlineColor(sf::Color(120, 195, 255));
                }
                window.draw(box);

                string tag = isActiveEnd ? (isBfs ? "FRONT: " : "TOP: ") : "";
                string labelStr = tag + graph->getVertex(vid).label + " (" + to_string(vid) + ")";
                sf::Text itemTxt;
                itemTxt.setFont(font);
                itemTxt.setString(labelStr);
                unsigned int iSize = (unsigned int)(slotH * 0.44f);
                if (iSize < 12) iSize = 12;
                if (iSize > 17) iSize = 17;
                itemTxt.setCharacterSize(iSize);
                itemTxt.setLetterSpacing(1.0f);
                itemTxt.setFillColor(sf::Color(250, 246, 240));

                sf::FloatRect ib = itemTxt.getLocalBounds();
                if (ib.width > slotW - 10.0f && ib.width > 1.0f)
                {
                    unsigned int shrunk = (unsigned int)((float)iSize * ((slotW - 10.0f) / ib.width));
                    if (shrunk < 10) shrunk = 10;
                    itemTxt.setCharacterSize(shrunk);
                }
                centerText(itemTxt, sx + slotW / 2.0f, slotTop + slotH / 2.0f);
                window.draw(itemTxt);
            }
        }

        // Visited order so far
        float orderTop = slotTop + slotH + 12.0f;
        string orderLine = "VISITED ORDER SO FAR: ";
        int pCount = logic12->getPlayerOrderCount();
        for (int i = 0; i < pCount; i++)
        {
            int vid = logic12->getPlayerOrderItem(i);
            if (i > 0) orderLine += " -> ";
            orderLine += graph->getVertex(vid).label + " (" + to_string(vid) + ")";
        }
        float orderBot = orderTop;
        drawWrappedText(window, orderLine, statePanelX + pad, orderTop, innerW, bodySize, sf::Color(240, 234, 228), orderBot);

        // Current district reminder or wrong/correct feedback strip at the bottom
        float fbH = 38.0f;
        float fbY = statePanelY + statePanelH - pad - fbH;
        if (feedbackState12 != FEEDBACK_NONE && feedbackMessage12 != "")
        {
            sf::RectangleShape fbBox(sf::Vector2f(innerW, fbH));
            fbBox.setPosition(statePanelX + pad, fbY);
            if (feedbackState12 == FEEDBACK_CORRECT)
            {
                fbBox.setFillColor(sf::Color(20, 78, 40, 220));
                fbBox.setOutlineThickness(1.6f);
                fbBox.setOutlineColor(sf::Color(92, 235, 132));
            }
            else
            {
                fbBox.setFillColor(sf::Color(105, 16, 20, 220));
                fbBox.setOutlineThickness(1.6f);
                fbBox.setOutlineColor(sf::Color(255, 92, 92));
            }
            window.draw(fbBox);

            float dummyY = 0.0f;
            drawWrappedText(window, feedbackMessage12, statePanelX + pad + 10.0f, fbY + 8.0f,
                innerW - 20.0f, bodySize, sf::Color(250, 246, 240), dummyY);
        }
        else
        {
            int curV = logic12->getCurrentVertex();
            if (curV >= 0)
            {
                string tip = "CHECKING NEIGHBOURS OF: " + graph->getVertex(curV).label + " (" + to_string(curV) + ") - see highlighted row above.";
                float dummyY = 0.0f;
                drawWrappedText(window, tip, statePanelX + pad, fbY + 6.0f, innerW, bodySize, sf::Color(255, 222, 130), dummyY);
            }
        }
    }
    else if (ph == PHASE_COMPONENTS)
    {
        sf::Text hdr;
        hdr.setFont(font);
        hdr.setString("CONNECTED GROUPS FOUND: " + to_string(logic12->getFoundComponentCount()) +
            " / " + to_string(logic12->getTotalComponentCount()));
        hdr.setCharacterSize(hdrSize);
        hdr.setLetterSpacing(2.2f);
        hdr.setFillColor(sf::Color(226, 30, 24));
        hdr.setPosition(statePanelX + pad, statePanelY + 8.0f);
        window.draw(hdr);

        float curY = statePanelY + 14.0f + (float)hdrSize * 1.25f;
        int totalC = logic12->getTotalComponentCount();
        int V = graph->getVertexCount();
        bool anyFound = false;

        for (int c = 0; c < totalC; c++)
        {
            if (!logic12->isComponentFound(c))
            {
                continue;
            }
            anyFound = true;
            char letter = '\0';
            string members = "";
            for (int v = 0; v < V; v++)
            {
                if (logic12->getVertexComponentId(v) == c)
                {
                    if (letter == '\0') letter = logic12->getVertexFoundLetter(v);
                    if (members != "") members += ", ";
                    members += graph->getVertex(v).label + " (" + to_string(v) + ")";
                }
            }
            string grpLine = "GROUP ";
            grpLine += letter;
            grpLine += ": " + members;
            drawWrappedText(window, grpLine, statePanelX + pad, curY, innerW, bodySize, sf::Color(115, 238, 150), curY);
        }

        if (!anyFound)
        {
            drawWrappedText(window, "No groups confirmed yet. Click all districts of one group on the map, then press SUBMIT.",
                statePanelX + pad, curY, innerW, bodySize, sf::Color(215, 206, 200), curY);
        }

        // Current selection box
        string selLine = "CURRENT SELECTION: ";
        int selC = logic12->getSelectionCount();
        if (selC == 0)
        {
            selLine += "(none selected)";
        }
        else
        {
            for (int i = 0; i < selC; i++)
            {
                if (i > 0) selLine += ", ";
                int vid = logic12->getSelectedVertex(i);
                selLine += graph->getVertex(vid).label + " (" + to_string(vid) + ")";
            }
        }
        float dummyY = 0.0f;
        drawWrappedText(window, selLine, statePanelX + pad, curY + 8.0f, innerW, bodySize, sf::Color(255, 224, 120), dummyY);

        // Feedback strip beside SUBMIT
        float subLeft = submitButton12.getPosition().x;
        float subTop = submitButton12.getPosition().y;
        float subH = submitButton12.getSize().y;

        if (feedbackState12 != FEEDBACK_NONE && feedbackMessage12 != "")
        {
            float fbW = subLeft - (statePanelX + pad) - 10.0f;
            sf::RectangleShape fbBox(sf::Vector2f(fbW, subH + 8.0f));
            fbBox.setPosition(statePanelX + pad, subTop - 4.0f);
            if (feedbackState12 == FEEDBACK_CORRECT)
            {
                fbBox.setFillColor(sf::Color(20, 78, 40, 220));
                fbBox.setOutlineThickness(1.6f);
                fbBox.setOutlineColor(sf::Color(92, 235, 132));
            }
            else
            {
                fbBox.setFillColor(sf::Color(105, 16, 20, 220));
                fbBox.setOutlineThickness(1.6f);
                fbBox.setOutlineColor(sf::Color(255, 92, 92));
            }
            window.draw(fbBox);

            unsigned int fSize = (bodySize > 2) ? (bodySize - 2) : 12;
            drawWrappedText(window, feedbackMessage12, statePanelX + pad + 8.0f, subTop + 2.0f,
                fbW - 16.0f, fSize, sf::Color(250, 246, 240), dummyY);
        }

        // SUBMIT button
        sf::RectangleShape sBtn = submitButton12;
        sf::Text sTxt = submitButtonText12;
        bool canSubmit = (logic12->getSelectionCount() > 0);
        if (canSubmit)
        {
            sBtn.setFillColor(submitHovered12 ? sf::Color(195, 18, 20, 245) : sf::Color(135, 12, 16, 235));
            sBtn.setOutlineThickness(2.0f);
            sBtn.setOutlineColor(submitHovered12 ? sf::Color(255, 210, 80) : sf::Color(235, 42, 34));
            sTxt.setFillColor(sf::Color(248, 244, 238));
        }
        else
        {
            sBtn.setFillColor(sf::Color(38, 34, 36, 200));
            sBtn.setOutlineThickness(1.2f);
            sBtn.setOutlineColor(sf::Color(100, 96, 98, 160));
            sTxt.setFillColor(sf::Color(135, 130, 128));
        }
        window.draw(sBtn);
        window.draw(sTxt);
    }
    else if (ph == PHASE_CYCLE)
    {
        sf::Text hdr;
        hdr.setFont(font);
        hdr.setString("CYCLE CHECK");
        hdr.setCharacterSize(hdrSize);
        hdr.setLetterSpacing(2.5f);
        hdr.setFillColor(sf::Color(226, 30, 24));
        hdr.setPosition(statePanelX + pad, statePanelY + 8.0f);
        window.draw(hdr);

        float curY = statePanelY + 14.0f + (float)hdrSize * 1.25f;

        if (logic12->getCycleStage() == 0)
        {
            drawWrappedText(window, "Does this graph contain a cycle (a closed loop of streets)?",
                statePanelX + pad, curY, innerW, bodySize + 1, sf::Color(246, 240, 234), curY);

            sf::RectangleShape yBtn = yesButton12;
            sf::Text yTxt = yesButtonText12;
            yBtn.setFillColor(yesHovered12 ? sf::Color(195, 18, 20, 245) : sf::Color(120, 12, 16, 225));
            yBtn.setOutlineThickness(yesHovered12 ? 2.2f : 1.6f);
            yBtn.setOutlineColor(yesHovered12 ? sf::Color(255, 210, 80) : sf::Color(226, 30, 24));
            yTxt.setFillColor(sf::Color(250, 246, 240));
            window.draw(yBtn);
            window.draw(yTxt);

            sf::RectangleShape nBtn = noButton12;
            sf::Text nTxt = noButtonText12;
            nBtn.setFillColor(noHovered12 ? sf::Color(195, 18, 20, 245) : sf::Color(120, 12, 16, 225));
            nBtn.setOutlineThickness(noHovered12 ? 2.2f : 1.6f);
            nBtn.setOutlineColor(noHovered12 ? sf::Color(255, 210, 80) : sf::Color(226, 30, 24));
            nTxt.setFillColor(sf::Color(250, 246, 240));
            window.draw(nBtn);
            window.draw(nTxt);
        }
        else
        {
            drawWrappedText(window, "CYCLE ANSWER: YES (this network contains a cycle).",
                statePanelX + pad, curY, innerW, bodySize, sf::Color(115, 238, 150), curY);

            string chosenLine = "CHOSEN STREET: ";
            int accE = logic12->getAcceptedCycleEdge();
            if (accE >= 0)
            {
                Edge ce = graph->getEdge(accE);
                chosenLine += graph->getVertex(ce.from).label + " (" + to_string(ce.from) + ") - " +
                    graph->getVertex(ce.to).label + " (" + to_string(ce.to) + ")";
            }
            else
            {
                chosenLine += "(click one street on the map that lies on a closed loop)";
            }
            drawWrappedText(window, chosenLine, statePanelX + pad, curY + 8.0f, innerW, bodySize, sf::Color(255, 224, 120), curY);
        }

        if (feedbackState12 != FEEDBACK_NONE && feedbackMessage12 != "")
        {
            float fbH = 38.0f;
            float fbY = statePanelY + statePanelH - pad - fbH;
            sf::RectangleShape fbBox(sf::Vector2f(innerW, fbH));
            fbBox.setPosition(statePanelX + pad, fbY);
            if (feedbackState12 == FEEDBACK_CORRECT)
            {
                fbBox.setFillColor(sf::Color(20, 78, 40, 220));
                fbBox.setOutlineThickness(1.6f);
                fbBox.setOutlineColor(sf::Color(92, 235, 132));
            }
            else
            {
                fbBox.setFillColor(sf::Color(105, 16, 20, 220));
                fbBox.setOutlineThickness(1.6f);
                fbBox.setOutlineColor(sf::Color(255, 92, 92));
            }
            window.draw(fbBox);

            float dummyY = 0.0f;
            drawWrappedText(window, feedbackMessage12, statePanelX + pad + 10.0f, fbY + 8.0f,
                innerW - 20.0f, bodySize, sf::Color(250, 246, 240), dummyY);
        }
    }
}

// draw right-side state panel and distance table for level 2.1
void LevelScreen::drawStatePanel21(sf::RenderWindow& window) const
{
    sf::RectangleShape panel(sf::Vector2f(rightFullW, rightFullH));
    panel.setPosition(rightFullX, rightFullY);
    panel.setFillColor(sf::Color(10, 6, 8, 152));
    panel.setOutlineThickness(1.8f);
    panel.setOutlineColor(sf::Color(200, 26, 24, 195));
    window.draw(panel);

    if (logic21 == nullptr || levelData == nullptr || levelData->getGraph() == nullptr)
    {
        return;
    }

    Graph* graph = levelData->getGraph();
    int V = graph->getVertexCount();
    float pad = 12.0f;
    float innerW = rightFullW - 2.0f * pad;

    // Panel title
    sf::Text hdr;
    hdr.setFont(font);
    string hdrStr = "DIJKSTRA STATE TABLE (DIST / FROM)";
    if (logic21->getPhase() == PHASE_ROUTE)
    {
        hdrStr += "   |   ROUTE COST: " + to_string(logic21->getRouteCost()) + " (OPT " + to_string(logic21->getOptimalCost()) + ")";
    }
    hdr.setString(hdrStr);
    hdr.setCharacterSize(24);
    hdr.setLetterSpacing(2.0f);
    hdr.setFillColor(sf::Color(226, 30, 24));
    hdr.setPosition(rightFullX + pad, rightFullY + 8.0f);
    window.draw(hdr);

    // Reserve bottom area for plain-language message box
    float msgH = 74.0f;
    float msgY = rightFullY + rightFullH - pad - msgH;

    // Table area
    float tblX = rightFullX + pad;
    float tblY = rightFullY + 42.0f;
    float tblW = innerW;
    float tblH = (msgY - 10.0f) - tblY;

    float stepColW = tblW * 0.12f;
    if (stepColW < 54.0f) stepColW = 54.0f;
    float colW = (tblW - stepColW) / (float)V;

    // Header row + Settled marker row + up to 10 visible history rows
    int totalRows = logic21->getHistoryCount();
    int maxVisibleRows = 10;
    int startRow = (totalRows > maxVisibleRows) ? (totalRows - maxVisibleRows) : 0;
    int visRows = totalRows - startRow;
    int totalGridRows = 2 + maxVisibleRows;
    float rowH = tblH / (float)totalGridRows;
    if (rowH > 38.0f) rowH = 38.0f;

    // Row 0: District column headers
    sf::RectangleShape stepHdr(sf::Vector2f(stepColW, rowH));
    stepHdr.setPosition(tblX, tblY);
    stepHdr.setFillColor(sf::Color(42, 14, 18, 230));
    stepHdr.setOutlineThickness(1.0f);
    stepHdr.setOutlineColor(sf::Color(170, 34, 34, 180));
    window.draw(stepHdr);
    drawFittedText(window, "STEP", tblX + stepColW / 2.0f, tblY + rowH / 2.0f, stepColW - 6.0f, 19, sf::Color(250, 224, 140));

    for (int v = 0; v < V; v++)
    {
        float cx = tblX + stepColW + (float)v * colW;
        sf::RectangleShape cell(sf::Vector2f(colW, rowH));
        cell.setPosition(cx, tblY);
        cell.setFillColor(sf::Color(42, 14, 18, 230));
        cell.setOutlineThickness(1.0f);
        cell.setOutlineColor(sf::Color(170, 34, 34, 180));
        window.draw(cell);

        string lbl = graph->getVertex(v).label;
        string shortLbl = to_string(v) + " " + ((lbl.length() > 6) ? lbl.substr(0, 6) : lbl);
        drawFittedText(window, shortLbl, cx + colW / 2.0f, tblY + rowH / 2.0f, colW - 6.0f, 18, sf::Color(246, 240, 234));
    }

    // Row 1: Settled marker per column ("S" = settled, "Q" = in queue)
    float setY = tblY + rowH;
    sf::RectangleShape setHdr(sf::Vector2f(stepColW, rowH));
    setHdr.setPosition(tblX, setY);
    setHdr.setFillColor(sf::Color(24, 18, 22, 225));
    setHdr.setOutlineThickness(1.0f);
    setHdr.setOutlineColor(sf::Color(120, 40, 44, 150));
    window.draw(setHdr);
    drawFittedText(window, "SETTLED", tblX + stepColW / 2.0f, setY + rowH / 2.0f, stepColW - 6.0f, 18, sf::Color(195, 225, 225));

    for (int v = 0; v < V; v++)
    {
        float cx = tblX + stepColW + (float)v * colW;
        bool settled = logic21->isSettled(v);
        sf::RectangleShape cell(sf::Vector2f(colW, rowH));
        cell.setPosition(cx, setY);
        cell.setFillColor(settled ? sf::Color(24, 88, 92, 220) : sf::Color(22, 16, 20, 200));
        cell.setOutlineThickness(1.0f);
        cell.setOutlineColor(settled ? sf::Color(110, 210, 215) : sf::Color(90, 60, 64, 130));
        window.draw(cell);

        drawFittedText(window, settled ? "S" : "Q", cx + colW / 2.0f, setY + rowH / 2.0f,
            colW - 6.0f, 19, settled ? sf::Color(145, 245, 245) : sf::Color(145, 140, 142));
    }

    // History rows
    for (int r = 0; r < visRows; r++)
    {
        int histIdx = startRow + r;
        const DijkstraRow& row = logic21->getHistoryRow(histIdx);
        float ry = tblY + (float)(r + 2) * rowH;

        sf::RectangleShape sCell(sf::Vector2f(stepColW, rowH));
        sCell.setPosition(tblX, ry);
        sCell.setFillColor((r % 2 == 0) ? sf::Color(22, 13, 16, 215) : sf::Color(16, 10, 13, 215));
        sCell.setOutlineThickness(0.8f);
        sCell.setOutlineColor(sf::Color(110, 32, 36, 120));
        window.draw(sCell);
        drawFittedText(window, row.stepLabel, tblX + stepColW / 2.0f, ry + rowH / 2.0f, stepColW - 6.0f, 18, sf::Color(235, 210, 145));

        for (int v = 0; v < V; v++)
        {
            float cx = tblX + stepColW + (float)v * colW;
            bool chg = (row.changed != nullptr && v < row.vertexCount) ? row.changed[v] : false;

            sf::RectangleShape cell(sf::Vector2f(colW, rowH));
            cell.setPosition(cx, ry);
            if (chg)
            {
                cell.setFillColor(sf::Color(36, 98, 48, 235));
                cell.setOutlineThickness(2.0f);
                cell.setOutlineColor(sf::Color(255, 216, 86));
            }
            else
            {
                cell.setFillColor((r % 2 == 0) ? sf::Color(20, 12, 15, 200) : sf::Color(15, 9, 12, 200));
                cell.setOutlineThickness(0.8f);
                cell.setOutlineColor(sf::Color(95, 28, 32, 110));
            }
            window.draw(cell);

            int dVal = (row.dist != nullptr && v < row.vertexCount) ? row.dist[v] : INF;
            int pVal = (row.previous != nullptr && v < row.vertexCount) ? row.previous[v] : -1;
            string cellStr = (dVal == INF)
                ? "INF"
                : ((chg ? "*" : "") + to_string(dVal) + " (" + (pVal < 0 ? "-" : to_string(pVal)) + ")");

            sf::Color txtCol = chg ? sf::Color(255, 248, 175) : ((dVal == INF) ? sf::Color(135, 132, 138) : sf::Color(235, 230, 224));
            drawFittedText(window, cellStr, cx + colW / 2.0f, ry + rowH / 2.0f, colW - 6.0f, 18, txtCol);
        }
    }

    // Bottom plain-language explanation / feedback box
    sf::RectangleShape msgBox(sf::Vector2f(innerW, msgH));
    msgBox.setPosition(rightFullX + pad, msgY);
    if (feedbackState2 == FEEDBACK_WRONG)
    {
        msgBox.setFillColor(sf::Color(102, 16, 20, 225));
        msgBox.setOutlineThickness(1.8f);
        msgBox.setOutlineColor(sf::Color(255, 92, 92));
    }
    else if (feedbackState2 == FEEDBACK_CORRECT)
    {
        msgBox.setFillColor(sf::Color(18, 66, 36, 225));
        msgBox.setOutlineThickness(1.8f);
        msgBox.setOutlineColor(sf::Color(92, 235, 132));
    }
    else
    {
        msgBox.setFillColor(sf::Color(20, 12, 15, 225));
        msgBox.setOutlineThickness(1.4f);
        msgBox.setOutlineColor(sf::Color(190, 42, 38, 180));
    }
    window.draw(msgBox);

    float dummyY = 0.0f;
    drawWrappedText(window, logic21->getLastMessage(), rightFullX + pad + 10.0f, msgY + 8.0f,
        innerW - 20.0f, 20, sf::Color(248, 244, 238), dummyY);
}

// draw right-side state panel, relax/skip buttons, and table for level 2.2
void LevelScreen::drawStatePanel22(sf::RenderWindow& window) const
{
    sf::RectangleShape panel(sf::Vector2f(rightFullW, rightFullH));
    panel.setPosition(rightFullX, rightFullY);
    panel.setFillColor(sf::Color(10, 6, 8, 152));
    panel.setOutlineThickness(1.8f);
    panel.setOutlineColor(sf::Color(200, 26, 24, 195));
    window.draw(panel);

    if (logic22 == nullptr || logic22->getCurrentGraph() == nullptr)
    {
        return;
    }

    Graph* graph = logic22->getCurrentGraph();
    int V = graph->getVertexCount();
    float pad = 14.0f;
    float innerW = rightFullW - 2.0f * pad;

    // Top round + pass line
    string roundStr = (logic22->getRound() == 0) ? "ROUND A OF 2  (NEGATIVE REBATE)" : "ROUND B OF 2  (TOLL TRAP)";
    string passStr = logic22->isFinalCheckPass()
        ? "FINAL CHECK PASS (PASS " + to_string(logic22->getPassNumber()) + " OF " + to_string(logic22->getTotalPasses()) + ")"
        : ("PASS " + to_string(logic22->getPassNumber()) + " OF " + to_string(logic22->getTotalPasses()));

    sf::Text hdr;
    hdr.setFont(font);
    hdr.setString(roundStr + "   |   " + passStr);
    hdr.setCharacterSize(24);
    hdr.setLetterSpacing(2.0f);
    hdr.setFillColor(sf::Color(226, 30, 24));
    hdr.setPosition(rightFullX + pad, rightFullY + 8.0f);
    window.draw(hdr);

    // Current prompt + decision buttons
    int stg = logic22->getStage();
    string promptStr = "";
    if (stg == STAGE_PASSES)
    {
        int eIdx = logic22->getEdgeIndex();
        Edge ce = graph->getEdge(eIdx);
        int du = logic22->getDist(ce.from);
        int dv = logic22->getDist(ce.to);
        string duStr = (du == INF) ? "INF" : to_string(du);
        string dvStr = (dv == INF) ? "INF" : to_string(dv);
        promptStr = "STREET e" + to_string(eIdx) + ": " + graph->getVertex(ce.from).label + " (" + duStr +
            ") -> " + graph->getVertex(ce.to).label + " (" + dvStr + ")  |  COST = " + to_string(ce.weight);
    }
    else
    {
        promptStr = "Can any street still be relaxed? Is there a reachable negative cycle?";
    }

    float dummyTop = 0.0f;
    drawWrappedText(window, promptStr, rightFullX + pad, rightFullY + 40.0f, innerW, 21, sf::Color(255, 228, 130), dummyTop);

    if (stg == STAGE_PASSES)
    {
        sf::RectangleShape rBtn = relaxButton22;
        sf::Text rTxt = relaxButtonText22;
        rBtn.setFillColor(relaxHovered22 ? sf::Color(32, 138, 68, 245) : sf::Color(20, 92, 46, 232));
        rBtn.setOutlineThickness(relaxHovered22 ? 2.4f : 1.6f);
        rBtn.setOutlineColor(relaxHovered22 ? sf::Color(255, 215, 80) : sf::Color(92, 235, 132));
        rTxt.setFillColor(sf::Color(250, 246, 240));
        window.draw(rBtn);
        window.draw(rTxt);

        sf::RectangleShape sBtn = skipButton22;
        sf::Text sTxt = skipButtonText22;
        sBtn.setFillColor(skipHovered22 ? sf::Color(110, 114, 124, 245) : sf::Color(62, 66, 74, 232));
        sBtn.setOutlineThickness(skipHovered22 ? 2.4f : 1.6f);
        sBtn.setOutlineColor(skipHovered22 ? sf::Color(255, 215, 80) : sf::Color(175, 180, 188));
        sTxt.setFillColor(sf::Color(250, 246, 240));
        window.draw(sBtn);
        window.draw(sTxt);
    }
    else
    {
        sf::RectangleShape yBtn = yesButton22;
        sf::Text yTxt = yesButtonText22;
        yBtn.setFillColor(yesHovered22 ? sf::Color(195, 18, 20, 245) : sf::Color(125, 12, 16, 232));
        yBtn.setOutlineThickness(yesHovered22 ? 2.4f : 1.6f);
        yBtn.setOutlineColor(yesHovered22 ? sf::Color(255, 215, 80) : sf::Color(235, 48, 42));
        yTxt.setFillColor(sf::Color(250, 246, 240));
        window.draw(yBtn);
        window.draw(yTxt);

        sf::RectangleShape nBtn = noButton22;
        sf::Text nTxt = noButtonText22;
        nBtn.setFillColor(noHovered22 ? sf::Color(32, 138, 68, 245) : sf::Color(20, 92, 46, 232));
        nBtn.setOutlineThickness(noHovered22 ? 2.4f : 1.6f);
        nBtn.setOutlineColor(noHovered22 ? sf::Color(255, 215, 80) : sf::Color(92, 235, 132));
        nTxt.setFillColor(sf::Color(250, 246, 240));
        window.draw(nBtn);
        window.draw(nTxt);
    }

    // Reserve bottom area for plain-language message box
    float msgH = 72.0f;
    float msgY = rightFullY + rightFullH - pad - msgH;

    float tblX = rightFullX + pad;
    float tblY = rightFullY + 130.0f;
    float tblW = innerW;
    float tblH = (msgY - 10.0f) - tblY;

    float stepColW = tblW * 0.18f;
    float colW = (tblW - stepColW) / (float)V;

    int totalRows = logic22->getHistoryCount();
    int maxVisibleRows = 9;
    int startRow = (totalRows > maxVisibleRows) ? (totalRows - maxVisibleRows) : 0;
    int visRows = totalRows - startRow;
    float rowH = tblH / (float)(1 + maxVisibleRows);
    if (rowH > 36.0f) rowH = 36.0f;

    // Header row
    sf::RectangleShape sHdr(sf::Vector2f(stepColW, rowH));
    sHdr.setPosition(tblX, tblY);
    sHdr.setFillColor(sf::Color(42, 14, 18, 230));
    sHdr.setOutlineThickness(1.0f);
    sHdr.setOutlineColor(sf::Color(170, 34, 34, 180));
    window.draw(sHdr);
    drawFittedText(window, "PASS / EDGE", tblX + stepColW / 2.0f, tblY + rowH / 2.0f, stepColW - 6.0f, 19, sf::Color(250, 224, 140));

    for (int v = 0; v < V; v++)
    {
        float cx = tblX + stepColW + (float)v * colW;
        sf::RectangleShape cell(sf::Vector2f(colW, rowH));
        cell.setPosition(cx, tblY);
        cell.setFillColor(sf::Color(42, 14, 18, 230));
        cell.setOutlineThickness(1.0f);
        cell.setOutlineColor(sf::Color(170, 34, 34, 180));
        window.draw(cell);
        drawFittedText(window, to_string(v) + " " + graph->getVertex(v).label, cx + colW / 2.0f, tblY + rowH / 2.0f,
            colW - 6.0f, 19, sf::Color(246, 240, 234));
    }

    // History rows
    for (int r = 0; r < visRows; r++)
    {
        int histIdx = startRow + r;
        const BellmanRow& row = logic22->getHistoryRow(histIdx);
        float ry = tblY + (float)(r + 1) * rowH;

        sf::RectangleShape sCell(sf::Vector2f(stepColW, rowH));
        sCell.setPosition(tblX, ry);
        sCell.setFillColor((r % 2 == 0) ? sf::Color(22, 13, 16, 215) : sf::Color(16, 10, 13, 215));
        sCell.setOutlineThickness(0.8f);
        sCell.setOutlineColor(sf::Color(110, 32, 36, 120));
        window.draw(sCell);
        drawFittedText(window, row.stepLabel, tblX + stepColW / 2.0f, ry + rowH / 2.0f, stepColW - 6.0f, 18, sf::Color(235, 210, 145));

        for (int v = 0; v < V; v++)
        {
            float cx = tblX + stepColW + (float)v * colW;
            bool chg = (row.changed != nullptr && v < row.vertexCount) ? row.changed[v] : false;

            sf::RectangleShape cell(sf::Vector2f(colW, rowH));
            cell.setPosition(cx, ry);
            if (chg)
            {
                cell.setFillColor(sf::Color(36, 98, 48, 235));
                cell.setOutlineThickness(2.0f);
                cell.setOutlineColor(sf::Color(255, 216, 86));
            }
            else
            {
                cell.setFillColor((r % 2 == 0) ? sf::Color(20, 12, 15, 200) : sf::Color(15, 9, 12, 200));
                cell.setOutlineThickness(0.8f);
                cell.setOutlineColor(sf::Color(95, 28, 32, 110));
            }
            window.draw(cell);

            int dVal = (row.dist != nullptr && v < row.vertexCount) ? row.dist[v] : INF;
            int pVal = (row.previous != nullptr && v < row.vertexCount) ? row.previous[v] : -1;
            string cellStr = (dVal == INF)
                ? "INF"
                : ((chg ? "*" : "") + to_string(dVal) + " (" + (pVal < 0 ? "-" : to_string(pVal)) + ")");
            sf::Color txtCol = chg ? sf::Color(255, 248, 175) : ((dVal == INF) ? sf::Color(135, 132, 138) : sf::Color(235, 230, 224));
            drawFittedText(window, cellStr, cx + colW / 2.0f, ry + rowH / 2.0f, colW - 6.0f, 19, txtCol);
        }
    }

    // Bottom plain-language explanation / feedback box
    sf::RectangleShape msgBox(sf::Vector2f(innerW, msgH));
    msgBox.setPosition(rightFullX + pad, msgY);
    if (feedbackState2 == FEEDBACK_WRONG)
    {
        msgBox.setFillColor(sf::Color(102, 16, 20, 225));
        msgBox.setOutlineThickness(1.8f);
        msgBox.setOutlineColor(sf::Color(255, 92, 92));
    }
    else if (feedbackState2 == FEEDBACK_CORRECT)
    {
        msgBox.setFillColor(sf::Color(18, 66, 36, 225));
        msgBox.setOutlineThickness(1.8f);
        msgBox.setOutlineColor(sf::Color(92, 235, 132));
    }
    else
    {
        msgBox.setFillColor(sf::Color(20, 12, 15, 225));
        msgBox.setOutlineThickness(1.4f);
        msgBox.setOutlineColor(sf::Color(190, 42, 38, 180));
    }
    window.draw(msgBox);

    float dummyY = 0.0f;
    drawWrappedText(window, logic22->getLastMessage(), rightFullX + pad + 10.0f, msgY + 8.0f,
        innerW - 20.0f, 20, sf::Color(248, 244, 238), dummyY);
}

// draw phase banner strip for level 3.1
void LevelScreen::drawPhaseBanner31(sf::RenderWindow& window) const
{
    if (logic31 == nullptr) return;
    sf::RectangleShape bar(sf::Vector2f(phaseBarW, phaseBarH));
    bar.setPosition(phaseBarX, phaseBarY);
    bar.setFillColor(sf::Color(10, 5, 7, 145));
    bar.setOutlineThickness(1.6f);
    bar.setOutlineColor(sf::Color(226, 30, 24, 195));
    window.draw(bar);

    string line = "KRUSKAL + UNION-FIND: Edges are sorted by weight. Evaluate the gold edge: ACCEPT if endpoints are in different sets, REJECT if they share a root (cycle).";
    sf::Text txt;
    txt.setFont(font);
    txt.setString(line);
    unsigned int pSize = (unsigned int)(phaseBarH * 0.46f);
    if (pSize < 13) pSize = 13;
    if (pSize > 20) pSize = 20;
    txt.setCharacterSize(pSize);
    txt.setLetterSpacing(1.1f);
    txt.setFillColor(sf::Color(255, 228, 140));
    sf::FloatRect tb = txt.getLocalBounds();
    float maxW = phaseBarW - 28.0f;
    if (tb.width > maxW && tb.width > 1.0f)
    {
        unsigned int shrunk = (unsigned int)((float)pSize * (maxW / tb.width));
        if (shrunk < 10) shrunk = 10;
        txt.setCharacterSize(shrunk);
        tb = txt.getLocalBounds();
    }
    txt.setOrigin(tb.left, tb.top + tb.height / 2.0f);
    txt.setPosition(phaseBarX + 14.0f, phaseBarY + phaseBarH / 2.0f);
    window.draw(txt);
}

// draw phase banner strip for level 3.2
void LevelScreen::drawPhaseBanner32(sf::RenderWindow& window) const
{
    if (logic32 == nullptr || logic32->getGraph() == nullptr) return;
    sf::RectangleShape bar(sf::Vector2f(phaseBarW, phaseBarH));
    bar.setPosition(phaseBarX, phaseBarY);
    bar.setFillColor(sf::Color(10, 5, 7, 145));
    bar.setOutlineThickness(1.6f);
    bar.setOutlineColor(sf::Color(226, 30, 24, 195));
    window.draw(bar);

    string startName = logic32->getGraph()->getVertex(logic32->getStartVertex()).label;
    string line = "PRIM (MIN-HEAP): Grow the MST from " + startName + ". Click the CHEAPEST gold crossing edge connecting the green tree to an outside district.";
    sf::Text txt;
    txt.setFont(font);
    txt.setString(line);
    unsigned int pSize = (unsigned int)(phaseBarH * 0.46f);
    if (pSize < 13) pSize = 13;
    if (pSize > 20) pSize = 20;
    txt.setCharacterSize(pSize);
    txt.setLetterSpacing(1.1f);
    txt.setFillColor(sf::Color(255, 228, 140));
    sf::FloatRect tb = txt.getLocalBounds();
    float maxW = phaseBarW - 28.0f;
    if (tb.width > maxW && tb.width > 1.0f)
    {
        unsigned int shrunk = (unsigned int)((float)pSize * (maxW / tb.width));
        if (shrunk < 10) shrunk = 10;
        txt.setCharacterSize(shrunk);
        tb = txt.getLocalBounds();
    }
    txt.setOrigin(tb.left, tb.top + tb.height / 2.0f);
    txt.setPosition(phaseBarX + 14.0f, phaseBarY + phaseBarH / 2.0f);
    window.draw(txt);
}

// draw phase banner strip for level 4.1
void LevelScreen::drawPhaseBanner41(sf::RenderWindow& window) const
{
    if (logic41 == nullptr) return;
    sf::RectangleShape bar(sf::Vector2f(phaseBarW, phaseBarH));
    bar.setPosition(phaseBarX, phaseBarY);
    bar.setFillColor(sf::Color(10, 5, 7, 145));
    bar.setOutlineThickness(1.6f);
    bar.setOutlineColor(sf::Color(226, 30, 24, 195));
    window.draw(bar);

    string roundStr = (logic41->getRound() == 0) ? "ROUND A of 2  |  " : "ROUND B of 2  |  ";
    string line = roundStr + "KAHN'S ALGORITHM: Click any unplaced blue task with IN:0. If a directed cycle blocks remaining tasks, press IMPOSSIBLE.";
    sf::Text txt;
    txt.setFont(font);
    txt.setString(line);
    unsigned int pSize = (unsigned int)(phaseBarH * 0.46f);
    if (pSize < 13) pSize = 13;
    if (pSize > 20) pSize = 20;
    txt.setCharacterSize(pSize);
    txt.setLetterSpacing(1.1f);
    txt.setFillColor(sf::Color(255, 228, 140));
    sf::FloatRect tb = txt.getLocalBounds();
    float maxW = phaseBarW - 28.0f;
    if (tb.width > maxW && tb.width > 1.0f)
    {
        unsigned int shrunk = (unsigned int)((float)pSize * (maxW / tb.width));
        if (shrunk < 10) shrunk = 10;
        txt.setCharacterSize(shrunk);
        tb = txt.getLocalBounds();
    }
    txt.setOrigin(tb.left, tb.top + tb.height / 2.0f);
    txt.setPosition(phaseBarX + 14.0f, phaseBarY + phaseBarH / 2.0f);
    window.draw(txt);
}

// draw phase banner strip for level 4.2
void LevelScreen::drawPhaseBanner42(sf::RenderWindow& window) const
{
    if (logic42 == nullptr) return;
    sf::RectangleShape bar(sf::Vector2f(phaseBarW, phaseBarH));
    bar.setPosition(phaseBarX, phaseBarY);
    bar.setFillColor(sf::Color(10, 5, 7, 145));
    bar.setOutlineThickness(1.6f);
    bar.setOutlineColor(sf::Color(226, 30, 24, 195));
    window.draw(bar);

    string roundStr = (logic42->getRound() == 0) ? "ROUND A of 2  |  " : "ROUND B of 2  |  ";
    string line = roundStr + "BIPARTITE 2-COLOURING: Click crew nodes to toggle Red/Blue (no edge may share a colour), then press SUBMIT TEAMS - or NOT BIPARTITE.";
    sf::Text txt;
    txt.setFont(font);
    txt.setString(line);
    unsigned int pSize = (unsigned int)(phaseBarH * 0.46f);
    if (pSize < 13) pSize = 13;
    if (pSize > 20) pSize = 20;
    txt.setCharacterSize(pSize);
    txt.setLetterSpacing(1.1f);
    txt.setFillColor(sf::Color(255, 228, 140));
    sf::FloatRect tb = txt.getLocalBounds();
    float maxW = phaseBarW - 28.0f;
    if (tb.width > maxW && tb.width > 1.0f)
    {
        unsigned int shrunk = (unsigned int)((float)pSize * (maxW / tb.width));
        if (shrunk < 10) shrunk = 10;
        txt.setCharacterSize(shrunk);
        tb = txt.getLocalBounds();
    }
    txt.setOrigin(tb.left, tb.top + tb.height / 2.0f);
    txt.setPosition(phaseBarX + 14.0f, phaseBarY + phaseBarH / 2.0f);
    window.draw(txt);
}

// draw right-side Kruskal sorted edges, Union-Find roots, and buttons
void LevelScreen::drawStatePanel31(sf::RenderWindow& window) const
{
    sf::RectangleShape panel(sf::Vector2f(rightFullW, rightFullH));
    panel.setPosition(rightFullX, rightFullY);
    panel.setFillColor(sf::Color(10, 6, 8, 152));
    panel.setOutlineThickness(1.8f);
    panel.setOutlineColor(sf::Color(200, 26, 24, 195));
    window.draw(panel);

    if (logic31 == nullptr || logic31->getGraph() == nullptr) return;
    const Graph* graph = logic31->getGraph();
    int V = graph->getVertexCount();
    int m = logic31->getSortedEdgeCount();
    float pad = 14.0f;
    float innerW = rightFullW - 2.0f * pad;

    sf::Text hdr;
    hdr.setFont(font);
    hdr.setString("KRUSKAL SORTED EDGES & UNION-FIND SETS   |   TOTAL WEIGHT: " + to_string(logic31->getTotalWeight()));
    hdr.setCharacterSize(24);
    hdr.setLetterSpacing(1.8f);
    hdr.setFillColor(sf::Color(226, 30, 24));
    hdr.setPosition(rightFullX + pad, rightFullY + 6.0f);
    window.draw(hdr);

    sf::RectangleShape aBtn = acceptButton31;
    sf::Text aTxt = acceptButtonText31;
    aBtn.setFillColor(acceptHovered31 ? sf::Color(32, 138, 68, 245) : sf::Color(20, 92, 46, 232));
    aBtn.setOutlineThickness(acceptHovered31 ? 2.4f : 1.6f);
    aBtn.setOutlineColor(acceptHovered31 ? sf::Color(255, 215, 80) : sf::Color(92, 235, 132));
    aTxt.setFillColor(sf::Color(250, 246, 240));
    window.draw(aBtn);
    window.draw(aTxt);

    sf::RectangleShape rBtn = rejectButton31;
    sf::Text rTxt = rejectButtonText31;
    rBtn.setFillColor(rejectHovered31 ? sf::Color(195, 18, 20, 245) : sf::Color(125, 12, 16, 232));
    rBtn.setOutlineThickness(rejectHovered31 ? 2.4f : 1.6f);
    rBtn.setOutlineColor(rejectHovered31 ? sf::Color(255, 215, 80) : sf::Color(235, 48, 42));
    rTxt.setFillColor(sf::Color(250, 246, 240));
    window.draw(rBtn);
    window.draw(rTxt);

    float msgH = 72.0f;
    float msgY = rightFullY + rightFullH - pad - msgH;

    float listY = rightFullY + 94.0f;
    float rowH = 36.0f;
    int curPos = logic31->getCurrentPosition();

    sf::Text eHdr;
    eHdr.setFont(font);
    eHdr.setString("SORTED EDGES (NONDECREASING WEIGHT):");
    eHdr.setCharacterSize(20);
    eHdr.setLetterSpacing(1.5f);
    eHdr.setFillColor(sf::Color(255, 224, 130));
    eHdr.setPosition(rightFullX + pad, listY);
    window.draw(eHdr);

    float rowsTop = listY + 28.0f;
    for (int i = 0; i < m; i++)
    {
        float ry = rowsTop + (float)i * (rowH + 4.0f);
        if (ry + rowH > msgY - 64.0f) break;

        Edge e = logic31->getSortedEdge(i);
        int dec = logic31->getEdgeDecision(i);
        bool isCur = (i == curPos && !logic31->isFinished());

        sf::RectangleShape row(sf::Vector2f(innerW, rowH));
        row.setPosition(rightFullX + pad, ry);
        if (isCur)
        {
            row.setFillColor(sf::Color(74, 52, 16, 235));
            row.setOutlineThickness(2.0f);
            row.setOutlineColor(sf::Color(255, 215, 80));
        }
        else if (dec == KruskalGame::DEC_ACCEPTED)
        {
            row.setFillColor(sf::Color(18, 66, 36, 215));
            row.setOutlineThickness(1.2f);
            row.setOutlineColor(sf::Color(92, 235, 132));
        }
        else if (dec == KruskalGame::DEC_REJECTED)
        {
            row.setFillColor(sf::Color(90, 16, 20, 215));
            row.setOutlineThickness(1.2f);
            row.setOutlineColor(sf::Color(255, 92, 92));
        }
        else
        {
            row.setFillColor(sf::Color(22, 14, 18, 200));
            row.setOutlineThickness(1.0f);
            row.setOutlineColor(sf::Color(110, 40, 44, 140));
        }
        window.draw(row);

        string tag = isCur ? "[CURRENT]" : ((dec == KruskalGame::DEC_ACCEPTED) ? "[ACCEPTED]" : ((dec == KruskalGame::DEC_REJECTED) ? "[REJECTED]" : "[PENDING]"));
        string line = "e" + to_string(e.id) + ": " + graph->getVertex(e.from).label + " (" + to_string(e.from) + ") - " +
            graph->getVertex(e.to).label + " (" + to_string(e.to) + ")   |   weight = " + to_string(e.weight) + "   " + tag;
        float dummy = 0.0f;
        drawWrappedText(window, line, rightFullX + pad + 10.0f, ry + 5.0f, innerW - 20.0f, 20, sf::Color(246, 240, 234), dummy);
    }

    float ufY = msgY - 60.0f;
    string ufLine = "UNION-FIND ROOTS: ";
    for (int v = 0; v < V; v++)
    {
        if (v > 0) ufLine += "  |  ";
        ufLine += to_string(v) + " " + graph->getVertex(v).label + " -> set " + to_string(logic31->getComponentOf(v));
    }
    float dummyUf = 0.0f;
    drawWrappedText(window, ufLine, rightFullX + pad, ufY, innerW, 19, sf::Color(150, 230, 240), dummyUf);

    sf::RectangleShape msgBox(sf::Vector2f(innerW, msgH));
    msgBox.setPosition(rightFullX + pad, msgY);
    if (feedbackState34 == FEEDBACK_WRONG)
    {
        msgBox.setFillColor(sf::Color(102, 16, 20, 225));
        msgBox.setOutlineThickness(1.8f);
        msgBox.setOutlineColor(sf::Color(255, 92, 92));
    }
    else if (feedbackState34 == FEEDBACK_CORRECT)
    {
        msgBox.setFillColor(sf::Color(18, 66, 36, 225));
        msgBox.setOutlineThickness(1.8f);
        msgBox.setOutlineColor(sf::Color(92, 235, 132));
    }
    else
    {
        msgBox.setFillColor(sf::Color(20, 12, 15, 225));
        msgBox.setOutlineThickness(1.4f);
        msgBox.setOutlineColor(sf::Color(190, 42, 38, 180));
    }
    window.draw(msgBox);
    float dummyY = 0.0f;
    drawWrappedText(window, logic31->getLastMessage(), rightFullX + pad + 10.0f, msgY + 8.0f,
        innerW - 20.0f, 20, sf::Color(248, 244, 238), dummyY);
}

// draw right-side Prim tree membership and min-heap crossing edges
void LevelScreen::drawStatePanel32(sf::RenderWindow& window) const
{
    sf::RectangleShape panel(sf::Vector2f(rightFullW, rightFullH));
    panel.setPosition(rightFullX, rightFullY);
    panel.setFillColor(sf::Color(10, 6, 8, 152));
    panel.setOutlineThickness(1.8f);
    panel.setOutlineColor(sf::Color(200, 26, 24, 195));
    window.draw(panel);

    if (logic32 == nullptr || logic32->getGraph() == nullptr) return;
    const Graph* graph = logic32->getGraph();
    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();
    float pad = 14.0f;
    float innerW = rightFullW - 2.0f * pad;

    sf::Text hdr;
    hdr.setFont(font);
    hdr.setString("PRIM MIN-HEAP FRONTIER   |   TREE WEIGHT: " + to_string(logic32->getTotalWeight()));
    hdr.setCharacterSize(24);
    hdr.setLetterSpacing(1.8f);
    hdr.setFillColor(sf::Color(226, 30, 24));
    hdr.setPosition(rightFullX + pad, rightFullY + 6.0f);
    window.draw(hdr);

    string treeStr = "IN TREE: ";
    bool first = true;
    for (int v = 0; v < V; v++)
    {
        if (logic32->isInTree(v))
        {
            if (!first) treeStr += ", ";
            treeStr += graph->getVertex(v).label + " (" + to_string(v) + ")";
            first = false;
        }
    }
    float curY = rightFullY + 40.0f;
    drawWrappedText(window, treeStr, rightFullX + pad, curY, innerW, 20, sf::Color(115, 238, 150), curY);

    float msgH = 72.0f;
    float msgY = rightFullY + rightFullH - pad - msgH;

    sf::Text hHdr;
    hHdr.setFont(font);
    hHdr.setString("BINARY MIN-HEAP (CANDIDATE CROSSING EDGES):");
    hHdr.setCharacterSize(20);
    hHdr.setLetterSpacing(1.5f);
    hHdr.setFillColor(sf::Color(255, 224, 130));
    hHdr.setPosition(rightFullX + pad, curY + 8.0f);
    window.draw(hHdr);

    MinHeap pq;
    for (int i = 0; i < E; i++)
    {
        if (logic32->isCandidate(i))
        {
            Edge e = graph->getEdge(i);
            HeapItem item;
            item.weight = e.weight;
            item.edgeId = e.id;
            item.vertex = logic32->isInTree(e.from) ? e.to : e.from;
            pq.push(item);
        }
    }

    float rowsTop = curY + 36.0f;
    float rowH = 36.0f;
    HeapItem popped;
    int idx = 0;
    int bestW = logic32->getCheapestWeight();
    while (pq.pop(popped))
    {
        float ry = rowsTop + (float)idx * (rowH + 4.0f);
        if (ry + rowH > msgY - 56.0f) break;

        Edge e = graph->getEdge(popped.edgeId);
        bool isBest = (e.weight == bestW);

        sf::RectangleShape row(sf::Vector2f(innerW, rowH));
        row.setPosition(rightFullX + pad, ry);
        if (isBest)
        {
            row.setFillColor(sf::Color(74, 52, 16, 235));
            row.setOutlineThickness(2.0f);
            row.setOutlineColor(sf::Color(255, 215, 80));
        }
        else
        {
            row.setFillColor(sf::Color(20, 52, 88, 220));
            row.setOutlineThickness(1.0f);
            row.setOutlineColor(sf::Color(105, 180, 255, 190));
        }
        window.draw(row);

        string line = (isBest ? "[MIN] " : "[CAND] ") + string("e") + to_string(e.id) + ": " +
            graph->getVertex(e.from).label + " - " + graph->getVertex(e.to).label +
            "   |   weight = " + to_string(e.weight);
        float dummy = 0.0f;
        drawWrappedText(window, line, rightFullX + pad + 10.0f, ry + 5.0f, innerW - 20.0f, 20, sf::Color(246, 240, 234), dummy);
        idx++;
    }
    if (idx == 0)
    {
        float dummy = 0.0f;
        drawWrappedText(window, "(no crossing edges remaining)", rightFullX + pad, rowsTop, innerW, 19, sf::Color(180, 174, 170), dummy);
    }

    string accStr = "ACCEPTED EDGES: ";
    int accCnt = logic32->getAcceptedCount();
    if (accCnt == 0) accStr += "(none yet - click a gold crossing edge on the map)";
    else
    {
        for (int i = 0; i < accCnt; i++)
        {
            Edge e = graph->getEdge(logic32->getChosenEdge(i));
            if (i > 0) accStr += ", ";
            accStr += "e" + to_string(e.id) + "(" + to_string(e.weight) + ")";
        }
    }
    float dummyAcc = 0.0f;
    drawWrappedText(window, accStr, rightFullX + pad, msgY - 52.0f, innerW, 19, sf::Color(150, 230, 240), dummyAcc);

    sf::RectangleShape msgBox(sf::Vector2f(innerW, msgH));
    msgBox.setPosition(rightFullX + pad, msgY);
    if (feedbackState34 == FEEDBACK_WRONG)
    {
        msgBox.setFillColor(sf::Color(102, 16, 20, 225));
        msgBox.setOutlineThickness(1.8f);
        msgBox.setOutlineColor(sf::Color(255, 92, 92));
    }
    else if (feedbackState34 == FEEDBACK_CORRECT)
    {
        msgBox.setFillColor(sf::Color(18, 66, 36, 225));
        msgBox.setOutlineThickness(1.8f);
        msgBox.setOutlineColor(sf::Color(92, 235, 132));
    }
    else
    {
        msgBox.setFillColor(sf::Color(20, 12, 15, 225));
        msgBox.setOutlineThickness(1.4f);
        msgBox.setOutlineColor(sf::Color(190, 42, 38, 180));
    }
    window.draw(msgBox);
    float dummyY = 0.0f;
    drawWrappedText(window, logic32->getLastMessage(), rightFullX + pad + 10.0f, msgY + 8.0f,
        innerW - 20.0f, 20, sf::Color(248, 244, 238), dummyY);
}

// draw right-side Kahn available queue, indegree table, and IMPOSSIBLE button
void LevelScreen::drawStatePanel41(sf::RenderWindow& window) const
{
    sf::RectangleShape panel(sf::Vector2f(rightFullW, rightFullH));
    panel.setPosition(rightFullX, rightFullY);
    panel.setFillColor(sf::Color(10, 6, 8, 152));
    panel.setOutlineThickness(1.8f);
    panel.setOutlineColor(sf::Color(200, 26, 24, 195));
    window.draw(panel);

    if (logic41 == nullptr || logic41->getCurrentGraph() == nullptr) return;
    const Graph* graph = logic41->getCurrentGraph();
    int V = graph->getVertexCount();
    float pad = 14.0f;
    float innerW = rightFullW - 2.0f * pad;

    sf::Text hdr;
    hdr.setFont(font);
    string rStr = (logic41->getRound() == 0) ? "ROUND A OF 2  (DAG)" : "ROUND B OF 2  (CYCLE CHECK)";
    hdr.setString("KAHN TOPOLOGICAL SORT   |   " + rStr);
    hdr.setCharacterSize(24);
    hdr.setLetterSpacing(1.8f);
    hdr.setFillColor(sf::Color(226, 30, 24));
    hdr.setPosition(rightFullX + pad, rightFullY + 6.0f);
    window.draw(hdr);

    sf::RectangleShape impBtn = impossibleButton41;
    sf::Text impTxt = impossibleButtonText41;
    impBtn.setFillColor(impossibleHovered41 ? sf::Color(195, 18, 20, 245) : sf::Color(125, 12, 16, 232));
    impBtn.setOutlineThickness(impossibleHovered41 ? 2.4f : 1.6f);
    impBtn.setOutlineColor(impossibleHovered41 ? sf::Color(255, 215, 80) : sf::Color(235, 48, 42));
    impTxt.setFillColor(sf::Color(250, 246, 240));
    window.draw(impBtn);
    window.draw(impTxt);

    float msgH = 72.0f;
    float msgY = rightFullY + rightFullH - pad - msgH;

    float qHdrY = rightFullY + 94.0f;
    sf::Text qHdr;
    qHdr.setFont(font);
    qHdr.setString("AVAILABLE QUEUE (INDEGREE == 0):");
    qHdr.setCharacterSize(20);
    qHdr.setLetterSpacing(1.5f);
    qHdr.setFillColor(sf::Color(255, 224, 130));
    qHdr.setPosition(rightFullX + pad, qHdrY);
    window.draw(qHdr);

    int availCount = 0;
    for (int v = 0; v < V; v++)
    {
        if (logic41->isAvailable(v)) availCount++;
    }
    float slotTop = qHdrY + 26.0f;
    float slotH = 40.0f;
    if (availCount == 0)
    {
        float dummy = 0.0f;
        drawWrappedText(window, "(empty - no vertices have indegree 0!)", rightFullX + pad, slotTop + 6.0f,
            innerW, 19, sf::Color(255, 140, 130), dummy);
    }
    else
    {
        float gap = 8.0f;
        float slotW = (innerW - gap * (float)(availCount - 1)) / (float)availCount;
        if (slotW > 160.0f) slotW = 160.0f;
        int k = 0;
        for (int v = 0; v < V; v++)
        {
            if (!logic41->isAvailable(v)) continue;
            float sx = rightFullX + pad + (float)k * (slotW + gap);
            sf::RectangleShape box(sf::Vector2f(slotW, slotH));
            box.setPosition(sx, slotTop);
            box.setFillColor(sf::Color(35, 95, 168, 210));
            box.setOutlineThickness(1.6f);
            box.setOutlineColor(sf::Color(120, 195, 255));
            window.draw(box);
            drawFittedText(window, graph->getVertex(v).label + " (" + to_string(v) + ")",
                sx + slotW / 2.0f, slotTop + slotH / 2.0f, slotW - 8.0f, 20, sf::Color(250, 246, 240));
            k++;
        }
    }

    float tblY = slotTop + slotH + 14.0f;
    float rowH = 34.0f;
    for (int v = 0; v < V; v++)
    {
        float ry = tblY + (float)v * (rowH + 4.0f);
        if (ry + rowH > msgY - 50.0f) break;

        bool pl = logic41->isPlaced(v);
        bool av = logic41->isAvailable(v);
        sf::RectangleShape row(sf::Vector2f(innerW, rowH));
        row.setPosition(rightFullX + pad, ry);
        row.setFillColor(pl ? sf::Color(18, 66, 36, 215) : (av ? sf::Color(26, 62, 112, 215) : sf::Color(22, 14, 18, 200)));
        row.setOutlineThickness(1.0f);
        row.setOutlineColor(pl ? sf::Color(92, 235, 132) : (av ? sf::Color(120, 195, 255) : sf::Color(110, 40, 44, 140)));
        window.draw(row);

        string stStr = pl ? "PLACED" : (av ? "READY (INDEGREE 0)" : ("BLOCKED (INDEGREE = " + to_string(logic41->getIndegree(v)) + ")"));
        string line = to_string(v) + "  " + graph->getVertex(v).label + "   |   " + stStr;
        float dummy = 0.0f;
        drawWrappedText(window, line, rightFullX + pad + 10.0f, ry + 5.0f, innerW - 20.0f, 20, sf::Color(246, 240, 234), dummy);
    }

    string ordStr = "ORDER SO FAR: ";
    int pCnt = logic41->getPlacedCount();
    if (pCnt == 0) ordStr += "(none yet)";
    else
    {
        for (int i = 0; i < pCnt; i++)
        {
            if (i > 0) ordStr += " -> ";
            int v = logic41->getPlacedVertex(i);
            ordStr += graph->getVertex(v).label;
        }
    }
    float dummyOrd = 0.0f;
    drawWrappedText(window, ordStr, rightFullX + pad, msgY - 50.0f, innerW, 19, sf::Color(150, 230, 240), dummyOrd);

    sf::RectangleShape msgBox(sf::Vector2f(innerW, msgH));
    msgBox.setPosition(rightFullX + pad, msgY);
    if (feedbackState34 == FEEDBACK_WRONG)
    {
        msgBox.setFillColor(sf::Color(102, 16, 20, 225));
        msgBox.setOutlineThickness(1.8f);
        msgBox.setOutlineColor(sf::Color(255, 92, 92));
    }
    else if (feedbackState34 == FEEDBACK_CORRECT)
    {
        msgBox.setFillColor(sf::Color(18, 66, 36, 225));
        msgBox.setOutlineThickness(1.8f);
        msgBox.setOutlineColor(sf::Color(92, 235, 132));
    }
    else
    {
        msgBox.setFillColor(sf::Color(20, 12, 15, 225));
        msgBox.setOutlineThickness(1.4f);
        msgBox.setOutlineColor(sf::Color(190, 42, 38, 180));
    }
    window.draw(msgBox);
    float dummyY = 0.0f;
    drawWrappedText(window, logic41->getLastMessage(), rightFullX + pad + 10.0f, msgY + 8.0f,
        innerW - 20.0f, 20, sf::Color(248, 244, 238), dummyY);
}

// draw right-side bipartite crew team list, conflicts, and decision buttons
void LevelScreen::drawStatePanel42(sf::RenderWindow& window) const
{
    sf::RectangleShape panel(sf::Vector2f(rightFullW, rightFullH));
    panel.setPosition(rightFullX, rightFullY);
    panel.setFillColor(sf::Color(10, 6, 8, 152));
    panel.setOutlineThickness(1.8f);
    panel.setOutlineColor(sf::Color(200, 26, 24, 195));
    window.draw(panel);

    if (logic42 == nullptr || logic42->getCurrentGraph() == nullptr) return;
    const Graph* graph = logic42->getCurrentGraph();
    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();
    float pad = 14.0f;
    float innerW = rightFullW - 2.0f * pad;

    sf::Text hdr;
    hdr.setFont(font);
    string rStr = (logic42->getRound() == 0) ? "ROUND A OF 2  (BIPARTITE)" : "ROUND B OF 2  (ODD CYCLE TRAP)";
    hdr.setString("BIPARTITE CREW ASSIGNMENT   |   " + rStr);
    hdr.setCharacterSize(24);
    hdr.setLetterSpacing(1.8f);
    hdr.setFillColor(sf::Color(226, 30, 24));
    hdr.setPosition(rightFullX + pad, rightFullY + 6.0f);
    window.draw(hdr);

    sf::RectangleShape sBtn = submitButton42;
    sf::Text sTxt = submitButtonText42;
    sBtn.setFillColor(submitHovered42 ? sf::Color(32, 138, 68, 245) : sf::Color(20, 92, 46, 232));
    sBtn.setOutlineThickness(submitHovered42 ? 2.4f : 1.6f);
    sBtn.setOutlineColor(submitHovered42 ? sf::Color(255, 215, 80) : sf::Color(92, 235, 132));
    sTxt.setFillColor(sf::Color(250, 246, 240));
    window.draw(sBtn);
    window.draw(sTxt);

    sf::RectangleShape nbBtn = notBipButton42;
    sf::Text nbTxt = notBipButtonText42;
    nbBtn.setFillColor(notBipHovered42 ? sf::Color(195, 18, 20, 245) : sf::Color(125, 12, 16, 232));
    nbBtn.setOutlineThickness(notBipHovered42 ? 2.4f : 1.6f);
    nbBtn.setOutlineColor(notBipHovered42 ? sf::Color(255, 215, 80) : sf::Color(235, 48, 42));
    nbTxt.setFillColor(sf::Color(250, 246, 240));
    window.draw(nbBtn);
    window.draw(nbTxt);

    float msgH = 72.0f;
    float msgY = rightFullY + rightFullH - pad - msgH;

    float curY = rightFullY + 96.0f;
    float rowH = 36.0f;
    for (int v = 0; v < V; v++)
    {
        float ry = curY + (float)v * (rowH + 5.0f);
        if (ry + rowH > msgY - 64.0f) break;

        int c = logic42->getColor(v);
        sf::RectangleShape row(sf::Vector2f(innerW, rowH));
        row.setPosition(rightFullX + pad, ry);
        if (c == 0)
        {
            row.setFillColor(sf::Color(115, 20, 26, 215));
            row.setOutlineThickness(1.4f);
            row.setOutlineColor(sf::Color(255, 96, 96));
        }
        else if (c == 1)
        {
            row.setFillColor(sf::Color(26, 72, 135, 215));
            row.setOutlineThickness(1.4f);
            row.setOutlineColor(sf::Color(120, 195, 255));
        }
        else
        {
            row.setFillColor(sf::Color(22, 14, 18, 200));
            row.setOutlineThickness(1.0f);
            row.setOutlineColor(sf::Color(110, 40, 44, 140));
        }
        window.draw(row);

        string cStr = (c == 0) ? "TEAM RED (0)" : ((c == 1) ? "TEAM BLUE (1)" : "UNASSIGNED (click node to assign)");
        string line = to_string(v) + "  " + graph->getVertex(v).label + "   |   " + cStr;
        float dummy = 0.0f;
        drawWrappedText(window, line, rightFullX + pad + 10.0f, ry + 5.0f, innerW - 20.0f, 20, sf::Color(246, 240, 234), dummy);
    }

    string confStr = "EDGE CONFLICTS: ";
    int confCnt = 0;
    for (int e = 0; e < E; e++)
    {
        if (logic42->isEdgeConflict(e))
        {
            Edge ed = graph->getEdge(e);
            if (confCnt > 0) confStr += ", ";
            confStr += graph->getVertex(ed.from).label + "-" + graph->getVertex(ed.to).label;
            confCnt++;
        }
    }
    if (confCnt == 0) confStr += "None";
    float dummyConf = 0.0f;
    drawWrappedText(window, confStr, rightFullX + pad, msgY - 52.0f, innerW, 19,
        (confCnt > 0) ? sf::Color(255, 110, 110) : sf::Color(115, 238, 150), dummyConf);

    sf::RectangleShape msgBox(sf::Vector2f(innerW, msgH));
    msgBox.setPosition(rightFullX + pad, msgY);
    if (feedbackState34 == FEEDBACK_WRONG)
    {
        msgBox.setFillColor(sf::Color(102, 16, 20, 225));
        msgBox.setOutlineThickness(1.8f);
        msgBox.setOutlineColor(sf::Color(255, 92, 92));
    }
    else if (feedbackState34 == FEEDBACK_CORRECT)
    {
        msgBox.setFillColor(sf::Color(18, 66, 36, 225));
        msgBox.setOutlineThickness(1.8f);
        msgBox.setOutlineColor(sf::Color(92, 235, 132));
    }
    else
    {
        msgBox.setFillColor(sf::Color(20, 12, 15, 225));
        msgBox.setOutlineThickness(1.4f);
        msgBox.setOutlineColor(sf::Color(190, 42, 38, 180));
    }
    window.draw(msgBox);
    float dummyY = 0.0f;
    drawWrappedText(window, logic42->getLastMessage(), rightFullX + pad + 10.0f, msgY + 8.0f,
        innerW - 20.0f, 20, sf::Color(248, 244, 238), dummyY);
}

// draw phase banner strip for level 5.1
void LevelScreen::drawPhaseBanner51(sf::RenderWindow& window) const
{
    if (logic51 == nullptr)
    {
        return;
    }

    sf::RectangleShape bar(sf::Vector2f(phaseBarW, phaseBarH));
    bar.setPosition(phaseBarX, phaseBarY);
    bar.setFillColor(sf::Color(10, 5, 7, 145));
    bar.setOutlineThickness(1.6f);
    bar.setOutlineColor(sf::Color(226, 30, 24, 195));
    window.draw(bar);

    int ph = logic51->getPhase();
    string line = "";
    if (ph == PHASE_NUMBER)
    {
        line = "DFS NUMBERING: press STEP to number one district at a time, or RUN to finish. disc = when the district was reached. low = the earliest district it can get back to.";
    }
    else if (ph == PHASE_BRIDGES)
    {
        line = "BRIDGES: click every street that would split the city if it was closed. Then press SUBMIT.";
    }
    else
    {
        line = "WEAK POINTS: click every district that would split the city if it was closed. Then press SUBMIT.";
    }

    sf::Text txt;
    txt.setFont(font);
    txt.setString(line);
    unsigned int pSize = (unsigned int)(phaseBarH * 0.45f);
    if (pSize < 13) pSize = 13;
    if (pSize > 20) pSize = 20;
    txt.setCharacterSize(pSize);
    txt.setLetterSpacing(1.1f);
    txt.setFillColor(sf::Color(255, 228, 140));

    sf::FloatRect tb = txt.getLocalBounds();
    float maxW = phaseBarW - 28.0f;
    if (tb.width > maxW && tb.width > 1.0f)
    {
        unsigned int shrunk = (unsigned int)((float)pSize * (maxW / tb.width));
        if (shrunk < 10) shrunk = 10;
        txt.setCharacterSize(shrunk);
        tb = txt.getLocalBounds();
    }
    txt.setOrigin(tb.left, tb.top + tb.height / 2.0f);
    txt.setPosition(phaseBarX + 14.0f, phaseBarY + phaseBarH / 2.0f);
    window.draw(txt);
}

// draw right-side state panel and disc/low table for level 5.1
void LevelScreen::drawStatePanel51(sf::RenderWindow& window) const
{
    sf::RectangleShape panel(sf::Vector2f(rightFullW, rightFullH));
    panel.setPosition(rightFullX, rightFullY);
    panel.setFillColor(sf::Color(10, 6, 8, 152));
    panel.setOutlineThickness(1.8f);
    panel.setOutlineColor(sf::Color(200, 26, 24, 195));
    window.draw(panel);

    if (logic51 == nullptr || levelData == nullptr || levelData->getGraph() == nullptr)
    {
        return;
    }

    Graph* graph = levelData->getGraph();
    int V = graph->getVertexCount();
    int ph = logic51->getPhase();
    float pad = 14.0f;
    float innerW = rightFullW - 2.0f * pad;

    sf::Text hdr;
    hdr.setFont(font);
    hdr.setString("DFS DISCOVERY & LOW-LINK TABLE   |   EVENTS: " +
        to_string(logic51->getEventsShown()) + " / " + to_string(logic51->getEventCount()));
    hdr.setCharacterSize(24);
    hdr.setLetterSpacing(2.0f);
    hdr.setFillColor(sf::Color(226, 30, 24));
    hdr.setPosition(rightFullX + pad, rightFullY + 6.0f);
    window.draw(hdr);

    // Plain-language Bridge Rule & Weak Point Rule box
    float curY = rightFullY + 38.0f;
    drawWrappedText(window, "BRIDGE RULE: street (u, v) is a bridge if low[v] is greater than disc[u].",
        rightFullX + pad, curY, innerW, 18, sf::Color(255, 224, 130), curY);
    drawWrappedText(window, "WEAK POINT RULE: district u is a weak point if some child v has low[v] at least disc[u]; the starting district needs two children.",
        rightFullX + pad, curY + 3.0f, innerW, 18, sf::Color(228, 220, 214), curY);

    // Reserve bottom area for SUBMIT button and feedback message box
    float msgH = 68.0f;
    float msgY = rightFullY + rightFullH - pad - msgH;
    float btnTop = msgY - 10.0f - submitButton51.getSize().y;

    // District | disc | low table
    float tblX = rightFullX + pad;
    float tblY = curY + 8.0f;
    float tblW = innerW;
    float tblH = (btnTop - 10.0f) - tblY;
    float rowH = tblH / (float)(V + 1);
    if (rowH > 36.0f) rowH = 36.0f;

    float col0W = tblW * 0.56f;
    float col1W = tblW * 0.22f;
    float col2W = tblW - col0W - col1W;

    // Table header
    sf::RectangleShape h0(sf::Vector2f(col0W, rowH));
    h0.setPosition(tblX, tblY);
    h0.setFillColor(sf::Color(42, 14, 18, 230));
    h0.setOutlineThickness(1.0f);
    h0.setOutlineColor(sf::Color(170, 34, 34, 180));
    window.draw(h0);
    drawFittedText(window, "DISTRICT", tblX + col0W / 2.0f, tblY + rowH / 2.0f, col0W - 8.0f, 20, sf::Color(250, 224, 140));

    sf::RectangleShape h1(sf::Vector2f(col1W, rowH));
    h1.setPosition(tblX + col0W, tblY);
    h1.setFillColor(sf::Color(42, 14, 18, 230));
    h1.setOutlineThickness(1.0f);
    h1.setOutlineColor(sf::Color(170, 34, 34, 180));
    window.draw(h1);
    drawFittedText(window, "DISC", tblX + col0W + col1W / 2.0f, tblY + rowH / 2.0f, col1W - 8.0f, 20, sf::Color(250, 224, 140));

    sf::RectangleShape h2(sf::Vector2f(col2W, rowH));
    h2.setPosition(tblX + col0W + col1W, tblY);
    h2.setFillColor(sf::Color(42, 14, 18, 230));
    h2.setOutlineThickness(1.0f);
    h2.setOutlineColor(sf::Color(170, 34, 34, 180));
    window.draw(h2);
    drawFittedText(window, "LOW", tblX + col0W + col1W + col2W / 2.0f, tblY + rowH / 2.0f, col2W - 8.0f, 20, sf::Color(250, 224, 140));

    int lastV = (ph == PHASE_NUMBER) ? logic51->getLastEventVertex() : -1;
    for (int v = 0; v < V; v++)
    {
        float ry = tblY + (float)(v + 1) * rowH;
        bool isActive = (v == lastV);
        sf::Color rowFill = isActive
            ? sf::Color(68, 48, 16, 232)
            : ((v % 2 == 0) ? sf::Color(22, 13, 16, 212) : sf::Color(16, 10, 13, 212));
        sf::Color rowOut = isActive ? sf::Color(255, 212, 72) : sf::Color(110, 32, 36, 120);

        sf::RectangleShape c0(sf::Vector2f(col0W, rowH));
        c0.setPosition(tblX, ry);
        c0.setFillColor(rowFill);
        c0.setOutlineThickness(isActive ? 1.5f : 0.8f);
        c0.setOutlineColor(rowOut);
        window.draw(c0);
        drawFittedText(window, to_string(v) + " - " + graph->getVertex(v).label,
            tblX + col0W / 2.0f, ry + rowH / 2.0f, col0W - 10.0f, 19, sf::Color(242, 236, 230));

        string dStr = logic51->discShown(v) ? to_string(logic51->getDisc(v)) : "-";
        string lStr = logic51->lowShown(v) ? to_string(logic51->getLow(v)) : "-";

        sf::RectangleShape c1(sf::Vector2f(col1W, rowH));
        c1.setPosition(tblX + col0W, ry);
        c1.setFillColor(rowFill);
        c1.setOutlineThickness(isActive ? 1.5f : 0.8f);
        c1.setOutlineColor(rowOut);
        window.draw(c1);
        drawFittedText(window, dStr, tblX + col0W + col1W / 2.0f, ry + rowH / 2.0f, col1W - 8.0f, 20,
            logic51->discShown(v) ? sf::Color(255, 228, 130) : sf::Color(125, 122, 126));

        sf::RectangleShape c2(sf::Vector2f(col2W, rowH));
        c2.setPosition(tblX + col0W + col1W, ry);
        c2.setFillColor(rowFill);
        c2.setOutlineThickness(isActive ? 1.5f : 0.8f);
        c2.setOutlineColor(rowOut);
        window.draw(c2);
        drawFittedText(window, lStr, tblX + col0W + col1W + col2W / 2.0f, ry + rowH / 2.0f, col2W - 8.0f, 20,
            logic51->lowShown(v) ? sf::Color(115, 238, 150) : sf::Color(125, 122, 126));
    }

    // Selection count summary beside SUBMIT button
    string selSummary = "";
    if (ph == PHASE_NUMBER)
    {
        selSummary = "Phase 1 of 3: Replay DFS numbering";
    }
    else if (ph == PHASE_BRIDGES)
    {
        int cnt = 0;
        for (int e = 0; e < graph->getEdgeCount(); e++)
        {
            if (logic51->isEdgeSelected(e)) cnt++;
        }
        selSummary = "Phase 2 of 3: Streets selected = " + to_string(cnt);
    }
    else
    {
        int cnt = 0;
        for (int v = 0; v < V; v++)
        {
            if (logic51->isVertexSelected(v)) cnt++;
        }
        selSummary = "Phase 3 of 3: Districts selected = " + to_string(cnt);
    }

    sf::Text selTxt;
    selTxt.setFont(font);
    selTxt.setString(selSummary);
    selTxt.setCharacterSize(21);
    selTxt.setLetterSpacing(1.4f);
    selTxt.setFillColor(sf::Color(246, 238, 228));
    selTxt.setPosition(rightFullX + pad, btnTop + 6.0f);
    window.draw(selTxt);

    // SUBMIT button
    bool canSubmit = (ph == PHASE_BRIDGES || ph == PHASE_CUTS);
    sf::RectangleShape sBtn = submitButton51;
    sf::Text sTxt = submitButtonText51;
    if (canSubmit)
    {
        sBtn.setFillColor(submitHovered51 ? sf::Color(195, 18, 20, 245) : sf::Color(135, 12, 16, 235));
        sBtn.setOutlineThickness(2.0f);
        sBtn.setOutlineColor(submitHovered51 ? sf::Color(255, 210, 80) : sf::Color(235, 42, 34));
        sTxt.setFillColor(sf::Color(248, 244, 238));
    }
    else
    {
        sBtn.setFillColor(sf::Color(38, 34, 36, 200));
        sBtn.setOutlineThickness(1.2f);
        sBtn.setOutlineColor(sf::Color(100, 96, 98, 160));
        sTxt.setFillColor(sf::Color(135, 130, 128));
    }
    window.draw(sBtn);
    window.draw(sTxt);

    // Bottom plain-language feedback box
    sf::RectangleShape msgBox(sf::Vector2f(innerW, msgH));
    msgBox.setPosition(rightFullX + pad, msgY);
    if (feedbackState2 == FEEDBACK_WRONG)
    {
        msgBox.setFillColor(sf::Color(102, 16, 20, 225));
        msgBox.setOutlineThickness(1.8f);
        msgBox.setOutlineColor(sf::Color(255, 92, 92));
    }
    else if (feedbackState2 == FEEDBACK_CORRECT)
    {
        msgBox.setFillColor(sf::Color(18, 66, 36, 225));
        msgBox.setOutlineThickness(1.8f);
        msgBox.setOutlineColor(sf::Color(92, 235, 132));
    }
    else
    {
        msgBox.setFillColor(sf::Color(20, 12, 15, 225));
        msgBox.setOutlineThickness(1.4f);
        msgBox.setOutlineColor(sf::Color(190, 42, 38, 180));
    }
    window.draw(msgBox);

    float dummyY2 = 0.0f;
    drawWrappedText(window, logic51->getLastMessage(), rightFullX + pad + 10.0f, msgY + 8.0f,
        innerW - 20.0f, 20, sf::Color(248, 244, 238), dummyY2);
}

// draw phase banner strip for level 5.2
void LevelScreen::drawPhaseBanner52(sf::RenderWindow& window) const
{
    if (logic52 == nullptr)
    {
        return;
    }

    sf::RectangleShape bar(sf::Vector2f(phaseBarW, phaseBarH));
    bar.setPosition(phaseBarX, phaseBarY);
    bar.setFillColor(sf::Color(10, 5, 7, 145));
    bar.setOutlineThickness(1.6f);
    bar.setOutlineColor(sf::Color(226, 30, 24, 195));
    window.draw(bar);

    string line = (logic52->getStage() == STAGE_PATH)
        ? "AUGMENT: click districts from Vault District to Airfield along streets that still have capacity, always using a path with the fewest streets. Then press PUSH FLOW."
        : "MIN CUT: click the districts on the Vault District side so that the streets leaving that side add up to the maximum flow. Then press SUBMIT.";

    sf::Text txt;
    txt.setFont(font);
    txt.setString(line);
    unsigned int pSize = (unsigned int)(phaseBarH * 0.45f);
    if (pSize < 13) pSize = 13;
    if (pSize > 20) pSize = 20;
    txt.setCharacterSize(pSize);
    txt.setLetterSpacing(1.1f);
    txt.setFillColor(sf::Color(255, 228, 140));

    sf::FloatRect tb = txt.getLocalBounds();
    float maxW = phaseBarW - 28.0f;
    if (tb.width > maxW && tb.width > 1.0f)
    {
        unsigned int shrunk = (unsigned int)((float)pSize * (maxW / tb.width));
        if (shrunk < 10) shrunk = 10;
        txt.setCharacterSize(shrunk);
        tb = txt.getLocalBounds();
    }
    txt.setOrigin(tb.left, tb.top + tb.height / 2.0f);
    txt.setPosition(phaseBarX + 14.0f, phaseBarY + phaseBarH / 2.0f);
    window.draw(txt);
}

// draw right-side state panel, path controls, and cut controls for level 5.2
void LevelScreen::drawStatePanel52(sf::RenderWindow& window) const
{
    sf::RectangleShape panel(sf::Vector2f(rightFullW, rightFullH));
    panel.setPosition(rightFullX, rightFullY);
    panel.setFillColor(sf::Color(10, 6, 8, 152));
    panel.setOutlineThickness(1.8f);
    panel.setOutlineColor(sf::Color(200, 26, 24, 195));
    window.draw(panel);

    if (logic52 == nullptr || levelData == nullptr || levelData->getGraph() == nullptr)
    {
        return;
    }

    Graph* graph = levelData->getGraph();
    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();
    int stg = logic52->getStage();
    float pad = 14.0f;
    float innerW = rightFullW - 2.0f * pad;

    // Header showing total flow and current cut capacity in cut stage
    string hdrText = "RESIDUAL CAPACITIES   |   FLOW = " + to_string(logic52->getFlowValue());
    if (stg == STAGE_CUT)
    {
        hdrText += "   |   CUT = " + to_string(logic52->getCurrentCutValue());
    }

    sf::Text hdr;
    hdr.setFont(font);
    hdr.setString(hdrText);
    hdr.setCharacterSize(24);
    hdr.setLetterSpacing(2.0f);
    hdr.setFillColor(sf::Color(226, 30, 24));
    hdr.setPosition(rightFullX + pad, rightFullY + 6.0f);
    window.draw(hdr);

    // Current path or current source-side selection line
    float curY = rightFullY + 38.0f;
    if (stg == STAGE_PATH)
    {
        string pathLine = "CHOSEN PATH: ";
        int pLen = logic52->getPathLength();
        if (pLen <= 0)
        {
            pathLine += "(click Vault District to begin)";
        }
        else
        {
            for (int i = 0; i < pLen; i++)
            {
                if (i > 0) pathLine += " -> ";
                pathLine += graph->getVertex(logic52->getPathVertex(i)).label;
            }
        }
        drawWrappedText(window, pathLine, rightFullX + pad, curY, innerW, 20, sf::Color(255, 224, 130), curY);
    }
    else
    {
        string sideLine = "VAULT SIDE (S): ";
        bool first = true;
        for (int v = 0; v < V; v++)
        {
            if (logic52->isInSide(v))
            {
                if (!first) sideLine += ", ";
                sideLine += graph->getVertex(v).label;
                first = false;
            }
        }
        drawWrappedText(window, sideLine, rightFullX + pad, curY, innerW, 20, sf::Color(255, 224, 130), curY);
    }

    // Reserve bottom area for action buttons and feedback box
    float msgH = 68.0f;
    float msgY = rightFullY + rightFullH - pad - msgH;
    float btnTop = msgY - 10.0f - pushButton52.getSize().y;

    // Residual list area: forward streets on the left column, reverse residual entries on the right column
    float listX = rightFullX + pad;
    float listY = curY + 8.0f;
    float listH = (btnTop - 10.0f) - listY;
    float colGap = 10.0f;
    float colW = (innerW - colGap) * 0.5f;

    // Left column: Original (forward) streets with remaining capacity
    sf::RectangleShape fwdBox(sf::Vector2f(colW, listH));
    fwdBox.setPosition(listX, listY);
    fwdBox.setFillColor(sf::Color(18, 10, 13, 200));
    fwdBox.setOutlineThickness(1.0f);
    fwdBox.setOutlineColor(sf::Color(145, 28, 30, 150));
    window.draw(fwdBox);

    float rowAreaTop = listY + 30.0f;
    float rowAreaH = listH - 34.0f;
    drawFittedText(window, "FORWARD STREETS", listX + colW / 2.0f, listY + 15.0f, colW - 8.0f, 20, sf::Color(250, 224, 140));

    float fwdRowH = (E > 0) ? (rowAreaH / (float)E) : 28.0f;
    if (fwdRowH > 36.0f) fwdRowH = 36.0f;

    for (int e = 0; e < E; e++)
    {
        Edge ed = graph->getEdge(e);
        int rem = logic52->getResidual(ed.from, ed.to);
        string fromName = graph->getVertex(ed.from).label;
        string toName = graph->getVertex(ed.to).label;
        string entry = fromName + " to " + toName + ": " + to_string(rem) + " left";
        if (rem == 0)
        {
            entry += " (full)";
        }

        float ry = rowAreaTop + (float)e * fwdRowH;
        sf::RectangleShape rowBg(sf::Vector2f(colW - 6.0f, fwdRowH - 2.0f));
        rowBg.setPosition(listX + 3.0f, ry);
        rowBg.setFillColor((e % 2 == 0) ? sf::Color(24, 14, 17, 190) : sf::Color(18, 10, 13, 190));
        window.draw(rowBg);

        sf::Color textCol = (rem == 0) ? sf::Color(150, 144, 148) : sf::Color(238, 234, 228);
        drawFittedText(window, entry, listX + colW / 2.0f, ry + (fwdRowH - 2.0f) / 2.0f, colW - 12.0f, 19, textCol);
    }

    // Right column: Reverse residual streets created by pushed flow
    float revX = listX + colW + colGap;
    sf::RectangleShape revBox(sf::Vector2f(colW, listH));
    revBox.setPosition(revX, listY);
    revBox.setFillColor(sf::Color(18, 10, 13, 200));
    revBox.setOutlineThickness(1.0f);
    revBox.setOutlineColor(sf::Color(200, 150, 40, 165));
    window.draw(revBox);

    drawFittedText(window, "REVERSE RESIDUALS", revX + colW / 2.0f, listY + 15.0f, colW - 8.0f, 20, sf::Color(255, 212, 72));

    int revCount = 0;
    for (int e = 0; e < E; e++)
    {
        Edge ed = graph->getEdge(e);
        if (logic52->getResidual(ed.to, ed.from) > 0)
        {
            revCount++;
        }
    }

    if (revCount == 0)
    {
        drawFittedText(window, "None yet (push flow to create reverse entries)",
            revX + colW / 2.0f, rowAreaTop + 18.0f, colW - 14.0f, 18, sf::Color(160, 154, 158));
    }
    else
    {
        float revRowH = rowAreaH / (float)revCount;
        if (revRowH > 36.0f) revRowH = 36.0f;
        int idx = 0;
        for (int e = 0; e < E; e++)
        {
            Edge ed = graph->getEdge(e);
            int revRem = logic52->getResidual(ed.to, ed.from);
            if (revRem > 0)
            {
                string entry = graph->getVertex(ed.to).label + " to " + graph->getVertex(ed.from).label +
                    ": " + to_string(revRem) + " (REVERSE)";
                float ry = rowAreaTop + (float)idx * revRowH;
                sf::RectangleShape rowBg(sf::Vector2f(colW - 6.0f, revRowH - 2.0f));
                rowBg.setPosition(revX + 3.0f, ry);
                rowBg.setFillColor(sf::Color(54, 38, 14, 210));
                window.draw(rowBg);

                drawFittedText(window, entry, revX + colW / 2.0f, ry + (revRowH - 2.0f) / 2.0f,
                    colW - 12.0f, 19, sf::Color(255, 224, 120));
                idx++;
            }
        }
    }

    // Stage buttons
    if (stg == STAGE_PATH)
    {
        bool readyPush = (logic52->getPathLength() >= 2 &&
            logic52->getPathVertex(logic52->getPathLength() - 1) == logic52->getSink());

        sf::RectangleShape pBtn = pushButton52;
        sf::Text pTxt = pushButtonText52;
        if (readyPush)
        {
            pBtn.setFillColor(pushHovered52 ? sf::Color(32, 138, 68, 245) : sf::Color(20, 96, 48, 235));
            pBtn.setOutlineThickness(2.0f);
            pBtn.setOutlineColor(pushHovered52 ? sf::Color(255, 215, 80) : sf::Color(92, 235, 132));
            pTxt.setFillColor(sf::Color(250, 246, 240));
        }
        else
        {
            pBtn.setFillColor(sf::Color(38, 34, 36, 200));
            pBtn.setOutlineThickness(1.2f);
            pBtn.setOutlineColor(sf::Color(100, 96, 98, 160));
            pTxt.setFillColor(sf::Color(135, 130, 128));
        }
        window.draw(pBtn);
        window.draw(pTxt);

        sf::RectangleShape cBtn = clearButton52;
        sf::Text cTxt = clearButtonText52;
        cBtn.setFillColor(clearHovered52 ? sf::Color(195, 18, 20, 245) : sf::Color(115, 12, 16, 230));
        cBtn.setOutlineThickness(clearHovered52 ? 2.2f : 1.6f);
        cBtn.setOutlineColor(clearHovered52 ? sf::Color(255, 210, 80) : sf::Color(226, 30, 24));
        cTxt.setFillColor(sf::Color(246, 240, 234));
        window.draw(cBtn);
        window.draw(cTxt);
    }
    else
    {
        sf::Text cutHint;
        cutHint.setFont(font);
        cutHint.setString("Target cut capacity = " + to_string(logic52->getFlowValue()) +
            "   |   Current = " + to_string(logic52->getCurrentCutValue()));
        cutHint.setCharacterSize(21);
        cutHint.setLetterSpacing(1.5f);
        cutHint.setFillColor(sf::Color(255, 224, 130));
        cutHint.setPosition(rightFullX + pad, btnTop + 6.0f);
        window.draw(cutHint);

        sf::RectangleShape sBtn = submitButton52;
        sf::Text sTxt = submitButtonText52;
        sBtn.setFillColor(submitHovered52 ? sf::Color(195, 18, 20, 245) : sf::Color(135, 12, 16, 235));
        sBtn.setOutlineThickness(2.0f);
        sBtn.setOutlineColor(submitHovered52 ? sf::Color(255, 210, 80) : sf::Color(235, 42, 34));
        sTxt.setFillColor(sf::Color(248, 244, 238));
        window.draw(sBtn);
        window.draw(sTxt);
    }

    // Bottom plain-language feedback box
    sf::RectangleShape msgBox(sf::Vector2f(innerW, msgH));
    msgBox.setPosition(rightFullX + pad, msgY);
    if (feedbackState2 == FEEDBACK_WRONG)
    {
        msgBox.setFillColor(sf::Color(102, 16, 20, 225));
        msgBox.setOutlineThickness(1.8f);
        msgBox.setOutlineColor(sf::Color(255, 92, 92));
    }
    else if (feedbackState2 == FEEDBACK_CORRECT)
    {
        msgBox.setFillColor(sf::Color(18, 66, 36, 225));
        msgBox.setOutlineThickness(1.8f);
        msgBox.setOutlineColor(sf::Color(92, 235, 132));
    }
    else
    {
        msgBox.setFillColor(sf::Color(20, 12, 15, 225));
        msgBox.setOutlineThickness(1.4f);
        msgBox.setOutlineColor(sf::Color(190, 42, 38, 180));
    }
    window.draw(msgBox);

    float dummyY3 = 0.0f;
    drawWrappedText(window, logic52->getLastMessage(), rightFullX + pad + 10.0f, msgY + 8.0f,
        innerW - 20.0f, 20, sf::Color(248, 244, 238), dummyY3);
}

// draw bottom bar with heat meter and control buttons
void LevelScreen::drawBottomBar(sf::RenderWindow& window) const
{
    sf::RectangleShape bar(sf::Vector2f(botBarW, botBarH));
    bar.setPosition(botBarX, botBarY);
    bar.setFillColor(sf::Color(10, 5, 7, 145));
    bar.setOutlineThickness(1.8f);
    bar.setOutlineColor(sf::Color(200, 26, 24, 185));
    window.draw(bar);

    // Heat meter on the left (bar + numeric text as second cue)
    int curHeat = 0;
    int maxH = 3;
    if (currentLevelKind == LEVEL_TRAVERSAL && logic12 != nullptr)
    {
        curHeat = logic12->getHeat();
        maxH = logic12->getMaxHeat();
    }
    else if (currentLevelKind == LEVEL_DIJKSTRA && logic21 != nullptr)
    {
        curHeat = logic21->getHeat();
        maxH = logic21->getMaxHeat();
    }
    else if (currentLevelKind == LEVEL_BELLMAN && logic22 != nullptr)
    {
        curHeat = logic22->getHeat();
        maxH = logic22->getMaxHeat();
    }
    else if (currentLevelKind == LEVEL_KRUSKAL && logic31 != nullptr)
    {
        curHeat = logic31->getHeat();
        maxH = logic31->getMaxHeat();
    }
    else if (currentLevelKind == LEVEL_PRIM && logic32 != nullptr)
    {
        curHeat = logic32->getHeat();
        maxH = logic32->getMaxHeat();
    }
    else if (currentLevelKind == LEVEL_KAHN && logic41 != nullptr)
    {
        curHeat = logic41->getHeat();
        maxH = logic41->getMaxHeat();
    }
    else if (currentLevelKind == LEVEL_BIPARTITE && logic42 != nullptr)
    {
        curHeat = logic42->getHeat();
        maxH = logic42->getMaxHeat();
    }
    else if (currentLevelKind == LEVEL_CUTPOINTS && logic51 != nullptr)
    {
        curHeat = logic51->getHeat();
        maxH = logic51->getMaxHeat();
    }
    else if (currentLevelKind == LEVEL_MAXFLOW && logic52 != nullptr)
    {
        curHeat = logic52->getHeat();
        maxH = logic52->getMaxHeat();
    }
    else if (logic != nullptr)
    {
        curHeat = logic->getHeat();
        maxH = logic->getMaxHeat();
    }
    if (maxH <= 0) maxH = 3;

    sf::Text heatLbl;
    heatLbl.setFont(font);
    heatLbl.setString("HEAT  " + to_string(curHeat) + " / " + to_string(maxH));
    unsigned int hSize = (unsigned int)(botBarH * 0.42f);
    if (hSize < 16) hSize = 16;
    if (hSize > 26) hSize = 26;
    heatLbl.setCharacterSize(hSize);
    heatLbl.setLetterSpacing(2.5f);
    heatLbl.setFillColor((curHeat >= maxH - 2 && curHeat > 0) ? sf::Color(255, 86, 78) : sf::Color(240, 232, 226));
    sf::FloatRect hb = heatLbl.getLocalBounds();
    heatLbl.setOrigin(hb.left, hb.top + hb.height / 2.0f);
    heatLbl.setPosition(botBarX + 18.0f, botBarY + botBarH / 2.0f);
    window.draw(heatLbl);

    float meterX = botBarX + 18.0f + hb.width + 18.0f;
    float meterW = botBarW * 0.24f;
    float meterH = botBarH * 0.36f;
    float meterY = botBarY + (botBarH - meterH) / 2.0f;

    if (maxH <= 10)
    {
        float segGap = 6.0f;
        float segW = (meterW - segGap * (float)(maxH - 1)) / (float)maxH;
        for (int i = 0; i < maxH; i++)
        {
            sf::RectangleShape seg(sf::Vector2f(segW, meterH));
            seg.setPosition(meterX + (float)i * (segW + segGap), meterY);
            if (i < curHeat)
            {
                seg.setFillColor(sf::Color(226, 30, 24));
                seg.setOutlineThickness(1.6f);
                seg.setOutlineColor(sf::Color(255, 130, 110));
            }
            else
            {
                seg.setFillColor(sf::Color(32, 14, 16, 215));
                seg.setOutlineThickness(1.2f);
                seg.setOutlineColor(sf::Color(150, 28, 30, 170));
            }
            window.draw(seg);
        }
    }
    else
    {
        // Continuous heat bar scaled to maxHeat (e.g., Level 2.1 heat capacity 28)
        sf::RectangleShape track(sf::Vector2f(meterW, meterH));
        track.setPosition(meterX, meterY);
        track.setFillColor(sf::Color(32, 14, 16, 215));
        track.setOutlineThickness(1.4f);
        track.setOutlineColor(sf::Color(170, 32, 34, 185));
        window.draw(track);

        float ratio = (float)curHeat / (float)maxH;
        if (ratio < 0.0f) ratio = 0.0f;
        if (ratio > 1.0f) ratio = 1.0f;
        if (ratio > 0.0f)
        {
            sf::RectangleShape fill(sf::Vector2f(meterW * ratio, meterH));
            fill.setPosition(meterX, meterY);
            fill.setFillColor(sf::Color(226, 30, 24));
            window.draw(fill);
        }
    }

    // Bottom-right control buttons
    if (controlButtons != nullptr && controlTexts != nullptr)
    {
        for (int i = 0; i < controlCount; i++)
        {
            sf::RectangleShape btn = controlButtons[i];
            sf::Text txt = controlTexts[i];

            if (!controlEnabled[i])
            {
                btn.setFillColor(sf::Color(38, 34, 36, 185));
                btn.setOutlineThickness(1.2f);
                btn.setOutlineColor(sf::Color(92, 88, 92, 150));
                txt.setFillColor(sf::Color(125, 120, 122));
            }
            else if (i == hoveredControl)
            {
                btn.setFillColor(sf::Color(195, 18, 20, 245));
                btn.setOutlineThickness(2.0f);
                btn.setOutlineColor(sf::Color(255, 210, 80));
                txt.setFillColor(sf::Color(255, 250, 244));
            }
            else
            {
                btn.setFillColor(sf::Color(115, 10, 14, 230));
                btn.setOutlineThickness(1.6f);
                btn.setOutlineColor(sf::Color(226, 30, 24));
                txt.setFillColor(sf::Color(242, 236, 230));
            }

            window.draw(btn);
            window.draw(txt);
        }
    }
}

// draw error box when a level fails to load
void LevelScreen::drawErrorOverlay(sf::RenderWindow& window) const
{
    float boxW = windowW * 0.62f;
    float boxH = windowH * 0.36f;
    float boxX = (windowW - boxW) / 2.0f;
    float boxY = (windowH - boxH) / 2.0f;

    sf::RectangleShape box(sf::Vector2f(boxW, boxH));
    box.setPosition(boxX, boxY);
    box.setFillColor(sf::Color(12, 5, 7, 240));
    box.setOutlineThickness(2.2f);
    box.setOutlineColor(sf::Color(226, 30, 24));
    window.draw(box);

    sf::Text title;
    title.setFont(font);
    title.setString("X  |  LEVEL VALIDATION / LOAD ERROR");
    title.setCharacterSize((unsigned int)(windowH * 0.045f));
    title.setLetterSpacing(3.5f);
    title.setFillColor(sf::Color(245, 72, 68));
    centerText(title, windowW / 2.0f, boxY + boxH * 0.28f);
    window.draw(title);

    sf::Text msg;
    msg.setFont(font);
    msg.setString(errorMessage);
    msg.setCharacterSize((unsigned int)(windowH * 0.028f));
    msg.setLetterSpacing(1.5f);
    msg.setFillColor(sf::Color(235, 228, 222));
    centerText(msg, windowW / 2.0f, boxY + boxH * 0.58f);
    window.draw(msg);

    sf::Text hint;
    hint.setFont(font);
    hint.setString("CLICK BACK OR PRESS ESC TO RETURN TO THE CAMPAIGN MAP");
    hint.setCharacterSize((unsigned int)(windowH * 0.024f));
    hint.setLetterSpacing(2.5f);
    hint.setFillColor(sf::Color(250, 208, 72));
    centerText(hint, windowW / 2.0f, boxY + boxH * 0.82f);
    window.draw(hint);
}

// draw mission briefing popup shown when level opens
void LevelScreen::drawInstructionPopup(sf::RenderWindow& window) const
{
    // Dimmed backdrop over the level
    sf::RectangleShape backdrop(sf::Vector2f(windowW, windowH));
    backdrop.setPosition(0.0f, 0.0f);
    backdrop.setFillColor(sf::Color(5, 3, 5, 195));
    window.draw(backdrop);

    float popW = windowW * 0.72f;
    if (popW < 680.0f) popW = 680.0f;
    if (popW > 1060.0f) popW = 1060.0f;
    if (popW > windowW - 40.0f) popW = windowW - 40.0f;

    float popH = windowH * 0.78f;
    if (popH < 440.0f) popH = 440.0f;
    if (popH > 650.0f) popH = 650.0f;
    if (popH > windowH - 36.0f) popH = windowH - 36.0f;

    float popX = (windowW - popW) / 2.0f;
    float popY = (windowH - popH) / 2.0f;
    float padX = 32.0f;
    float innerW = popW - 2.0f * padX;

    sf::RectangleShape card(sf::Vector2f(popW, popH));
    card.setPosition(popX, popY);
    card.setFillColor(sf::Color(14, 8, 10, 246));
    card.setOutlineThickness(2.4f);
    card.setOutlineColor(sf::Color(226, 30, 24));
    window.draw(card);

    // Top accent bar inside modal
    sf::RectangleShape topAccent(sf::Vector2f(popW, 5.0f));
    topAccent.setPosition(popX, popY);
    topAccent.setFillColor(sf::Color(226, 30, 24));
    window.draw(topAccent);

    string lvlId = (levelData != nullptr) ? levelData->getId() : "";
    string lvlTitle = (levelData != nullptr) ? levelData->getTitle() : "";
    string headerStr = "MISSION BRIEFING";
    if (lvlId != "" || lvlTitle != "")
    {
        headerStr = "MISSION BRIEFING  |  LEVEL " + lvlId + " : " + lvlTitle;
    }

    string algoTitle = "GRAPH REPRESENTATIONS (ADJACENCY LIST, MATRIX & EDGE LIST)";
    string algoBody =
        "Graphs model the city as districts (vertices) connected by streets (edges). "
        "A vertex's degree counts its incident streets. An adjacency list stores each vertex's neighbours compactly, "
        "an adjacency matrix checks if a street (u, v) exists in O(1) time, and an edge list stores every street as a pair.";
    string howToPlayBody =
        "Inspect the city graph on the left and switch between the Adjacency List, Adjacency Matrix, and Edge List tabs on the top right. "
        "Answer each question in the bottom-right panel by typing a value, clicking vertices on the map, or choosing an option, then submit. "
        "Solve with 0 mistakes for 3 stars.";

    if (currentLevelKind == LEVEL_TRAVERSAL)
    {
        algoTitle = "BFS, DFS, CONNECTED COMPONENTS & CYCLE DETECTION";
        algoBody =
            "Breadth-First Search (BFS) uses a Queue (FIFO) to explore districts level by level from the start. "
            "Depth-First Search (DFS) uses a Stack (LIFO) to dive as deep as possible along one branch before backtracking. "
            "Graph traversal also identifies disconnected components and detects cycles (closed loops of streets).";
        howToPlayBody =
            "Complete 4 phases: (1) click districts in exact BFS order, (2) click districts in exact DFS order, "
            "(3) select all districts in each connected component and press SUBMIT, and (4) answer YES/NO for a cycle and click a cycle edge. "
            "STEP gives free single-step guidance; RUN auto-completes the traversal (caps rating at 1 star).";
    }
    else if (currentLevelKind == LEVEL_DIJKSTRA)
    {
        algoTitle = "DIJKSTRA'S SHORTEST PATH ALGORITHM";
        algoBody =
            "Dijkstra's algorithm finds shortest paths when all street weights are non-negative. "
            "Starting with distance 0 at Vault District, it repeatedly settles the unsettled district with the smallest tentative distance "
            "and relaxes its outgoing streets: if dist[u] + weight < dist[v], update dist[v].";
        howToPlayBody =
            "Phase 1 (Dijkstra): click the unsettled district with the lowest tentative distance to settle it and relax its outgoing streets. "
            "Phase 2 (Drive Route): click adjacent districts one by one from Vault District to Airfield along the cheapest route. "
            "STEP advances one step free; RUN solves Phase 1 automatically (caps rating at 1 star).";
    }
    else if (currentLevelKind == LEVEL_BELLMAN)
    {
        algoTitle = "BELLMAN-FORD ALGORITHM & NEGATIVE CYCLES";
        algoBody =
            "Bellman-Ford computes shortest paths even with negative edge weights (toll rebates). "
            "It runs V - 1 full passes over all directed streets, relaxing each edge (u -> v, w) whenever u is reachable and dist[u] + w < dist[v]. "
            "A final V-th pass checks if any street can still relax - if so, a reachable negative cycle exists.";
        howToPlayBody =
            "Play 2 rounds (Round A has no negative cycle; Round B hides a negative cycle trap). "
            "For each highlighted street, click RELAX if dist[u] + w improves dist[v], or SKIP otherwise. "
            "After the passes, answer YES or NO for a negative cycle. STEP is free; RUN finishes passes (caps rating at 1 star).";
    }
    else if (currentLevelKind == LEVEL_KRUSKAL)
    {
        algoTitle = "KRUSKAL'S MST & UNION-FIND (DISJOINT SETS)";
        algoBody =
            "Kruskal's algorithm builds a Minimum Spanning Tree by sorting all tunnels from cheapest to costliest. "
            "Union-Find tracks which districts are already connected into the same set: if an edge's two endpoints have different roots, "
            "accept it and merge their sets; if they share a root, adding it would form a cycle so reject it.";
        howToPlayBody =
            "Evaluate the highlighted gold edge in sorted order using the Union-Find sets shown on the right. "
            "Click ACCEPT (MERGE SETS) if its endpoints belong to different sets, or REJECT (CYCLE / SAME SET) if they share a root. "
            "STEP advances one edge free; RUN finishes automatically (caps rating at 1 star).";
    }
    else if (currentLevelKind == LEVEL_PRIM)
    {
        algoTitle = "PRIM'S MST WITH BINARY MIN-HEAP";
        algoBody =
            "Prim's algorithm grows a single Minimum Spanning Tree outward from a starting district. "
            "A binary min-heap stores every crossing edge that links an inside tree district to an outside district, "
            "always pulling out the cheapest valid crossing edge to expand the tree without creating any cycle.";
        howToPlayBody =
            "Watch the green tree grow from the starting district and check the binary min-heap frontier on the right. "
            "Click the cheapest gold crossing edge on the map (or any tied minimum crossing edge) to add it to the tree. "
            "STEP picks one valid edge free; RUN finishes automatically (caps rating at 1 star).";
    }
    else if (currentLevelKind == LEVEL_KAHN)
    {
        algoTitle = "KAHN'S TOPOLOGICAL SORT & CYCLE DETECTION";
        algoBody =
            "Kahn's algorithm orders tasks with prerequisites by tracking each task's indegree (number of unfinished dependencies). "
            "Only tasks with indegree 0 are ready to run; placing a task removes its outgoing edges and lowers its neighbours' indegrees. "
            "If unplaced tasks remain when the ready queue is empty, a directed cycle makes scheduling impossible.";
        howToPlayBody =
            "Play 2 rounds (Round A is a valid DAG; Round B hides a circular dependency trap). "
            "Click any blue task marked IN:0 to schedule it next. If no task has IN:0 while tasks remain, click IMPOSSIBLE. "
            "STEP advances one move free; RUN completes automatically (caps rating at 1 star).";
    }
    else if (currentLevelKind == LEVEL_BIPARTITE)
    {
        algoTitle = "BIPARTITE 2-COLOURING & ODD CYCLE DETECTION";
        algoBody =
            "A graph is bipartite if its vertices can be split into two teams (Red and Blue) so that no edge connects two vertices of the same colour. "
            "BFS 2-colouring assigns alternating colours layer by layer; a graph fails to be bipartite if and only if it contains an odd-length cycle.";
        howToPlayBody =
            "Play 2 rounds (Round A can be split cleanly; Round B contains an odd-cycle conflict). "
            "Click crew nodes on the map to toggle between Team Red and Team Blue until every edge links opposite teams, then press SUBMIT TEAMS. "
            "If an odd cycle makes a clean split impossible, press NOT BIPARTITE. STEP is free; RUN auto-solves (caps at 1 star).";
    }
    else if (currentLevelKind == LEVEL_CUTPOINTS)
    {
        algoTitle = "TARJAN'S DFS DISCOVERY & LOW-LINK (BRIDGES & CUT VERTICES)";
        algoBody =
            "One DFS assigns each district a discovery time (disc) and a low-link value (low): the earliest discovery time reachable from its subtree via back-edges. "
            "A tree edge (u, v) is a bridge if low[v] > disc[u]. "
            "A district u is a weak point (cut vertex) if it is the root with 2+ DFS children, or a non-root with a child v where low[v] >= disc[u].";
        howToPlayBody =
            "Phase 1: use STEP or RUN (both free here) to replay DFS discovery and low-link numbering. "
            "Phase 2: click every bridge street on the map and press SUBMIT. "
            "Phase 3: click every weak-point district (cut vertex) and press SUBMIT. Stay within your heat budget for up to 3 stars.";
    }
    else if (currentLevelKind == LEVEL_MAXFLOW)
    {
        algoTitle = "EDMONDS-KARP MAX FLOW & MIN-CUT THEOREM";
        algoBody =
            "Edmonds-Karp finds the maximum escape flow from Vault District (source) to Airfield (sink) by repeatedly finding a shortest augmenting path "
            "(fewest streets via BFS) in the residual graph - including reverse edges to reroute flow - and pushing its bottleneck capacity. "
            "When no augmenting path remains, maximum flow equals the minimum cut capacity separating source from sink.";
        howToPlayBody =
            "Stage 1: click districts from Vault District to Airfield to trace a shortest augmenting path with residual capacity > 0, then click PUSH FLOW (or CLEAR PATH). "
            "Stage 2: once max flow is reached, click districts to build source side S (Vault stays in S, Airfield outside S) and press SUBMIT. "
            "STEP is free; RUN finishes Stage 1 automatically (caps rating at 1 star).";
    }

    unsigned int hdrSize = (unsigned int)(popH * 0.072f);
    if (hdrSize < 28) hdrSize = 28;
    if (hdrSize > 42) hdrSize = 42;

    unsigned int subSize = (unsigned int)(popH * 0.044f);
    if (subSize < 20) subSize = 20;
    if (subSize > 28) subSize = 28;

    unsigned int secSize = (unsigned int)(popH * 0.046f);
    if (secSize < 22) secSize = 22;
    if (secSize > 28) secSize = 28;

    unsigned int bodySize = (unsigned int)(popH * 0.044f);
    if (bodySize < 20) bodySize = 20;
    if (bodySize > 26) bodySize = 26;

    float curY = popY + 34.0f;
    drawFittedText(window, headerStr, popX + popW / 2.0f, curY, innerW, hdrSize, sf::Color(248, 242, 236));
    curY += (float)hdrSize * 0.92f;

    drawFittedText(window, algoTitle, popX + popW / 2.0f, curY, innerW, subSize, sf::Color(255, 212, 72));
    curY += (float)subSize * 0.95f;

    sf::RectangleShape div1(sf::Vector2f(innerW, 1.5f));
    div1.setPosition(popX + padX, curY);
    div1.setFillColor(sf::Color(226, 30, 24, 150));
    window.draw(div1);
    curY += 16.0f;

    // Section 1: Algorithm & How It Works
    sf::Text sec1;
    sec1.setFont(font);
    sec1.setString("ALGORITHM & HOW IT WORKS");
    sec1.setCharacterSize(secSize);
    sec1.setLetterSpacing(2.2f);
    sec1.setFillColor(sf::Color(255, 212, 72));
    sec1.setPosition(popX + padX, curY);
    window.draw(sec1);
    curY += (float)secSize * 1.35f;

    float afterBody1Y = curY;
    drawWrappedText(window, algoBody, popX + padX, curY, innerW, bodySize, sf::Color(238, 232, 226), afterBody1Y);
    curY = afterBody1Y + 14.0f;

    sf::RectangleShape div2(sf::Vector2f(innerW, 1.0f));
    div2.setPosition(popX + padX, curY);
    div2.setFillColor(sf::Color(120, 45, 50, 140));
    window.draw(div2);
    curY += 14.0f;

    // Section 2: How to Play
    sf::Text sec2;
    sec2.setFont(font);
    sec2.setString("HOW TO PLAY THIS LEVEL");
    sec2.setCharacterSize(secSize);
    sec2.setLetterSpacing(2.2f);
    sec2.setFillColor(sf::Color(92, 235, 132));
    sec2.setPosition(popX + padX, curY);
    window.draw(sec2);
    curY += (float)secSize * 1.35f;

    float afterBody2Y = curY;
    drawWrappedText(window, howToPlayBody, popX + padX, curY, innerW, bodySize, sf::Color(238, 232, 226), afterBody2Y);

    // START MISSION button
    sf::RectangleShape okBtn = instructionOkButton;
    sf::Text okTxt = instructionOkText;
    if (instructionBtnHovered)
    {
        okBtn.setFillColor(sf::Color(200, 22, 24, 245));
        okBtn.setOutlineThickness(2.2f);
        okBtn.setOutlineColor(sf::Color(255, 212, 72));
        okTxt.setFillColor(sf::Color(255, 250, 244));
    }
    else
    {
        okBtn.setFillColor(sf::Color(128, 12, 16, 238));
        okBtn.setOutlineThickness(1.8f);
        okBtn.setOutlineColor(sf::Color(226, 30, 24));
        okTxt.setFillColor(sf::Color(248, 242, 236));
    }
    window.draw(okBtn);
    window.draw(okTxt);

    sf::Text keyHint;
    keyHint.setFont(font);
    keyHint.setString("CLICK START MISSION OR PRESS ENTER / SPACE TO BEGIN");
    keyHint.setCharacterSize(18);
    keyHint.setLetterSpacing(2.0f);
    keyHint.setFillColor(sf::Color(195, 188, 182));
    centerText(keyHint, popX + popW / 2.0f, popY + popH - 16.0f);
    window.draw(keyHint);
}

// draw level background, HUD, graph, side panel, and active popups
void LevelScreen::draw(sf::RenderWindow& window) const
{
    if (bgLoaded)
    {
        window.draw(bgSprite);
    }

    drawTopBar(window);
    drawBottomBar(window);

    if (hasError)
    {
        drawErrorOverlay(window);
        return;
    }

    if (currentLevelKind == LEVEL_TRAVERSAL)
    {
        drawPhaseBanner12(window);
        graphRenderer.draw(window);
        repViewer.draw(window);
        drawStatePanel12(window);

        if (logic12 != nullptr && logic12->getStatus() != STATUS_PLAYING)
        {
            resultView.draw(window);
        }
    }
    else if (currentLevelKind == LEVEL_DIJKSTRA)
    {
        drawPhaseBanner21(window);
        graphRenderer.draw(window);
        drawStatePanel21(window);

        if (logic21 != nullptr && logic21->getStatus() != STATUS_PLAYING)
        {
            resultView.draw(window);
        }
    }
    else if (currentLevelKind == LEVEL_BELLMAN)
    {
        drawPhaseBanner22(window);
        graphRenderer.draw(window);
        drawStatePanel22(window);

        if (logic22 != nullptr && logic22->getStatus() != STATUS_PLAYING)
        {
            resultView.draw(window);
        }
    }
    else if (currentLevelKind == LEVEL_KRUSKAL)
    {
        drawPhaseBanner31(window);
        graphRenderer.draw(window);
        drawStatePanel31(window);

        if (logic31 != nullptr && logic31->getStatus() != STATUS_PLAYING)
        {
            resultView.draw(window);
        }
    }
    else if (currentLevelKind == LEVEL_PRIM)
    {
        drawPhaseBanner32(window);
        graphRenderer.draw(window);
        drawStatePanel32(window);

        if (logic32 != nullptr && logic32->getStatus() != STATUS_PLAYING)
        {
            resultView.draw(window);
        }
    }
    else if (currentLevelKind == LEVEL_KAHN)
    {
        drawPhaseBanner41(window);
        graphRenderer.draw(window);
        drawStatePanel41(window);

        if (logic41 != nullptr && logic41->getStatus() != STATUS_PLAYING)
        {
            resultView.draw(window);
        }
    }
    else if (currentLevelKind == LEVEL_BIPARTITE)
    {
        drawPhaseBanner42(window);
        graphRenderer.draw(window);
        drawStatePanel42(window);

        if (logic42 != nullptr && logic42->getStatus() != STATUS_PLAYING)
        {
            resultView.draw(window);
        }
    }
    else if (currentLevelKind == LEVEL_CUTPOINTS)
    {
        drawPhaseBanner51(window);
        graphRenderer.draw(window);
        drawStatePanel51(window);

        if (logic51 != nullptr && logic51->getStatus() != STATUS_PLAYING)
        {
            resultView.draw(window);
        }
    }
    else if (currentLevelKind == LEVEL_MAXFLOW)
    {
        drawPhaseBanner52(window);
        graphRenderer.draw(window);
        drawStatePanel52(window);

        if (logic52 != nullptr && logic52->getStatus() != STATUS_PLAYING)
        {
            resultView.draw(window);
        }
    }
    else
    {
        graphRenderer.draw(window);
        repViewer.draw(window);
        questionBox.draw(window, logic);

        if (logic != nullptr && logic->getStatus() != STATUS_PLAYING)
        {
            resultView.draw(window);
        }
    }

    if (showInstructions)
    {
        drawInstructionPopup(window);
    }
}

int LevelScreen::getAction() const
{
    return action;
}

void LevelScreen::resetAction()
{
    action = LEVEL_ACTION_NONE;
    completedThisSession = false;
    bestStarsEarned = 0;
}

bool LevelScreen::isLevelCompleted() const
{
    return completedThisSession;
}

int LevelScreen::getEarnedStars() const
{
    return bestStarsEarned;
}

bool LevelScreen::isFailureScreenShown() const
{
    if (hasError)
    {
        return false;
    }
    if (currentLevelKind == LEVEL_MAXFLOW)
    {
        return (logic52 != nullptr && logic52->getStatus() == STATUS_LOST);
    }
    if (currentLevelKind == LEVEL_CUTPOINTS)
    {
        return (logic51 != nullptr && logic51->getStatus() == STATUS_LOST);
    }
    if (currentLevelKind == LEVEL_KRUSKAL)
    {
        return (logic31 != nullptr && logic31->getStatus() == STATUS_LOST);
    }
    if (currentLevelKind == LEVEL_PRIM)
    {
        return (logic32 != nullptr && logic32->getStatus() == STATUS_LOST);
    }
    if (currentLevelKind == LEVEL_KAHN)
    {
        return (logic41 != nullptr && logic41->getStatus() == STATUS_LOST);
    }
    if (currentLevelKind == LEVEL_BIPARTITE)
    {
        return (logic42 != nullptr && logic42->getStatus() == STATUS_LOST);
    }
    if (currentLevelKind == LEVEL_DIJKSTRA)
    {
        return (logic21 != nullptr && logic21->getStatus() == STATUS_LOST);
    }
    if (currentLevelKind == LEVEL_BELLMAN)
    {
        return (logic22 != nullptr && logic22->getStatus() == STATUS_LOST);
    }
    if (currentLevelKind == LEVEL_TRAVERSAL)
    {
        return (logic12 != nullptr && logic12->getStatus() == STATUS_LOST);
    }
    return (logic != nullptr && logic->getStatus() == STATUS_LOST);
}
