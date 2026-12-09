#include "ui/QuestionBox.h"
#include "engine/Validator.h"
using namespace std;

void QuestionBox::initializeEmpty()
{
    font = nullptr;
    panelX = 0.0f;
    panelY = 0.0f;
    panelW = 400.0f;
    panelH = 300.0f;
    questionType = Q_DEGREE;
    questionIndex = 0;
    totalQuestions = 0;
    questionText = "";
    answerButtons = nullptr;
    answerTexts = nullptr;
    answerLabels = nullptr;
    answerValues = nullptr;
    answerCount = 0;
    hoveredAnswer = -1;
    actionHovered = false;
    feedbackState = FEEDBACK_NONE;
    feedbackMessage = "";
}

void QuestionBox::clearAnswerButtons()
{
    delete[] answerButtons;
    answerButtons = nullptr;

    delete[] answerTexts;
    answerTexts = nullptr;

    delete[] answerLabels;
    answerLabels = nullptr;

    delete[] answerValues;
    answerValues = nullptr;

    answerCount = 0;
    hoveredAnswer = -1;
}

void QuestionBox::copyFrom(const QuestionBox& other)
{
    font = other.font;
    panelX = other.panelX;
    panelY = other.panelY;
    panelW = other.panelW;
    panelH = other.panelH;
    questionType = other.questionType;
    questionIndex = other.questionIndex;
    totalQuestions = other.totalQuestions;
    questionText = other.questionText;
    hoveredAnswer = other.hoveredAnswer;
    actionButton = other.actionButton;
    actionButtonText = other.actionButtonText;
    actionHovered = other.actionHovered;
    feedbackState = other.feedbackState;
    feedbackMessage = other.feedbackMessage;

    if (other.answerCount > 0 && other.answerLabels != nullptr)
    {
        answerCount = other.answerCount;
        answerButtons = new sf::RectangleShape[answerCount];
        answerTexts = new sf::Text[answerCount];
        answerLabels = new string[answerCount];
        answerValues = new int[answerCount];
        for (int i = 0; i < answerCount; i++)
        {
            answerButtons[i] = other.answerButtons[i];
            answerTexts[i] = other.answerTexts[i];
            answerLabels[i] = other.answerLabels[i];
            answerValues[i] = other.answerValues[i];
        }
    }
}

QuestionBox& QuestionBox::operator=(const QuestionBox& other)
{
    if (this == &other)
    {
        return *this;
    }
    clearAnswerButtons();
    copyFrom(other);
    return *this;
}

QuestionBox::~QuestionBox()
{
    clearAnswerButtons();
}

void QuestionBox::centerText(sf::Text& text, float x, float y) const
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    text.setPosition(x, y);
}

void QuestionBox::drawWrappedText(sf::RenderWindow& window, string text, float x, float y, float maxW, unsigned int charSize, sf::Color color, float& outBottomY) const
{
    if (font == nullptr)
    {
        outBottomY = y;
        return;
    }

    float lineStep = (float)charSize * 1.25f;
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
            probe.setFont(*font);
            probe.setString(testLine);
            probe.setCharacterSize(charSize);
            probe.setLetterSpacing(1.0f);

            if (probe.getLocalBounds().width > maxW && currentLine != "")
            {
                sf::Text drawLine;
                drawLine.setFont(*font);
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
        drawLine.setFont(*font);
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

// place option buttons and submit/next controls
void QuestionBox::layoutButtons()
{
    float pad = 14.0f;
    float innerW = panelW - 2.0f * pad;

    // Action button (SUBMIT / NEXT) pinned near the bottom right of the box
    float actW = innerW * 0.36f;
    if (actW < 110.0f) actW = 110.0f;
    float actH = panelH * 0.14f;
    if (actH < 32.0f) actH = 32.0f;
    if (actH > 44.0f) actH = 44.0f;

    float actX = panelX + panelW - pad - actW;
    float actY = panelY + panelH - pad - actH;
    actionButton.setSize(sf::Vector2f(actW, actH));
    actionButton.setPosition(actX, actY);

    if (font != nullptr)
    {
        actionButtonText.setFont(*font);
        unsigned int aSize = (unsigned int)(actH * 0.56f);
        if (aSize < 15) aSize = 15;
        actionButtonText.setCharacterSize(aSize);
        actionButtonText.setLetterSpacing(2.5f);
    }

    if (answerButtons == nullptr || answerTexts == nullptr || answerCount <= 0)
    {
        return;
    }

    float areaTop = panelY + panelH * 0.45f;
    float areaBottom = actY - panelH * 0.16f;
    float areaH = areaBottom - areaTop;
    if (areaH < 36.0f) areaH = 36.0f;

    if (questionType == Q_DEGREE || questionType == Q_MATRIX)
    {
        float gap = 8.0f;
        float btnW = (innerW - gap * (float)(answerCount - 1)) / (float)answerCount;
        float btnH = areaH * 0.65f;
        if (btnH < 34.0f) btnH = 34.0f;
        if (btnH > 50.0f) btnH = 50.0f;
        float by = areaTop + (areaH - btnH) / 2.0f;

        for (int i = 0; i < answerCount; i++)
        {
            float bx = panelX + pad + (float)i * (btnW + gap);
            answerButtons[i].setSize(sf::Vector2f(btnW, btnH));
            answerButtons[i].setPosition(bx, by);

            if (font != nullptr)
            {
                answerTexts[i].setFont(*font);
                answerTexts[i].setString(answerLabels[i]);
                unsigned int tSize = (unsigned int)(btnH * 0.56f);
                if (tSize < 16) tSize = 16;
                answerTexts[i].setCharacterSize(tSize);
                answerTexts[i].setLetterSpacing(2.0f);
                centerText(answerTexts[i], bx + btnW / 2.0f, by + btnH / 2.0f);
            }
        }
    }
    else if (questionType == Q_CHOICE)
    {
        float gap = 6.0f;
        float btnH = (areaH - gap * (float)(answerCount - 1)) / (float)answerCount;
        if (btnH < 26.0f) btnH = 26.0f;
        if (btnH > 38.0f) btnH = 38.0f;

        for (int i = 0; i < answerCount; i++)
        {
            float bx = panelX + pad;
            float by = areaTop + (float)i * (btnH + gap);
            answerButtons[i].setSize(sf::Vector2f(innerW, btnH));
            answerButtons[i].setPosition(bx, by);

            if (font != nullptr)
            {
                answerTexts[i].setFont(*font);
                answerTexts[i].setString(answerLabels[i]);
                unsigned int tSize = (unsigned int)(btnH * 0.58f);
                if (tSize < 14) tSize = 14;
                if (tSize > 20) tSize = 20;
                answerTexts[i].setCharacterSize(tSize);
                answerTexts[i].setLetterSpacing(1.5f);
                centerText(answerTexts[i], bx + innerW / 2.0f, by + btnH / 2.0f);
            }
        }
    }
}

void QuestionBox::setFont(const sf::Font* newFont)
{
    font = newFont;
    layoutButtons();
}

void QuestionBox::setArea(float newX, float newY, float newW, float newH)
{
    panelX = newX;
    panelY = newY;
    panelW = newW;
    panelH = newH;
    layoutButtons();
}

// load prompt text and controls for current question
void QuestionBox::loadQuestion(int index, int total, const Question& q, Graph* graph)
{
    clearAnswerButtons();

    questionIndex = index;
    totalQuestions = total;
    questionType = q.type;
    questionText = q.text;
    feedbackState = FEEDBACK_NONE;
    feedbackMessage = "";
    actionHovered = false;

    if (q.type == Q_DEGREE)
    {
        int maxDeg = (graph != nullptr) ? graph->getMaxDegree() : 4;
        answerCount = maxDeg + 3; // 0 to (largest degree + 2)
        answerButtons = new sf::RectangleShape[answerCount];
        answerTexts = new sf::Text[answerCount];
        answerLabels = new string[answerCount];
        answerValues = new int[answerCount];

        for (int i = 0; i < answerCount; i++)
        {
            answerValues[i] = i;
            answerLabels[i] = to_string(i);
        }
    }
    else if (q.type == Q_MATRIX)
    {
        answerCount = 2;
        answerButtons = new sf::RectangleShape[answerCount];
        answerTexts = new sf::Text[answerCount];
        answerLabels = new string[answerCount];
        answerValues = new int[answerCount];

        answerValues[0] = 0;
        answerLabels[0] = "0  (NO STREET)";
        answerValues[1] = 1;
        answerLabels[1] = "1  (DIRECT STREET)";
    }
    else if (q.type == Q_CHOICE && q.optionCount > 0 && q.options != nullptr)
    {
        answerCount = q.optionCount;
        answerButtons = new sf::RectangleShape[answerCount];
        answerTexts = new sf::Text[answerCount];
        answerLabels = new string[answerCount];
        answerValues = new int[answerCount];

        for (int i = 0; i < answerCount; i++)
        {
            answerValues[i] = i;
            answerLabels[i] = q.options[i];
        }
    }
    // For Q_NEIGHBOURS, answerCount remains 0 because selection happens on the graph canvas

    layoutButtons();
}

void QuestionBox::clearFeedback()
{
    feedbackState = FEEDBACK_NONE;
    feedbackMessage = "";
}

void QuestionBox::setFeedback(int newState, string newMessage)
{
    feedbackState = newState;
    feedbackMessage = newMessage;
}

int QuestionBox::getFeedbackState() const
{
    return feedbackState;
}

int QuestionBox::handleEvent(const sf::Event& event, const sf::RenderWindow& window, Level1_1* logic)
{
    if (logic == nullptr || logic->getStatus() != STATUS_PLAYING)
    {
        return QBOX_NONE;
    }

    bool solved = logic->isCurrentQuestionSolved();

    if (event.type == sf::Event::MouseMoved)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
        hoveredAnswer = -1;
        if (!solved && answerButtons != nullptr)
        {
            for (int i = 0; i < answerCount; i++)
            {
                if (answerButtons[i].getGlobalBounds().contains(mouse))
                {
                    hoveredAnswer = i;
                    break;
                }
            }
        }
        actionHovered = actionButton.getGlobalBounds().contains(mouse);
    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));

        if (!solved && answerButtons != nullptr)
        {
            for (int i = 0; i < answerCount; i++)
            {
                if (answerButtons[i].getGlobalBounds().contains(mouse))
                {
                    if (questionType == Q_DEGREE || questionType == Q_MATRIX)
                    {
                        logic->setNumber(answerValues[i]);
                    }
                    else if (questionType == Q_CHOICE)
                    {
                        logic->setOption(answerValues[i]);
                    }
                    feedbackState = FEEDBACK_NONE;
                    feedbackMessage = "";
                    return QBOX_ANSWER_CHANGED;
                }
            }
        }

        if (actionButton.getGlobalBounds().contains(mouse))
        {
            if (solved)
            {
                logic->nextQuestion();
                return QBOX_NEXT_PRESSED;
            }
            if (logic->hasAnswerReady())
            {
                int res = logic->submit();
                if (res == ANSWER_CORRECT)
                {
                    Validator validator;
                    string exp = validator.getExplanation(logic->getCurrentQuestion(), logic->getData()->getGraph());
                    feedbackState = FEEDBACK_CORRECT;
                    feedbackMessage = "OK - " + exp;
                    return QBOX_SUBMITTED_CORRECT;
                }
                else
                {
                    feedbackState = FEEDBACK_WRONG;
                    feedbackMessage = "X - Not quite. Try again. (+1 heat)";
                    return QBOX_SUBMITTED_WRONG;
                }
            }
        }
    }

    return QBOX_NONE;
}

// draw quiz panel, prompt, answer controls, and feedback
void QuestionBox::draw(sf::RenderWindow& window, const Level1_1* logic) const
{
    sf::RectangleShape panel(sf::Vector2f(panelW, panelH));
    panel.setPosition(panelX, panelY);
    panel.setFillColor(sf::Color(10, 6, 8, 148));
    panel.setOutlineThickness(1.8f);
    panel.setOutlineColor(sf::Color(200, 26, 24, 195));
    window.draw(panel);

    if (font == nullptr || logic == nullptr)
    {
        return;
    }

    float pad = 14.0f;
    float innerW = panelW - 2.0f * pad;

    // Header: "QUESTION n OF N"
    sf::Text hdr;
    hdr.setFont(*font);
    hdr.setString("QUESTION " + to_string(questionIndex + 1) + " OF " + to_string(totalQuestions));
    unsigned int hSize = (unsigned int)(panelH * 0.105f);
    if (hSize < 20) hSize = 20;
    if (hSize > 28) hSize = 28;
    hdr.setCharacterSize(hSize);
    hdr.setLetterSpacing(3.0f);
    hdr.setFillColor(sf::Color(226, 30, 24));
    hdr.setPosition(panelX + pad, panelY + 8.0f);
    window.draw(hdr);

    // Question prompt text
    unsigned int qSize = (unsigned int)(panelH * 0.088f);
    if (qSize < 19) qSize = 19;
    if (qSize > 25) qSize = 25;
    float textBottom = panelY + 42.0f;
    drawWrappedText(window, questionText, panelX + pad, panelY + 10.0f + (float)hSize * 1.15f,
        innerW, qSize, sf::Color(246, 240, 234), textBottom);

    // Plain-language HOW TO ANSWER hint line
    string howTo = "";
    if (questionType == Q_DEGREE)
    {
        howTo = "HOW TO ANSWER: Degree = how many streets touch this district. Count them in the LIST tab.";
    }
    else if (questionType == Q_NEIGHBOURS)
    {
        howTo = "HOW TO ANSWER: Click every district directly connected to it on the map, then press SUBMIT.";
    }
    else if (questionType == Q_MATRIX)
    {
        howTo = "HOW TO ANSWER: Look at the MATRIX tab. 1 means a street exists, 0 means none.";
    }
    else if (questionType == Q_CHOICE)
    {
        howTo = "HOW TO ANSWER: Pick the best answer, then press SUBMIT.";
    }

    if (howTo != "")
    {
        unsigned int hintSize = (unsigned int)(panelH * 0.072f);
        if (hintSize < 16) hintSize = 16;
        if (hintSize > 20) hintSize = 20;
        float hintBottom = textBottom;
        drawWrappedText(window, howTo, panelX + pad, textBottom + 3.0f,
            innerW, hintSize, sf::Color(255, 222, 130), hintBottom);
    }

    bool solved = logic->isCurrentQuestionSolved();

    // Draw answer controls
    if (questionType == Q_NEIGHBOURS)
    {
        float boxTop = panelY + panelH * 0.46f;
        float boxH = panelH * 0.22f;
        if (boxH < 42.0f) boxH = 42.0f;

        sf::RectangleShape selBox(sf::Vector2f(innerW, boxH));
        selBox.setPosition(panelX + pad, boxTop);
        selBox.setFillColor(sf::Color(18, 12, 16, 210));
        selBox.setOutlineThickness(1.4f);
        selBox.setOutlineColor(sf::Color(235, 190, 65, 190));
        window.draw(selBox);

        string selText = "SELECTED DISTRICTS: ";
        int sCount = logic->getSelectionCount();
        Graph* g = (logic->getData() != nullptr) ? logic->getData()->getGraph() : nullptr;
        if (sCount == 0)
        {
            selText += "(click vertices on the map canvas)";
        }
        else
        {
            for (int i = 0; i < sCount; i++)
            {
                if (i > 0)
                {
                    selText += ", ";
                }
                int vid = logic->getSelectedVertex(i);
                if (g != nullptr && g->hasVertex(vid))
                {
                    selText += to_string(vid) + " " + g->getVertex(vid).label;
                }
                else
                {
                    selText += to_string(vid);
                }
            }
        }

        unsigned int sSize = (unsigned int)(panelH * 0.080f);
        if (sSize < 18) sSize = 18;
        if (sSize > 24) sSize = 24;
        float dummyY = 0.0f;
        drawWrappedText(window, selText, panelX + pad + 10.0f, boxTop + 10.0f,
            innerW - 20.0f, sSize, sf::Color(255, 224, 120), dummyY);
    }
    else if (answerButtons != nullptr && answerTexts != nullptr)
    {
        for (int i = 0; i < answerCount; i++)
        {
            bool isSelected = false;
            if ((questionType == Q_DEGREE || questionType == Q_MATRIX) && logic->getPlayerNumber() == answerValues[i])
            {
                isSelected = true;
            }
            else if (questionType == Q_CHOICE && logic->getPlayerOption() == answerValues[i])
            {
                isSelected = true;
            }

            sf::RectangleShape btn = answerButtons[i];
            sf::Text txt = answerTexts[i];

            if (isSelected)
            {
                if (feedbackState == FEEDBACK_CORRECT)
                {
                    btn.setFillColor(sf::Color(30, 122, 62, 235));
                    btn.setOutlineThickness(2.4f);
                    btn.setOutlineColor(sf::Color(96, 238, 138));
                }
                else if (feedbackState == FEEDBACK_WRONG)
                {
                    btn.setFillColor(sf::Color(168, 24, 28, 235));
                    btn.setOutlineThickness(2.4f);
                    btn.setOutlineColor(sf::Color(255, 96, 96));
                }
                else
                {
                    btn.setFillColor(sf::Color(168, 122, 22, 225));
                    btn.setOutlineThickness(2.4f);
                    btn.setOutlineColor(sf::Color(255, 215, 80));
                }
                txt.setFillColor(sf::Color(255, 252, 244));
            }
            else if (!solved && i == hoveredAnswer)
            {
                btn.setFillColor(sf::Color(145, 16, 20, 225));
                btn.setOutlineThickness(1.8f);
                btn.setOutlineColor(sf::Color(226, 30, 24));
                txt.setFillColor(sf::Color(248, 242, 236));
            }
            else
            {
                btn.setFillColor(sf::Color(24, 12, 14, 215));
                btn.setOutlineThickness(1.2f);
                btn.setOutlineColor(sf::Color(135, 24, 28, 165));
                txt.setFillColor(sf::Color(220, 212, 206));
            }

            window.draw(btn);
            window.draw(txt);
        }
    }

    // Feedback strip on bottom-left (beside SUBMIT/NEXT button)
    float actLeft = actionButton.getPosition().x;
    float actTop = actionButton.getPosition().y;
    float actH = actionButton.getSize().y;

    if (feedbackState != FEEDBACK_NONE && feedbackMessage != "")
    {
        float fbW = actLeft - (panelX + pad) - 10.0f;
        float fbH = actH + 14.0f;
        float fbY = actTop - 7.0f;

        sf::RectangleShape fbBox(sf::Vector2f(fbW, fbH));
        fbBox.setPosition(panelX + pad, fbY);
        if (feedbackState == FEEDBACK_CORRECT)
        {
            fbBox.setFillColor(sf::Color(20, 78, 40, 225));
            fbBox.setOutlineThickness(1.6f);
            fbBox.setOutlineColor(sf::Color(92, 235, 132));
        }
        else
        {
            fbBox.setFillColor(sf::Color(105, 16, 20, 225));
            fbBox.setOutlineThickness(1.6f);
            fbBox.setOutlineColor(sf::Color(255, 92, 92));
        }
        window.draw(fbBox);

        unsigned int fbSize = (unsigned int)(panelH * 0.072f);
        if (fbSize < 16) fbSize = 16;
        if (fbSize > 20) fbSize = 20;
        float dummyY = 0.0f;
        drawWrappedText(window, feedbackMessage, panelX + pad + 8.0f, fbY + 6.0f,
            fbW - 16.0f, fbSize, sf::Color(248, 244, 238), dummyY);
    }

    // Draw SUBMIT or NEXT action button
    sf::RectangleShape actBtn = actionButton;
    sf::Text actTxt = actionButtonText;
    bool canAct = solved || logic->hasAnswerReady();

    if (solved)
    {
        bool isLast = (questionIndex + 1 >= totalQuestions);
        actTxt.setString(isLast ? "FINISH" : "NEXT");
        actBtn.setFillColor(actionHovered ? sf::Color(46, 162, 82, 245) : sf::Color(30, 120, 60, 235));
        actBtn.setOutlineThickness(2.0f);
        actBtn.setOutlineColor(sf::Color(100, 242, 140));
        actTxt.setFillColor(sf::Color(250, 250, 245));
    }
    else if (canAct)
    {
        actTxt.setString("SUBMIT");
        actBtn.setFillColor(actionHovered ? sf::Color(195, 18, 20, 245) : sf::Color(135, 12, 16, 235));
        actBtn.setOutlineThickness(2.0f);
        actBtn.setOutlineColor(sf::Color(235, 42, 34));
        actTxt.setFillColor(sf::Color(248, 244, 238));
    }
    else
    {
        actTxt.setString("SUBMIT");
        actBtn.setFillColor(sf::Color(38, 34, 36, 200));
        actBtn.setOutlineThickness(1.2f);
        actBtn.setOutlineColor(sf::Color(100, 96, 98, 160));
        actTxt.setFillColor(sf::Color(135, 130, 128));
    }

    centerText(actTxt, actBtn.getPosition().x + actBtn.getSize().x / 2.0f,
        actBtn.getPosition().y + actBtn.getSize().y / 2.0f);
    window.draw(actBtn);
    window.draw(actTxt);
}
