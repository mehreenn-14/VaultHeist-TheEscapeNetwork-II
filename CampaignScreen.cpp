#include "CampaignScreen.h"
#include <cmath>
#include <iostream>
using namespace std;

void CampaignScreen::initEmpty()
{
    windowW = 1280.0f;
    windowH = 720.0f;
    bgTexture = nullptr;
    bgLoaded = false;
    scoreManager = nullptr;
    stopCount = 0;
    stopActs = nullptr;
    stopCodes = nullptr;
    stopTitles = nullptr;
    stopPositions = nullptr;
    stopCards = nullptr;
    backHovered = false;
    hoveredStop = -1;
    selectedLevelIndex = -1;
    action = CAMPAIGN_ACTION_NONE;
}

void CampaignScreen::clearMemory()
{
    delete bgTexture;
    bgTexture = nullptr;

    delete[] stopActs;
    stopActs = nullptr;

    delete[] stopCodes;
    stopCodes = nullptr;

    delete[] stopTitles;
    stopTitles = nullptr;

    delete[] stopPositions;
    stopPositions = nullptr;

    delete[] stopCards;
    stopCards = nullptr;

    stopCount = 0;
}

void CampaignScreen::allocateStops()
{
    clearMemory();

    bgTexture = new sf::Texture();

    stopCount = 10;
    stopActs = new int[stopCount];
    stopCodes = new string[stopCount];
    stopTitles = new string[stopCount];
    stopPositions = new sf::Vector2f[stopCount];
    stopCards = new sf::RectangleShape[stopCount];

    // Mission numbers and titles from Deliverable 02 Section 3
    stopCodes[0] = "1.1"; stopTitles[0] = "Map the City";        stopActs[0] = 1;
    stopCodes[1] = "1.2"; stopTitles[1] = "Scout the Districts"; stopActs[1] = 1;
    stopCodes[2] = "2.1"; stopTitles[2] = "Fastest Escape";      stopActs[2] = 2;
    stopCodes[3] = "2.2"; stopTitles[3] = "Toll Trap";           stopActs[3] = 2;
    stopCodes[4] = "3.1"; stopTitles[4] = "Build the Tunnel";    stopActs[4] = 3;
    stopCodes[5] = "3.2"; stopTitles[5] = "Power the District";  stopActs[5] = 3;
    stopCodes[6] = "4.1"; stopTitles[6] = "Schedule the Heist";  stopActs[6] = 4;
    stopCodes[7] = "4.2"; stopTitles[7] = "Crew Assignment";     stopActs[7] = 4;
    stopCodes[8] = "5.1"; stopTitles[8] = "Find the Weak Point"; stopActs[8] = 5;
    stopCodes[9] = "5.2"; stopTitles[9] = "Escape Capacity";     stopActs[9] = 5;

    for (int i = 0; i < stopCount; i++)
    {
        stopPositions[i] = sf::Vector2f(0.0f, 0.0f);
    }
}

void CampaignScreen::copyFrom(const CampaignScreen& other)
{
    windowW = other.windowW;
    windowH = other.windowH;
    font = other.font;
    bgLoaded = other.bgLoaded;
    scoreManager = other.scoreManager; // borrowed pointer
    backHovered = other.backHovered;
    hoveredStop = other.hoveredStop;
    selectedLevelIndex = other.selectedLevelIndex;
    action = other.action;

    allocateStops();

    if (bgLoaded && other.bgTexture != nullptr && bgTexture != nullptr)
    {
        *bgTexture = *(other.bgTexture);
        bgSprite.setTexture(*bgTexture);
        fitBackground();
    }
    setupLayout();
}

CampaignScreen& CampaignScreen::operator=(const CampaignScreen& other)
{
    if (this == &other)
    {
        return *this;
    }
    clearMemory();
    copyFrom(other);
    return *this;
}

CampaignScreen::~CampaignScreen()
{
    clearMemory();
}

void CampaignScreen::centerText(sf::Text& text, float x, float y) const
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    text.setPosition(x, y);
}

void CampaignScreen::fitBackground()
{
    if (!bgLoaded || bgTexture == nullptr)
    {
        return;
    }
    sf::Vector2u size = bgTexture->getSize();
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

void CampaignScreen::setupLayout()
{
    float marginX = windowW * 0.03f;
    float topH = windowH * 0.12f;
    float botH = windowH * 0.10f;
    float mapTop = topH + windowH * 0.04f;
    float mapBot = windowH - botH - windowH * 0.03f;
    float mapW = windowW - 2.0f * marginX;
    float mapH = mapBot - mapTop;

    // 5 Act columns across the screen; each act holds 2 staggered street stops
    float colGap = mapW * 0.015f;
    float colW = (mapW - 4.0f * colGap) / 5.0f;

    float cardW = colW * 0.84f;
    float cardH = mapH * 0.25f;
    if (cardH < 86.0f) cardH = 86.0f;
    if (cardH > 140.0f) cardH = 140.0f;

    // Staggered vertical route running from Vault District (left) to Airfield (right)
    float* rowFractions = new float[10];
    rowFractions[0] = 0.72f; // 1.1 Vault District start (lower)
    rowFractions[1] = 0.34f; // 1.2 (upper)
    rowFractions[2] = 0.66f; // 2.1
    rowFractions[3] = 0.30f; // 2.2
    rowFractions[4] = 0.70f; // 3.1
    rowFractions[5] = 0.34f; // 3.2
    rowFractions[6] = 0.66f; // 4.1
    rowFractions[7] = 0.30f; // 4.2
    rowFractions[8] = 0.68f; // 5.1
    rowFractions[9] = 0.30f; // 5.2 Airfield goal (upper right)

    for (int i = 0; i < stopCount; i++)
    {
        int actIdx = stopActs[i] - 1; // 0..4
        float colX = marginX + (float)actIdx * (colW + colGap);
        float cx = colX + colW * 0.5f;
        float cy = mapTop + mapH * rowFractions[i];

        stopPositions[i] = sf::Vector2f(cx, cy);
        stopCards[i].setSize(sf::Vector2f(cardW, cardH));
        stopCards[i].setOrigin(cardW / 2.0f, cardH / 2.0f);
        stopCards[i].setPosition(cx, cy);
    }

    delete[] rowFractions;
    rowFractions = nullptr;

    // Back button in the bottom bar
    float btnW = windowW * 0.14f;
    if (btnW < 130.0f) btnW = 130.0f;
    float btnH = botH * 0.62f;
    float btnX = marginX;
    float btnY = windowH - botH * 0.80f;

    backButton.setSize(sf::Vector2f(btnW, btnH));
    backButton.setPosition(btnX, btnY);

    backButtonText.setFont(font);
    backButtonText.setString("BACK TO MENU");
    unsigned int bSize = (unsigned int)(btnH * 0.52f);
    if (bSize < 16) bSize = 16;
    if (bSize > 24) bSize = 24;
    backButtonText.setCharacterSize(bSize);
    backButtonText.setLetterSpacing(2.5f);
    centerText(backButtonText, btnX + btnW / 2.0f, btnY + btnH / 2.0f);
}

void CampaignScreen::setScoreManager(ScoreManager* newScoreManager)
{
    scoreManager = newScoreManager;
}

int CampaignScreen::getStopStatus(int index) const
{
    // Unlock rule: Level 1.1 is always AVAILABLE; Level 1.2 unlocks when 1.1 is COMPLETED;
    // Levels 2.1 to 5.2 remain LOCKED regardless of completion.
    if (index < 0 || index >= stopCount)
    {
        return STOP_LOCKED;
    }
    if (index >= 2)
    {
        return STOP_LOCKED;
    }
    if (scoreManager != nullptr && scoreManager->isLevelCompleted(index))
    {
        return STOP_COMPLETED;
    }
    if (index == 0)
    {
        return STOP_AVAILABLE;
    }
    if (index == 1 && scoreManager != nullptr && scoreManager->isLevelCompleted(0))
    {
        return STOP_AVAILABLE;
    }
    return STOP_LOCKED;
}

int CampaignScreen::getStopStars(int index) const
{
    if (scoreManager == nullptr || index < 0 || index >= stopCount)
    {
        return 0;
    }
    return scoreManager->getBestStars(index);
}

bool CampaignScreen::load()
{
    if (!font.loadFromFile("assets/fonts/BebasNeue-Regular.ttf"))
    {
        cout << "CampaignScreen error: could not load font assets/fonts/BebasNeue-Regular.ttf" << endl;
        return false;
    }

    if (bgTexture != nullptr && bgTexture->loadFromFile("assets/backgrounds/menu_bg.png"))
    {
        bgTexture->setSmooth(true);
        bgSprite.setTexture(*bgTexture);
        bgLoaded = true;
        fitBackground();
    }
    else
    {
        cout << "CampaignScreen warning: could not load assets/backgrounds/menu_bg.png" << endl;
        bgLoaded = false;
    }

    setupLayout();
    return true;
}

void CampaignScreen::handleEvent(const sf::Event& event, const sf::RenderWindow& window)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
    {
        action = CAMPAIGN_ACTION_BACK;
        return;
    }

    if (event.type == sf::Event::MouseMoved)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
        backHovered = backButton.getGlobalBounds().contains(mouse);

        hoveredStop = -1;
        if (stopCards != nullptr)
        {
            for (int i = 0; i < stopCount; i++)
            {
                if (stopCards[i].getGlobalBounds().contains(mouse))
                {
                    hoveredStop = i;
                    break;
                }
            }
        }
    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
        if (backButton.getGlobalBounds().contains(mouse))
        {
            action = CAMPAIGN_ACTION_BACK;
            return;
        }

        if (stopCards != nullptr)
        {
            for (int i = 0; i < stopCount; i++)
            {
                if (stopCards[i].getGlobalBounds().contains(mouse))
                {
                    // Clicking an AVAILABLE (or COMPLETED) stop starts that level; LOCKED does nothing
                    int st = getStopStatus(i);
                    if (st == STOP_AVAILABLE || st == STOP_COMPLETED)
                    {
                        selectedLevelIndex = i;
                        action = CAMPAIGN_ACTION_PLAY_LEVEL;
                    }
                    break;
                }
            }
        }
    }
}

void CampaignScreen::update()
{
    // Static map layout (no animations or scrolling required)
}

void CampaignScreen::drawStreetSegment(sf::RenderWindow& window, sf::Vector2f a, sf::Vector2f b, bool unlocked) const
{
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float len = sqrt(dx * dx + dy * dy);
    float angle = atan2(dy, dx) * 180.0f / 3.14159265f;

    // Outer asphalt road bed
    sf::RectangleShape road(sf::Vector2f(len, 14.0f));
    road.setOrigin(0.0f, 7.0f);
    road.setPosition(a);
    road.setRotation(angle);
    road.setFillColor(sf::Color(18, 12, 14, 225));
    road.setOutlineThickness(1.2f);
    road.setOutlineColor(unlocked ? sf::Color(226, 30, 24, 210) : sf::Color(115, 24, 28, 130));
    window.draw(road);

    // Dashed centre lane stripe
    int dashes = (int)(len / 24.0f);
    if (dashes < 2) dashes = 2;
    for (int d = 0; d < dashes; d++)
    {
        float t0 = ((float)d + 0.2f) / (float)dashes;
        float t1 = ((float)d + 0.7f) / (float)dashes;
        sf::Vector2f p0(a.x + dx * t0, a.y + dy * t0);
        sf::Vector2f p1(a.x + dx * t1, a.y + dy * t1);
        float dLen = sqrt((p1.x - p0.x) * (p1.x - p0.x) + (p1.y - p0.y) * (p1.y - p0.y));

        sf::RectangleShape dash(sf::Vector2f(dLen, 2.5f));
        dash.setOrigin(0.0f, 1.25f);
        dash.setPosition(p0);
        dash.setRotation(angle);
        dash.setFillColor(unlocked ? sf::Color(250, 205, 65, 220) : sf::Color(165, 36, 36, 120));
        window.draw(dash);
    }
}

void CampaignScreen::drawMiniStar(sf::RenderWindow& window, float cx, float cy, float outerR, bool filled) const
{
    sf::ConvexShape star(10);
    float innerR = outerR * 0.45f;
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
        star.setOutlineThickness(1.2f);
        star.setOutlineColor(sf::Color(255, 240, 175));
    }
    else
    {
        star.setFillColor(sf::Color(35, 30, 34));
        star.setOutlineThickness(1.0f);
        star.setOutlineColor(sf::Color(110, 105, 108));
    }
    window.draw(star);
}

void CampaignScreen::draw(sf::RenderWindow& window) const
{
    if (bgLoaded)
    {
        window.draw(bgSprite);
        sf::RectangleShape darkVeil(sf::Vector2f(windowW, windowH));
        darkVeil.setPosition(0.0f, 0.0f);
        darkVeil.setFillColor(sf::Color(6, 3, 5, 178));
        window.draw(darkVeil);
    }

    float marginX = windowW * 0.03f;
    float topH = windowH * 0.12f;
    float botH = windowH * 0.10f;
    float mapTop = topH + windowH * 0.04f;
    float mapBot = windowH - botH - windowH * 0.03f;
    float mapW = windowW - 2.0f * marginX;
    float mapH = mapBot - mapTop;

    // Header panel
    sf::RectangleShape header(sf::Vector2f(mapW, topH * 0.82f));
    header.setPosition(marginX, windowH * 0.02f);
    header.setFillColor(sf::Color(10, 5, 7, 228));
    header.setOutlineThickness(1.8f);
    header.setOutlineColor(sf::Color(226, 30, 24, 195));
    window.draw(header);

    sf::Text title;
    title.setFont(font);
    title.setString("CAMPAIGN MAP  |  ESCAPE ROUTE: VAULT DISTRICT TO AIRFIELD");
    unsigned int tSize = (unsigned int)(topH * 0.42f);
    if (tSize < 22) tSize = 22;
    if (tSize > 36) tSize = 36;
    title.setCharacterSize(tSize);
    title.setLetterSpacing(3.5f);
    title.setFillColor(sf::Color(246, 240, 234));
    centerText(title, windowW / 2.0f, windowH * 0.02f + (topH * 0.82f) * 0.36f);
    window.draw(title);

    sf::Text sub;
    sub.setFont(font);
    sub.setString("SELECT AN AVAILABLE DISTRICT STOP TO LAUNCH THE MISSION");
    unsigned int sSize = (unsigned int)(topH * 0.24f);
    if (sSize < 14) sSize = 14;
    if (sSize > 20) sSize = 20;
    sub.setCharacterSize(sSize);
    sub.setLetterSpacing(3.0f);
    sub.setFillColor(sf::Color(226, 30, 24));
    centerText(sub, windowW / 2.0f, windowH * 0.02f + (topH * 0.82f) * 0.76f);
    window.draw(sub);

    // 5 Act district zone columns ("ACT 1" to "ACT 5")
    float colGap = mapW * 0.015f;
    float colW = (mapW - 4.0f * colGap) / 5.0f;

    for (int a = 0; a < 5; a++)
    {
        float colX = marginX + (float)a * (colW + colGap);
        sf::RectangleShape zone(sf::Vector2f(colW, mapH));
        zone.setPosition(colX, mapTop);
        zone.setFillColor(sf::Color(10, 6, 8, 175));
        zone.setOutlineThickness(1.4f);
        zone.setOutlineColor((a == 0) ? sf::Color(226, 30, 24, 195) : sf::Color(130, 22, 26, 130));
        window.draw(zone);

        // Act header strip
        float actHdrH = mapH * 0.095f;
        sf::RectangleShape actHdr(sf::Vector2f(colW, actHdrH));
        actHdr.setPosition(colX, mapTop);
        actHdr.setFillColor((a == 0) ? sf::Color(125, 12, 16, 220) : sf::Color(28, 10, 14, 215));
        window.draw(actHdr);

        sf::Text actText;
        actText.setFont(font);
        actText.setString("ACT " + to_string(a + 1));
        unsigned int aSize = (unsigned int)(actHdrH * 0.62f);
        if (aSize < 16) aSize = 16;
        if (aSize > 26) aSize = 26;
        actText.setCharacterSize(aSize);
        actText.setLetterSpacing(3.5f);
        actText.setFillColor(sf::Color(246, 240, 234));
        centerText(actText, colX + colW / 2.0f, mapTop + actHdrH / 2.0f);
        window.draw(actText);
    }

    // Origin & destination markers
    sf::Text startLbl;
    startLbl.setFont(font);
    startLbl.setString("START: VAULT DISTRICT");
    startLbl.setCharacterSize(16);
    startLbl.setLetterSpacing(2.0f);
    startLbl.setFillColor(sf::Color(250, 208, 72));
    startLbl.setPosition(marginX + 10.0f, mapBot - 26.0f);
    window.draw(startLbl);

    sf::Text endLbl;
    endLbl.setFont(font);
    endLbl.setString("GOAL: AIRFIELD");
    endLbl.setCharacterSize(16);
    endLbl.setLetterSpacing(2.0f);
    endLbl.setFillColor(sf::Color(226, 30, 24));
    sf::FloatRect eb = endLbl.getLocalBounds();
    endLbl.setPosition(marginX + mapW - eb.width - 14.0f, mapBot - 26.0f);
    window.draw(endLbl);

    // Draw connected street path between consecutive stops (0 -> 1 -> ... -> 9)
    if (stopPositions != nullptr)
    {
        for (int i = 0; i < stopCount - 1; i++)
        {
            bool segUnlocked = (getStopStatus(i) == STOP_COMPLETED);
            drawStreetSegment(window, stopPositions[i], stopPositions[i + 1], segUnlocked);
        }
    }

    // Draw the 10 level stops with status + second cues
    if (stopCards != nullptr && stopPositions != nullptr)
    {
        for (int i = 0; i < stopCount; i++)
        {
            sf::Vector2f pos = stopPositions[i];
            sf::RectangleShape card = stopCards[i];
            float cw = card.getSize().x;
            float ch = card.getSize().y;
            int st = getStopStatus(i);
            int starsEarned = getStopStars(i);
            bool isHov = (i == hoveredStop) && (st == STOP_AVAILABLE || st == STOP_COMPLETED);

            sf::Color fillCol(28, 28, 32, 230);
            sf::Color outCol(115, 118, 124, 195);
            float outThick = 1.6f;
            string badgeText = "LOCKED";
            sf::Color badgeCol(115, 118, 124);

            if (st == STOP_AVAILABLE)
            {
                fillCol = isHov ? sf::Color(68, 48, 14, 242) : sf::Color(36, 24, 10, 238);
                outCol = sf::Color(255, 212, 72);
                outThick = isHov ? 3.4f : 2.6f;
                badgeText = "AVAILABLE";
                badgeCol = sf::Color(255, 212, 72);

                // Second-cue outer gold outline ring for AVAILABLE stops
                sf::RectangleShape outerFrame(sf::Vector2f(cw + 8.0f, ch + 8.0f));
                outerFrame.setOrigin((cw + 8.0f) / 2.0f, (ch + 8.0f) / 2.0f);
                outerFrame.setPosition(pos);
                outerFrame.setFillColor(sf::Color::Transparent);
                outerFrame.setOutlineThickness(1.4f);
                outerFrame.setOutlineColor(sf::Color(255, 212, 72, 165));
                window.draw(outerFrame);
            }
            else if (st == STOP_COMPLETED)
            {
                fillCol = isHov ? sf::Color(24, 88, 48, 242) : sf::Color(16, 58, 34, 238);
                outCol = sf::Color(92, 235, 132);
                outThick = isHov ? 3.2f : 2.4f;
                badgeText = "OK";
                badgeCol = sf::Color(92, 235, 132);
            }

            card.setFillColor(fillCol);
            card.setOutlineThickness(outThick);
            card.setOutlineColor(outCol);
            window.draw(card);

            // Level number (e.g., "1.1")
            sf::Text codeTxt;
            codeTxt.setFont(font);
            codeTxt.setString("LEVEL " + stopCodes[i]);
            unsigned int cSize = (unsigned int)(ch * 0.24f);
            if (cSize < 15) cSize = 15;
            if (cSize > 24) cSize = 24;
            codeTxt.setCharacterSize(cSize);
            codeTxt.setLetterSpacing(2.5f);
            codeTxt.setFillColor((st == STOP_LOCKED) ? sf::Color(155, 155, 160) : sf::Color(250, 244, 238));
            centerText(codeTxt, pos.x, pos.y - ch * 0.28f);
            window.draw(codeTxt);

            // Mission title from manual Section 3
            sf::Text titleTxt;
            titleTxt.setFont(font);
            titleTxt.setString(stopTitles[i]);
            unsigned int mSize = (unsigned int)(ch * 0.20f);
            if (mSize < 13) mSize = 13;
            if (mSize > 20) mSize = 20;
            titleTxt.setCharacterSize(mSize);
            titleTxt.setLetterSpacing(1.2f);
            titleTxt.setFillColor((st == STOP_LOCKED) ? sf::Color(135, 135, 140) : sf::Color(238, 230, 222));

            sf::FloatRect tb = titleTxt.getLocalBounds();
            if (tb.width > cw - 14.0f && tb.width > 1.0f)
            {
                unsigned int shrunk = (unsigned int)((float)mSize * ((cw - 14.0f) / tb.width));
                if (shrunk < 11) shrunk = 11;
                titleTxt.setCharacterSize(shrunk);
            }
            centerText(titleTxt, pos.x, pos.y + ch * 0.02f);
            window.draw(titleTxt);

            // Status second-cue pill at bottom of card (and stars if COMPLETED)
            if (st == STOP_COMPLETED)
            {
                sf::Text okTxt;
                okTxt.setFont(font);
                okTxt.setString("OK");
                okTxt.setCharacterSize(14);
                okTxt.setLetterSpacing(1.5f);
                okTxt.setFillColor(sf::Color(10, 14, 12));

                float pillW = 34.0f;
                float pillH = 20.0f;
                float pillX = pos.x - cw * 0.27f;
                float pillY = pos.y + ch * 0.30f;

                sf::RectangleShape pill(sf::Vector2f(pillW, pillH));
                pill.setOrigin(pillW / 2.0f, pillH / 2.0f);
                pill.setPosition(pillX, pillY);
                pill.setFillColor(badgeCol);
                window.draw(pill);
                centerText(okTxt, pillX, pillY);
                window.draw(okTxt);

                // Stars earned
                float starStart = pos.x + cw * 0.04f;
                float starStep = 18.0f;
                for (int s = 0; s < 3; s++)
                {
                    drawMiniStar(window, starStart + (float)s * starStep, pillY, 7.5f, s < starsEarned);
                }
            }
            else
            {
                float pillW = cw * 0.56f;
                float pillH = ch * 0.21f;
                if (pillH < 18.0f) pillH = 18.0f;
                float pillY = pos.y + ch * 0.30f;

                sf::RectangleShape pill(sf::Vector2f(pillW, pillH));
                pill.setOrigin(pillW / 2.0f, pillH / 2.0f);
                pill.setPosition(pos.x, pillY);
                pill.setFillColor((st == STOP_AVAILABLE) ? badgeCol : sf::Color(48, 48, 54));
                pill.setOutlineThickness(1.0f);
                pill.setOutlineColor(badgeCol);
                window.draw(pill);

                sf::Text bTxt;
                bTxt.setFont(font);
                bTxt.setString(badgeText);
                unsigned int bSize = (unsigned int)(pillH * 0.68f);
                if (bSize < 12) bSize = 12;
                bTxt.setCharacterSize(bSize);
                bTxt.setLetterSpacing(2.0f);
                bTxt.setFillColor((st == STOP_AVAILABLE) ? sf::Color(14, 10, 8) : sf::Color(185, 185, 190));
                centerText(bTxt, pos.x, pillY);
                window.draw(bTxt);
            }
        }
    }

    // Legend strip in bottom bar (right of Back button)
    sf::Text legend;
    legend.setFont(font);
    legend.setString("LEGEND:   [AVAILABLE] GOLD + OUTLINE   |   [OK] GREEN + STARS   |   [LOCKED] GREY");
    unsigned int lSize = (unsigned int)(botH * 0.30f);
    if (lSize < 14) lSize = 14;
    if (lSize > 20) lSize = 20;
    legend.setCharacterSize(lSize);
    legend.setLetterSpacing(2.0f);
    legend.setFillColor(sf::Color(205, 195, 190));
    sf::FloatRect lb = legend.getLocalBounds();
    legend.setOrigin(lb.left + lb.width, lb.top + lb.height / 2.0f);
    legend.setPosition(windowW - marginX, backButton.getPosition().y + backButton.getSize().y / 2.0f);
    window.draw(legend);

    // Back button
    sf::RectangleShape btn = backButton;
    sf::Text bTxt = backButtonText;
    if (backHovered)
    {
        btn.setFillColor(sf::Color(195, 18, 20, 245));
        btn.setOutlineThickness(2.0f);
        btn.setOutlineColor(sf::Color(255, 210, 80));
        bTxt.setFillColor(sf::Color(255, 250, 244));
    }
    else
    {
        btn.setFillColor(sf::Color(120, 10, 14, 232));
        btn.setOutlineThickness(1.8f);
        btn.setOutlineColor(sf::Color(226, 30, 24));
        bTxt.setFillColor(sf::Color(244, 238, 232));
    }
    window.draw(btn);
    window.draw(bTxt);
}

int CampaignScreen::getAction() const
{
    return action;
}

int CampaignScreen::getSelectedLevelIndex() const
{
    return selectedLevelIndex;
}

void CampaignScreen::resetAction()
{
    action = CAMPAIGN_ACTION_NONE;
    selectedLevelIndex = -1;
}
