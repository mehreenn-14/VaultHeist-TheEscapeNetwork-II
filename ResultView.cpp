#include "ResultView.h"
#include "Validator.h"
#include <cmath>
using namespace std;

void ResultView::initEmpty()
{
    font = nullptr;
    windowW = 1280.0f;
    windowH = 720.0f;
    won = false;
    stars = 0;
    mistakes = 0;
    heat = 0;
    maxHeat = 3;
    levelTitle = "";
    refLines = nullptr;
    expLines = nullptr;
    lineCount = 0;
    buttons = nullptr;
    buttonTexts = nullptr;
    buttonLabels = nullptr;
    buttonEnabled = nullptr;
    buttonCount = 0;
    hoveredButton = -1;
}

void ResultView::clearMemory()
{
    delete[] refLines;
    refLines = nullptr;

    delete[] expLines;
    expLines = nullptr;
    lineCount = 0;

    delete[] buttons;
    buttons = nullptr;

    delete[] buttonTexts;
    buttonTexts = nullptr;

    delete[] buttonLabels;
    buttonLabels = nullptr;

    delete[] buttonEnabled;
    buttonEnabled = nullptr;
    buttonCount = 0;
}

void ResultView::allocateButtons()
{
    delete[] buttons;
    delete[] buttonTexts;
    delete[] buttonLabels;
    delete[] buttonEnabled;

    buttonCount = 3;
    buttons = new sf::RectangleShape[buttonCount];
    buttonTexts = new sf::Text[buttonCount];
    buttonLabels = new string[buttonCount];
    buttonEnabled = new bool[buttonCount];

    buttonLabels[0] = "RETRY";
    buttonLabels[1] = "BACK TO MAP";
    buttonLabels[2] = "NEXT LEVEL (LOCKED)";

    buttonEnabled[0] = true;
    buttonEnabled[1] = true;
    buttonEnabled[2] = false;
}

void ResultView::copyFrom(const ResultView& other)
{
    font = other.font;
    windowW = other.windowW;
    windowH = other.windowH;
    won = other.won;
    stars = other.stars;
    mistakes = other.mistakes;
    heat = other.heat;
    maxHeat = other.maxHeat;
    levelTitle = other.levelTitle;
    hoveredButton = other.hoveredButton;

    if (other.lineCount > 0 && other.refLines != nullptr && other.expLines != nullptr)
    {
        lineCount = other.lineCount;
        refLines = new string[lineCount];
        expLines = new string[lineCount];
        for (int i = 0; i < lineCount; i++)
        {
            refLines[i] = other.refLines[i];
            expLines[i] = other.expLines[i];
        }
    }

    allocateButtons();
    layoutButtons();
}

ResultView& ResultView::operator=(const ResultView& other)
{
    if (this == &other)
    {
        return *this;
    }
    clearMemory();
    copyFrom(other);
    return *this;
}

ResultView::~ResultView()
{
    clearMemory();
}

void ResultView::centerText(sf::Text& text, float x, float y) const
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    text.setPosition(x, y);
}

void ResultView::drawStarShape(sf::RenderWindow& window, float cx, float cy, float outerR, bool filled) const
{
    sf::ConvexShape star(10);
    float innerR = outerR * 0.44f;
    float pi = 3.14159265f;

    for (int i = 0; i < 10; i++)
    {
        float r = (i % 2 == 0) ? outerR : innerR;
        float angle = -pi / 2.0f + (float)i * (pi / 5.0f);
        star.setPoint(i, sf::Vector2f(cx + r * cos(angle), cy + r * sin(angle)));
    }

    if (filled)
    {
        star.setFillColor(sf::Color(250, 205, 60));
        star.setOutlineThickness(2.0f);
        star.setOutlineColor(sf::Color(255, 240, 175));
    }
    else
    {
        star.setFillColor(sf::Color(36, 30, 34));
        star.setOutlineThickness(1.6f);
        star.setOutlineColor(sf::Color(115, 108, 108));
    }
    window.draw(star);
}

void ResultView::layoutButtons()
{
    if (buttons == nullptr || buttonTexts == nullptr || buttonCount <= 0)
    {
        return;
    }

    float cardW = windowW * 0.78f;
    float cardH = windowH * 0.84f;
    float cardX = (windowW - cardW) / 2.0f;
    float cardY = (windowH - cardH) / 2.0f;

    float btnGap = cardW * 0.03f;
    float btnW = (cardW * 0.84f - 2.0f * btnGap) / 3.0f;
    float btnH = cardH * 0.085f;
    if (btnH < 38.0f) btnH = 38.0f;
    if (btnH > 52.0f) btnH = 52.0f;

    float startX = cardX + cardW * 0.08f;
    float btnY = cardY + cardH - btnH - cardH * 0.04f;

    for (int i = 0; i < buttonCount; i++)
    {
        float bx = startX + (float)i * (btnW + btnGap);
        buttons[i].setSize(sf::Vector2f(btnW, btnH));
        buttons[i].setPosition(bx, btnY);

        if (font != nullptr)
        {
            buttonTexts[i].setFont(*font);
            buttonTexts[i].setString(buttonLabels[i]);
            unsigned int tSize = (unsigned int)(btnH * 0.50f);
            if (tSize < 15) tSize = 15;
            if (tSize > 24) tSize = 24;
            buttonTexts[i].setCharacterSize(tSize);
            buttonTexts[i].setLetterSpacing(2.5f);
            centerText(buttonTexts[i], bx + btnW / 2.0f, btnY + btnH / 2.0f);
        }
    }
}

void ResultView::setFont(const sf::Font* newFont)
{
    font = newFont;
    layoutButtons();
}

void ResultView::setWindowSize(float newW, float newH)
{
    windowW = newW;
    windowH = newH;
    layoutButtons();
}

void ResultView::populate(const Level1_1* logic)
{
    delete[] refLines;
    refLines = nullptr;
    delete[] expLines;
    expLines = nullptr;
    lineCount = 0;
    hoveredButton = -1;

    if (logic == nullptr || logic->getData() == nullptr)
    {
        return;
    }

    LevelData* data = logic->getData();
    Graph* graph = data->getGraph();

    won = (logic->getStatus() == STATUS_WON);
    stars = logic->getStars();
    mistakes = logic->getMistakes();
    heat = logic->getHeat();
    maxHeat = logic->getMaxHeat();
    levelTitle = "LEVEL " + data->getId() + " - " + data->getTitle();

    int qCount = data->getQuestionCount();
    if (qCount > 0 && graph != nullptr)
    {
        lineCount = qCount;
        refLines = new string[lineCount];
        expLines = new string[lineCount];

        Validator validator;
        for (int i = 0; i < lineCount; i++)
        {
            const Question& q = data->getQuestion(i);
            string ans = validator.getReferenceAnswer(q, graph);
            string exp = validator.getExplanation(q, graph);
            refLines[i] = "Q" + to_string(i + 1) + ": " + ans;
            expLines[i] = exp;
        }
    }

    layoutButtons();
}

int ResultView::handleEvent(const sf::Event& event, const sf::RenderWindow& window)
{
    if (buttons == nullptr)
    {
        return RESULT_NONE;
    }

    if (event.type == sf::Event::MouseMoved)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
        hoveredButton = -1;
        for (int i = 0; i < buttonCount; i++)
        {
            if (buttonEnabled[i] && buttons[i].getGlobalBounds().contains(mouse))
            {
                hoveredButton = i;
                break;
            }
        }
    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
        for (int i = 0; i < buttonCount; i++)
        {
            if (buttonEnabled[i] && buttons[i].getGlobalBounds().contains(mouse))
            {
                if (i == 0)
                {
                    return RESULT_RETRY;
                }
                if (i == 1)
                {
                    return RESULT_BACK;
                }
            }
        }
    }

    return RESULT_NONE;
}

void ResultView::draw(sf::RenderWindow& window) const
{
    sf::RectangleShape backdrop(sf::Vector2f(windowW, windowH));
    backdrop.setPosition(0.0f, 0.0f);
    backdrop.setFillColor(sf::Color(0, 0, 0, 185));
    window.draw(backdrop);

    float cardW = windowW * 0.78f;
    float cardH = windowH * 0.84f;
    float cardX = (windowW - cardW) / 2.0f;
    float cardY = (windowH - cardH) / 2.0f;
    float cx = windowW / 2.0f;

    sf::RectangleShape card(sf::Vector2f(cardW, cardH));
    card.setPosition(cardX, cardY);
    card.setFillColor(sf::Color(10, 6, 8, 242));
    card.setOutlineThickness(2.2f);
    card.setOutlineColor(won ? sf::Color(86, 225, 128) : sf::Color(226, 30, 24));
    window.draw(card);

    if (font == nullptr)
    {
        return;
    }

    // Status header with second cue ("OK" or "X")
    sf::Text title;
    title.setFont(*font);
    title.setString(won ? "OK  |  MISSION COMPLETE" : "X  |  MISSION FAILED - HEAT EXHAUSTED");
    unsigned int titleSize = (unsigned int)(cardH * 0.068f);
    if (titleSize < 24) titleSize = 24;
    if (titleSize > 44) titleSize = 44;
    title.setCharacterSize(titleSize);
    title.setLetterSpacing(4.0f);
    title.setFillColor(won ? sf::Color(96, 238, 138) : sf::Color(245, 72, 68));
    centerText(title, cx, cardY + cardH * 0.075f);
    window.draw(title);

    sf::Text sub;
    sub.setFont(*font);
    sub.setString(levelTitle);
    unsigned int subSize = (unsigned int)(cardH * 0.036f);
    if (subSize < 16) subSize = 16;
    sub.setCharacterSize(subSize);
    sub.setLetterSpacing(3.0f);
    sub.setFillColor(sf::Color(220, 212, 206));
    centerText(sub, cx, cardY + cardH * 0.132f);
    window.draw(sub);

    // Stars row
    float starY = cardY + cardH * 0.205f;
    float starR = cardH * 0.034f;
    if (starR < 14.0f) starR = 14.0f;
    if (starR > 26.0f) starR = 26.0f;
    float starGap = starR * 3.0f;

    for (int s = 0; s < 3; s++)
    {
        float sx = cx + (float)(s - 1) * starGap;
        drawStarShape(window, sx, starY, starR, s < stars);
    }

    sf::Text stats;
    stats.setFont(*font);
    stats.setString("STARS: " + to_string(stars) + " / 3    |    MISTAKES: " + to_string(mistakes) +
        "    |    HEAT: " + to_string(heat) + " / " + to_string(maxHeat));
    unsigned int stSize = (unsigned int)(cardH * 0.033f);
    if (stSize < 15) stSize = 15;
    stats.setCharacterSize(stSize);
    stats.setLetterSpacing(2.5f);
    stats.setFillColor(sf::Color(245, 218, 125));
    centerText(stats, cx, cardY + cardH * 0.27f);
    window.draw(stats);

    // Reference answers + one-line explanations list
    float listX = cardX + cardW * 0.05f;
    float listW = cardW * 0.90f;
    float listTop = cardY + cardH * 0.315f;
    float listBottom = cardY + cardH * 0.845f;
    float listH = listBottom - listTop;

    sf::RectangleShape listPanel(sf::Vector2f(listW, listH));
    listPanel.setPosition(listX, listTop);
    listPanel.setFillColor(sf::Color(16, 10, 12, 215));
    listPanel.setOutlineThickness(1.2f);
    listPanel.setOutlineColor(sf::Color(175, 28, 28, 150));
    window.draw(listPanel);

    if (lineCount > 0 && refLines != nullptr && expLines != nullptr)
    {
        float pad = 10.0f;
        float rowH = (listH - 2.0f * pad) / (float)lineCount;
        unsigned int refSize = (unsigned int)(rowH * 0.36f);
        if (refSize < 12) refSize = 12;
        if (refSize > 18) refSize = 18;

        for (int i = 0; i < lineCount; i++)
        {
            float ry = listTop + pad + (float)i * rowH;

            sf::RectangleShape rowBg(sf::Vector2f(listW - 2.0f * pad, rowH - 4.0f));
            rowBg.setPosition(listX + pad, ry);
            rowBg.setFillColor((i % 2 == 0) ? sf::Color(24, 14, 17, 170) : sf::Color(18, 11, 14, 170));
            window.draw(rowBg);

            sf::Text rTxt;
            rTxt.setFont(*font);
            rTxt.setString(refLines[i] + "   --   " + expLines[i]);
            rTxt.setCharacterSize(refSize);
            rTxt.setLetterSpacing(1.0f);
            rTxt.setFillColor(sf::Color(235, 228, 222));

            sf::FloatRect rb = rTxt.getLocalBounds();
            float maxLineW = listW - 2.0f * pad - 18.0f;
            if (rb.width > maxLineW && rb.width > 1.0f)
            {
                unsigned int shrunk = (unsigned int)((float)refSize * (maxLineW / rb.width));
                if (shrunk < 11) shrunk = 11;
                rTxt.setCharacterSize(shrunk);
                rb = rTxt.getLocalBounds();
            }
            rTxt.setOrigin(rb.left, rb.top + rb.height / 2.0f);
            rTxt.setPosition(listX + pad + 9.0f, ry + (rowH - 4.0f) / 2.0f);
            window.draw(rTxt);
        }
    }

    // Buttons
    if (buttons != nullptr && buttonTexts != nullptr)
    {
        for (int i = 0; i < buttonCount; i++)
        {
            sf::RectangleShape btn = buttons[i];
            sf::Text txt = buttonTexts[i];

            if (!buttonEnabled[i])
            {
                btn.setFillColor(sf::Color(36, 34, 36, 195));
                btn.setOutlineThickness(1.2f);
                btn.setOutlineColor(sf::Color(95, 92, 95, 160));
                txt.setFillColor(sf::Color(130, 126, 126));
            }
            else if (i == hoveredButton)
            {
                btn.setFillColor(sf::Color(195, 18, 20, 245));
                btn.setOutlineThickness(2.2f);
                btn.setOutlineColor(sf::Color(255, 210, 80));
                txt.setFillColor(sf::Color(255, 250, 244));
            }
            else
            {
                btn.setFillColor(sf::Color(125, 10, 14, 235));
                btn.setOutlineThickness(1.8f);
                btn.setOutlineColor(sf::Color(226, 30, 24));
                txt.setFillColor(sf::Color(244, 238, 232));
            }

            window.draw(btn);
            window.draw(txt);
        }
    }
}
