#include "LevelScreen.h"
#include "Validator.h"
#include <iostream>
using namespace std;

void LevelScreen::initEmpty()
{
    windowW = 1280.0f;
    windowH = 720.0f;
    bgTextures = nullptr;
    bgTextureCount = 0;
    bgLoaded = false;
    controlButtons = nullptr;
    controlTexts = nullptr;
    controlLabels = nullptr;
    controlEnabled = nullptr;
    controlCount = 0;
    hoveredControl = -1;
    levelData = nullptr;
    logic = nullptr;
    topBarX = 0.0f;
    topBarY = 0.0f;
    topBarW = 0.0f;
    topBarH = 0.0f;
    botBarX = 0.0f;
    botBarY = 0.0f;
    botBarW = 0.0f;
    botBarH = 0.0f;
    action = LEVEL_ACTION_NONE;
    hasError = false;
    errorMessage = "";
    resultPopulated = false;
    completedThisSession = false;
    bestStarsEarned = 0;
}

void LevelScreen::clearDynamicMemory()
{
    delete[] bgTextures;
    bgTextures = nullptr;
    bgTextureCount = 0;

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

    bgTextureCount = 1;
    bgTextures = new sf::Texture[bgTextureCount];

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
    logic = other.logic;
    topBarX = other.topBarX;
    topBarY = other.topBarY;
    topBarW = other.topBarW;
    topBarH = other.topBarH;
    botBarX = other.botBarX;
    botBarY = other.botBarY;
    botBarW = other.botBarW;
    botBarH = other.botBarH;
    action = other.action;
    hasError = other.hasError;
    errorMessage = other.errorMessage;
    resultPopulated = other.resultPopulated;
    completedThisSession = other.completedThisSession;
    bestStarsEarned = other.bestStarsEarned;

    allocateDynamicMemory();
    if (bgLoaded && other.bgTextures != nullptr && bgTextures != nullptr)
    {
        bgTextures[0] = other.bgTextures[0];
        bgSprite.setTexture(bgTextures[0]);
        fitBackground();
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

// "cover" scaling matching StartupScreen and MainMenuScreen
void LevelScreen::fitBackground()
{
    if (!bgLoaded || bgTextures == nullptr)
    {
        return;
    }
    sf::Vector2u size = bgTextures[0].getSize();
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

void LevelScreen::setupLayout()
{
    float marginX = windowW * 0.018f;
    float marginY = windowH * 0.018f;
    float gap = windowW * 0.012f;

    topBarX = marginX;
    topBarY = marginY;
    topBarW = windowW - 2.0f * marginX;
    topBarH = windowH * 0.105f;

    botBarH = windowH * 0.088f;
    botBarX = marginX;
    botBarY = windowH - marginY - botBarH;
    botBarW = windowW - 2.0f * marginX;

    float midTop = topBarY + topBarH + marginY * 0.75f;
    float midBot = botBarY - marginY * 0.75f;
    float midH = midBot - midTop;

    float leftW = (topBarW - gap) * 0.54f;
    float rightW = (topBarW - gap) - leftW;
    float rightX = marginX + leftW + gap;

    float repH = (midH - marginY * 0.75f) * 0.50f;
    float qH = (midH - marginY * 0.75f) - repH;

    graphRenderer.setArea(marginX, midTop, leftW, midH);
    repViewer.setArea(rightX, midTop, rightW, repH);
    questionBox.setArea(rightX, midTop + repH + marginY * 0.75f, rightW, qH);
    resultView.setWindowSize(windowW, windowH);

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

    if (bgTextures != nullptr && bgTextures[0].loadFromFile("assets/backgrounds/level_bg_act1.png"))
    {
        bgTextures[0].setSmooth(true);
        bgSprite.setTexture(bgTextures[0]);
        bgLoaded = true;
        fitBackground();
    }
    else
    {
        cout << "LevelScreen warning: could not load assets/backgrounds/level_bg_act1.png" << endl;
        bgLoaded = false;
    }

    graphRenderer.setFont(&font);
    repViewer.setFont(&font);
    questionBox.setFont(&font);
    resultView.setFont(&font);
    setupLayout();
    return true;
}

void LevelScreen::startLevel(LevelData* newData, Level1_1* newLogic)
{
    levelData = newData;
    logic = newLogic;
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

    logic->setLevelData(levelData);
    logic->start();

    graphRenderer.setGraph(levelData->getGraph());
    repViewer.setGraph(levelData->getGraph());
    repViewer.setActiveTab(TAB_LIST);

    if (logic->getQuestionCount() > 0)
    {
        questionBox.loadQuestion(0, logic->getQuestionCount(),
            logic->getCurrentQuestion(), levelData->getGraph());
    }

    syncVisuals();
}

void LevelScreen::showError(string newErrorMessage)
{
    hasError = true;
    errorMessage = newErrorMessage;
    action = LEVEL_ACTION_NONE;
    levelData = nullptr;
    logic = nullptr;
}

void LevelScreen::syncVisuals()
{
    if (levelData == nullptr || logic == nullptr || levelData->getGraph() == nullptr)
    {
        return;
    }

    Graph* graph = levelData->getGraph();
    graphRenderer.clearStates();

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
    if (hasError || logic == nullptr)
    {
        return;
    }

    if (logic->getStatus() != STATUS_PLAYING && !resultPopulated)
    {
        resultView.populate(logic);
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

void LevelScreen::drawTopBar(sf::RenderWindow& window) const
{
    sf::RectangleShape bar(sf::Vector2f(topBarW, topBarH));
    bar.setPosition(topBarX, topBarY);
    bar.setFillColor(sf::Color(10, 5, 7, 228));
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

    if (logic != nullptr && logic->getQuestionCount() > 0)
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
}

void LevelScreen::drawBottomBar(sf::RenderWindow& window) const
{
    sf::RectangleShape bar(sf::Vector2f(botBarW, botBarH));
    bar.setPosition(botBarX, botBarY);
    bar.setFillColor(sf::Color(10, 5, 7, 228));
    bar.setOutlineThickness(1.8f);
    bar.setOutlineColor(sf::Color(200, 26, 24, 185));
    window.draw(bar);

    // Heat meter on the left (bar + numeric text as second cue)
    int curHeat = (logic != nullptr) ? logic->getHeat() : 0;
    int maxH = (logic != nullptr) ? logic->getMaxHeat() : 3;
    if (maxH <= 0) maxH = 3;

    sf::Text heatLbl;
    heatLbl.setFont(font);
    heatLbl.setString("HEAT  " + to_string(curHeat) + " / " + to_string(maxH));
    unsigned int hSize = (unsigned int)(botBarH * 0.42f);
    if (hSize < 16) hSize = 16;
    if (hSize > 26) hSize = 26;
    heatLbl.setCharacterSize(hSize);
    heatLbl.setLetterSpacing(2.5f);
    heatLbl.setFillColor((curHeat >= maxH - 1 && curHeat > 0) ? sf::Color(255, 86, 78) : sf::Color(240, 232, 226));
    sf::FloatRect hb = heatLbl.getLocalBounds();
    heatLbl.setOrigin(hb.left, hb.top + hb.height / 2.0f);
    heatLbl.setPosition(botBarX + 18.0f, botBarY + botBarH / 2.0f);
    window.draw(heatLbl);

    float meterX = botBarX + 18.0f + hb.width + 18.0f;
    float meterW = botBarW * 0.24f;
    float meterH = botBarH * 0.36f;
    float meterY = botBarY + (botBarH - meterH) / 2.0f;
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

void LevelScreen::draw(sf::RenderWindow& window) const
{
    if (bgLoaded)
    {
        window.draw(bgSprite);
        // Subtle dark veil so panels and graph stay crisp
        sf::RectangleShape veil(sf::Vector2f(windowW, windowH));
        veil.setPosition(0.0f, 0.0f);
        veil.setFillColor(sf::Color(4, 2, 4, 130));
        window.draw(veil);
    }

    drawTopBar(window);
    drawBottomBar(window);

    if (hasError)
    {
        drawErrorOverlay(window);
        return;
    }

    graphRenderer.draw(window);
    repViewer.draw(window);
    questionBox.draw(window, logic);

    if (logic != nullptr && logic->getStatus() != STATUS_PLAYING)
    {
        resultView.draw(window);
    }
}

int LevelScreen::getAction() const
{
    return action;
}

void LevelScreen::resetAction()
{
    action = LEVEL_ACTION_NONE;
}

bool LevelScreen::isLevelCompleted() const
{
    return completedThisSession;
}

int LevelScreen::getEarnedStars() const
{
    return bestStarsEarned;
}
