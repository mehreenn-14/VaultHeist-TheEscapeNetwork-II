#include "screens/CampaignScreen.h"
#include <cmath>
#include <iostream>
using namespace std;

void CampaignScreen::initializeEmpty()
{
    windowW = 1280.0f;
    windowH = 720.0f;
    mapWidth = 1920.0f;
    mapHeight = 3600.0f;
    mapScale = 1.0f;
    scrollY = 0.0f;
    maxScrollY = 0.0f;
    bgTexture = nullptr;
    bgLoaded = false;
    scoreManager = nullptr;
    routePointCount = 0;
    routePoints = nullptr;
    stopCount = 0;
    stopActs = nullptr;
    stopCodes = nullptr;
    stopTitles = nullptr;
    stopMapPos = nullptr;
    stopSegment = nullptr;
    stopLabelLeft = nullptr;
    topBarH = 86.0f;
    botBarH = 66.0f;
    backHovered = false;
    hoveredStop = -1;
    selectedLevelIndex = -1;
    action = CAMPAIGN_ACTION_NONE;
}

void CampaignScreen::clearMemory()
{
    delete bgTexture;
    bgTexture = nullptr;

    delete[] routePoints;
    routePoints = nullptr;
    routePointCount = 0;

    delete[] stopActs;
    stopActs = nullptr;

    delete[] stopCodes;
    stopCodes = nullptr;

    delete[] stopTitles;
    stopTitles = nullptr;

    delete[] stopMapPos;
    stopMapPos = nullptr;

    delete[] stopSegment;
    stopSegment = nullptr;

    delete[] stopLabelLeft;
    stopLabelLeft = nullptr;

    stopCount = 0;
}

// setup map coordinates, route line, and 10 level stops
void CampaignScreen::allocateMapData()
{
    clearMemory();

    bgTexture = new sf::Texture();

    mapWidth = 1920.0f;
    mapHeight = 3600.0f;
    mapScale = windowW / mapWidth;
    maxScrollY = mapHeight * mapScale - windowH;
    if (maxScrollY < 0.0f)
    {
        maxScrollY = 0.0f;
    }

    // Route polyline points in map pixels (Vault District at bottom to Airfield at top)
    routePointCount = 13;
    routePoints = new sf::Vector2f[routePointCount];
    routePoints[0]  = sf::Vector2f(560.0f,  3480.0f);
    routePoints[1]  = sf::Vector2f(560.0f,  3200.0f);
    routePoints[2]  = sf::Vector2f(920.0f,  2840.0f);
    routePoints[3]  = sf::Vector2f(920.0f,  2600.0f);
    routePoints[4]  = sf::Vector2f(1320.0f, 2200.0f);
    routePoints[5]  = sf::Vector2f(1320.0f, 1960.0f);
    routePoints[6]  = sf::Vector2f(920.0f,  1560.0f);
    routePoints[7]  = sf::Vector2f(920.0f,  1300.0f);
    routePoints[8]  = sf::Vector2f(560.0f,  940.0f);
    routePoints[9]  = sf::Vector2f(560.0f,  700.0f);
    routePoints[10] = sf::Vector2f(800.0f,  460.0f);
    routePoints[11] = sf::Vector2f(800.0f,  330.0f);
    routePoints[12] = sf::Vector2f(960.0f,  170.0f);

    // 10 campaign stops (map pixels, route segment index, label side L/R)
    stopCount = 10;
    stopActs = new int[stopCount];
    stopCodes = new string[stopCount];
    stopTitles = new string[stopCount];
    stopMapPos = new sf::Vector2f[stopCount];
    stopSegment = new int[stopCount];
    stopLabelLeft = new bool[stopCount];

    stopCodes[0] = "1.1"; stopTitles[0] = "MAP THE CITY";        stopActs[0] = 1; stopMapPos[0] = sf::Vector2f(560.0f,  3300.0f); stopSegment[0] = 0;  stopLabelLeft[0] = false;
    stopCodes[1] = "1.2"; stopTitles[1] = "SCOUT THE DISTRICTS"; stopActs[1] = 1; stopMapPos[1] = sf::Vector2f(740.0f,  3020.0f); stopSegment[1] = 1;  stopLabelLeft[1] = true;
    stopCodes[2] = "2.1"; stopTitles[2] = "FASTEST ESCAPE";      stopActs[2] = 2; stopMapPos[2] = sf::Vector2f(920.0f,  2720.0f); stopSegment[2] = 2;  stopLabelLeft[2] = false;
    stopCodes[3] = "2.2"; stopTitles[3] = "TOLL TRAP";           stopActs[3] = 2; stopMapPos[3] = sf::Vector2f(1120.0f, 2400.0f); stopSegment[3] = 3;  stopLabelLeft[3] = true;
    stopCodes[4] = "3.1"; stopTitles[4] = "BUILD THE TUNNEL";    stopActs[4] = 3; stopMapPos[4] = sf::Vector2f(1320.0f, 2080.0f); stopSegment[4] = 4;  stopLabelLeft[4] = false;
    stopCodes[5] = "3.2"; stopTitles[5] = "POWER THE DISTRICT";  stopActs[5] = 3; stopMapPos[5] = sf::Vector2f(1120.0f, 1760.0f); stopSegment[5] = 5;  stopLabelLeft[5] = false;
    stopCodes[6] = "4.1"; stopTitles[6] = "SCHEDULE THE HEIST";  stopActs[6] = 4; stopMapPos[6] = sf::Vector2f(920.0f,  1380.0f); stopSegment[6] = 6;  stopLabelLeft[6] = false;
    stopCodes[7] = "4.2"; stopTitles[7] = "CREW ASSIGNMENT";     stopActs[7] = 4; stopMapPos[7] = sf::Vector2f(740.0f,  1120.0f); stopSegment[7] = 7;  stopLabelLeft[7] = true;
    stopCodes[8] = "5.1"; stopTitles[8] = "FIND THE WEAK POINT"; stopActs[8] = 5; stopMapPos[8] = sf::Vector2f(680.0f,  580.0f);  stopSegment[8] = 9;  stopLabelLeft[8] = true;
    stopCodes[9] = "5.2"; stopTitles[9] = "ESCAPE CAPACITY";     stopActs[9] = 5; stopMapPos[9] = sf::Vector2f(800.0f,  400.0f);  stopSegment[9] = 10; stopLabelLeft[9] = false;
}

void CampaignScreen::copyFrom(const CampaignScreen& other)
{
    windowW = other.windowW;
    windowH = other.windowH;
    font = other.font;
    bgLoaded = other.bgLoaded;
    scoreManager = other.scoreManager;
    scrollY = other.scrollY;
    backHovered = other.backHovered;
    hoveredStop = other.hoveredStop;
    selectedLevelIndex = other.selectedLevelIndex;
    action = other.action;

    allocateMapData();

    if (bgLoaded && other.bgTexture != nullptr && bgTexture != nullptr)
    {
        *bgTexture = *(other.bgTexture);
        bgSprite.setTexture(*bgTexture);
        bgSprite.setScale(mapScale, mapScale);
    }
    setupFixedUI();
    clampScroll();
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

// position fixed top header, bottom bar, and back button
void CampaignScreen::setupFixedUI()
{
    topBarH = windowH * 0.115f;
    if (topBarH < 72.0f) topBarH = 72.0f;
    if (topBarH > 98.0f) topBarH = 98.0f;

    botBarH = windowH * 0.088f;
    if (botBarH < 56.0f) botBarH = 56.0f;
    if (botBarH > 74.0f) botBarH = 74.0f;

    float marginX = windowW * 0.022f;
    float btnW = windowW * 0.135f;
    if (btnW < 130.0f) btnW = 130.0f;
    float btnH = botBarH * 0.66f;
    float btnX = marginX;
    float btnY = windowH - botBarH + (botBarH - btnH) / 2.0f;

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

// keep vertical scroll inside map bounds
void CampaignScreen::clampScroll()
{
    if (scrollY < 0.0f)
    {
        scrollY = 0.0f;
    }
    if (scrollY > maxScrollY)
    {
        scrollY = maxScrollY;
    }
}

sf::Vector2f CampaignScreen::mapToScreen(sf::Vector2f mapPt) const
{
    return sf::Vector2f(mapPt.x * mapScale, mapPt.y * mapScale - scrollY);
}

// get clickable info card box next to a stop
sf::FloatRect CampaignScreen::getStopPlateRect(int index) const
{
    if (index < 0 || index >= stopCount || stopMapPos == nullptr || stopLabelLeft == nullptr)
    {
        return sf::FloatRect(0.0f, 0.0f, 0.0f, 0.0f);
    }

    sf::Vector2f center = mapToScreen(stopMapPos[index]);
    float ringR = 26.0f * mapScale;
    float plateW = 280.0f * mapScale;
    float plateH = 104.0f * mapScale;
    if (plateW < 195.0f) plateW = 195.0f;
    if (plateH < 72.0f) plateH = 72.0f;

    float gap = 16.0f * mapScale;
    if (gap < 10.0f) gap = 10.0f;

    float px = stopLabelLeft[index] ? (center.x - ringR - gap - plateW) : (center.x + ringR + gap);
    float py = center.y - plateH / 2.0f;

    return sf::FloatRect(px, py, plateW, plateH);
}

// check if mouse is over a stop ring or its card
int CampaignScreen::hitTestStop(sf::Vector2f mouse) const
{
    // Ignore clicks over fixed top header or bottom bar
    if (mouse.y < topBarH || mouse.y > windowH - botBarH)
    {
        return -1;
    }

    float hitR = 30.0f * mapScale;
    if (hitR < 22.0f) hitR = 22.0f;
    float hitRSq = hitR * hitR;

    for (int i = 0; i < stopCount; i++)
    {
        sf::Vector2f center = mapToScreen(stopMapPos[i]);
        float dx = mouse.x - center.x;
        float dy = mouse.y - center.y;
        if (dx * dx + dy * dy <= hitRSq)
        {
            return i;
        }
        if (getStopPlateRect(i).contains(mouse))
        {
            return i;
        }
    }
    return -1;
}

void CampaignScreen::centerText(sf::Text& text, float x, float y) const
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    text.setPosition(x, y);
}

void CampaignScreen::setScoreManager(ScoreManager* newScoreManager)
{
    scoreManager = newScoreManager;
}

int CampaignScreen::getStopStatus(int index) const
{
    // All ten stops are unlocked from the start; each stop shows AVAILABLE until completed
    if (index < 0 || index >= stopCount)
    {
        return STOP_LOCKED;
    }
    if (scoreManager != nullptr && scoreManager->isLevelCompleted(index))
    {
        return STOP_COMPLETED;
    }
    return STOP_AVAILABLE;
}

int CampaignScreen::getStopStars(int index) const
{
    if (scoreManager == nullptr || index < 0 || index >= stopCount)
    {
        return 0;
    }
    return scoreManager->getBestStars(index);
}

// scroll map to center the first unplayed stop
void CampaignScreen::focusActiveStop()
{
    // Scroll so the first AVAILABLE stop is centered on screen; otherwise Vault District at the bottom
    int targetIdx = -1;
    for (int i = 0; i < stopCount; i++)
    {
        if (getStopStatus(i) == STOP_AVAILABLE)
        {
            targetIdx = i;
            break;
        }
    }

    if (targetIdx >= 0 && stopMapPos != nullptr)
    {
        scrollY = stopMapPos[targetIdx].y * mapScale - windowH * 0.52f;
    }
    else
    {
        // Show Vault District at the bottom
        scrollY = maxScrollY;
    }
    clampScroll();
}

bool CampaignScreen::load()
{
    if (!font.loadFromFile("assets/fonts/BebasNeue-Regular.ttf"))
    {
        cout << "CampaignScreen error: could not load font assets/fonts/BebasNeue-Regular.ttf" << endl;
        return false;
    }

    if (bgTexture != nullptr && bgTexture->loadFromFile("assets/backgrounds/campaign_map_bg.png"))
    {
        bgTexture->setSmooth(true);
        bgSprite.setTexture(*bgTexture);
        sf::Vector2u sz = bgTexture->getSize();
        if (sz.x > 0 && sz.y > 0)
        {
            mapWidth = (float)sz.x;
            mapHeight = (float)sz.y;
            mapScale = windowW / mapWidth;
            maxScrollY = mapHeight * mapScale - windowH;
            if (maxScrollY < 0.0f) maxScrollY = 0.0f;
        }
        bgSprite.setScale(mapScale, mapScale);
        bgLoaded = true;
    }
    else
    {
        cout << "CampaignScreen warning: could not load assets/backgrounds/campaign_map_bg.png" << endl;
        bgLoaded = false;
    }

    setupFixedUI();
    focusActiveStop();
    return true;
}

void CampaignScreen::handleEvent(const sf::Event& event, const sf::RenderWindow& window)
{
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Escape)
        {
            action = CAMPAIGN_ACTION_BACK;
            return;
        }
        float keyStep = 85.0f;
        float pageStep = windowH * 0.65f;
        if (event.key.code == sf::Keyboard::Up)
        {
            scrollY -= keyStep;
            clampScroll();
            return;
        }
        if (event.key.code == sf::Keyboard::Down)
        {
            scrollY += keyStep;
            clampScroll();
            return;
        }
        if (event.key.code == sf::Keyboard::PageUp)
        {
            scrollY -= pageStep;
            clampScroll();
            return;
        }
        if (event.key.code == sf::Keyboard::PageDown)
        {
            scrollY += pageStep;
            clampScroll();
            return;
        }
    }
    else if (event.type == sf::Event::MouseWheelScrolled)
    {
        float wheelStep = 110.0f;
        scrollY -= event.mouseWheelScroll.delta * wheelStep;
        clampScroll();
        return;
    }
    else if (event.type == sf::Event::MouseMoved)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
        backHovered = backButton.getGlobalBounds().contains(mouse);
        hoveredStop = hitTestStop(mouse);
    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
        if (backButton.getGlobalBounds().contains(mouse))
        {
            action = CAMPAIGN_ACTION_BACK;
            return;
        }

        int hit = hitTestStop(mouse);
        if (hit >= 0)
        {
            int st = getStopStatus(hit);
            // Clicking AVAILABLE starts the level; clicking COMPLETED replays it; LOCKED does nothing
            if (st == STOP_AVAILABLE || st == STOP_COMPLETED)
            {
                selectedLevelIndex = hit;
                action = CAMPAIGN_ACTION_PLAY_LEVEL;
            }
        }
    }
}

void CampaignScreen::update()
{
    clampScroll();
}

// draw thick route segment with rounded joints
void CampaignScreen::drawThickLine(sf::RenderWindow& window, sf::Vector2f p1, sf::Vector2f p2, float thickness, sf::Color color) const
{
    float dx = p2.x - p1.x;
    float dy = p2.y - p1.y;
    float len = sqrt(dx * dx + dy * dy);
    if (len > 0.1f)
    {
        float angle = atan2(dy, dx) * 180.0f / 3.14159265f;
        sf::RectangleShape seg(sf::Vector2f(len, thickness));
        seg.setOrigin(0.0f, thickness / 2.0f);
        seg.setPosition(p1);
        seg.setRotation(angle);
        seg.setFillColor(color);
        window.draw(seg);
    }

    // Small circle at each joint for smooth polyline corners
    float r = thickness / 2.0f;
    sf::CircleShape cap1(r);
    cap1.setOrigin(r, r);
    cap1.setPosition(p1);
    cap1.setFillColor(color);
    window.draw(cap1);

    sf::CircleShape cap2(r);
    cap2.setOrigin(r, r);
    cap2.setPosition(p2);
    cap2.setFillColor(color);
    window.draw(cap2);
}

// draw green checkmark inside completed stop
void CampaignScreen::drawCheckMark(sf::RenderWindow& window, sf::Vector2f center, float size, sf::Color color) const
{
    sf::Vector2f pA(center.x - size * 0.48f, center.y + size * 0.04f);
    sf::Vector2f pB(center.x - size * 0.10f, center.y + size * 0.42f);
    sf::Vector2f pC(center.x + size * 0.52f, center.y - size * 0.36f);
    float thick = size * 0.22f;
    if (thick < 2.2f) thick = 2.2f;
    drawThickLine(window, pA, pB, thick, color);
    drawThickLine(window, pB, pC, thick, color);
}

// draw padlock icon inside locked stop
void CampaignScreen::drawPadlock(sf::RenderWindow& window, sf::Vector2f center, float size, sf::Color color) const
{
    // Shackle (upper outline rectangle)
    float shW = size * 0.52f;
    float shH = size * 0.44f;
    sf::RectangleShape shackle(sf::Vector2f(shW, shH));
    shackle.setOrigin(shW / 2.0f, shH);
    shackle.setPosition(center.x, center.y + size * 0.02f);
    shackle.setFillColor(sf::Color::Transparent);
    shackle.setOutlineThickness(2.0f);
    shackle.setOutlineColor(color);
    window.draw(shackle);

    // Lock body (solid rectangle)
    float bodyW = size * 0.80f;
    float bodyH = size * 0.56f;
    sf::RectangleShape body(sf::Vector2f(bodyW, bodyH));
    body.setOrigin(bodyW / 2.0f, 0.0f);
    body.setPosition(center.x, center.y - size * 0.04f);
    body.setFillColor(color);
    window.draw(body);
}

// draw mini star icon on completed level plate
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

// draw start and goal markers on the map
void CampaignScreen::drawTerminal(sf::RenderWindow& window, sf::Vector2f mapPt, string labelText, sf::Color ringCol) const
{
    sf::Vector2f p = mapToScreen(mapPt);
    float outerR = 30.0f * mapScale;
    float innerR = 18.0f * mapScale;

    sf::CircleShape outer(outerR);
    outer.setOrigin(outerR, outerR);
    outer.setPosition(p);
    outer.setFillColor(sf::Color(12, 8, 10, 220));
    outer.setOutlineThickness(3.0f);
    outer.setOutlineColor(ringCol);
    window.draw(outer);

    sf::CircleShape inner(innerR);
    inner.setOrigin(innerR, innerR);
    inner.setPosition(p);
    inner.setFillColor(ringCol);
    window.draw(inner);

    sf::Text lbl;
    lbl.setFont(font);
    lbl.setString(labelText);
    unsigned int lSize = (unsigned int)(24.0f * mapScale);
    if (lSize < 16) lSize = 16;
    if (lSize > 26) lSize = 26;
    lbl.setCharacterSize(lSize);
    lbl.setLetterSpacing(2.5f);
    lbl.setFillColor(sf::Color(250, 244, 236));

    sf::FloatRect lb = lbl.getLocalBounds();
    float padX = 12.0f;
    float padY = 6.0f;
    float boxW = lb.width + 2.0f * padX;
    float boxH = lb.height + 2.0f * padY + 4.0f;
    float boxX = p.x + outerR + 14.0f;
    float boxY = p.y - boxH / 2.0f;

    sf::RectangleShape plate(sf::Vector2f(boxW, boxH));
    plate.setPosition(boxX, boxY);
    plate.setFillColor(sf::Color(10, 6, 8, 228));
    plate.setOutlineThickness(1.6f);
    plate.setOutlineColor(ringCol);
    window.draw(plate);

    centerText(lbl, boxX + boxW / 2.0f, boxY + boxH / 2.0f);
    window.draw(lbl);
}

// draw scrollable city map, route, stop plates, and fixed bars
void CampaignScreen::draw(sf::RenderWindow& window) const
{
    // 1. Scrollable city map background (scaled to window width, vertical scroll only)
    if (bgLoaded)
    {
        sf::Sprite s = bgSprite;
        s.setPosition(0.0f, -scrollY);
        window.draw(s);
    }

    // 2. Act band labels: Act 1 at bottom (2880..3600) up to Act 5 at top (0..720)
    for (int act = 1; act <= 5; act++)
    {
        float bandTop = (float)(5 - act) * 720.0f;
        sf::Vector2f actPos = mapToScreen(sf::Vector2f(60.0f, bandTop + 28.0f));

        sf::Text actTxt;
        actTxt.setFont(font);
        actTxt.setString("ACT " + to_string(act));
        unsigned int aSize = (unsigned int)(64.0f * mapScale);
        if (aSize < 34) aSize = 34;
        if (aSize > 68) aSize = 68;
        actTxt.setCharacterSize(aSize);
        actTxt.setLetterSpacing(4.0f);
        actTxt.setFillColor(sf::Color(226, 30, 24, 230));
        actTxt.setOutlineThickness(2.0f);
        actTxt.setOutlineColor(sf::Color(10, 5, 7, 220));
        actTxt.setPosition(actPos);
        window.draw(actTxt);
    }

    // 3. Escape route polyline in code: dark casing (46 px), dim red (30 px), bright red up to last completed stop (30 px)
    if (routePoints != nullptr && routePointCount >= 2)
    {
        float casingW = 46.0f * mapScale;
        float routeW = 30.0f * mapScale;
        sf::Color casingCol(14, 10, 12, 235);
        sf::Color dimRedCol(115, 22, 24, 220);
        sf::Color brightRedCol(228, 32, 26, 248);

        for (int i = 0; i < routePointCount - 1; i++)
        {
            drawThickLine(window, mapToScreen(routePoints[i]), mapToScreen(routePoints[i + 1]), casingW, casingCol);
        }
        for (int i = 0; i < routePointCount - 1; i++)
        {
            drawThickLine(window, mapToScreen(routePoints[i]), mapToScreen(routePoints[i + 1]), routeW, dimRedCol);
        }

        // Find last COMPLETED stop and highlight exact path up to that stop
        int lastCompleted = -1;
        for (int i = 0; i < stopCount; i++)
        {
            if (getStopStatus(i) == STOP_COMPLETED)
            {
                lastCompleted = i;
            }
        }
        if (lastCompleted >= 0 && stopSegment != nullptr && stopMapPos != nullptr)
        {
            int endSeg = stopSegment[lastCompleted];
            for (int seg = 0; seg < endSeg && seg < routePointCount - 1; seg++)
            {
                drawThickLine(window, mapToScreen(routePoints[seg]), mapToScreen(routePoints[seg + 1]), routeW, brightRedCol);
            }
            if (endSeg >= 0 && endSeg < routePointCount)
            {
                drawThickLine(window, mapToScreen(routePoints[endSeg]), mapToScreen(stopMapPos[lastCompleted]), routeW, brightRedCol);
            }
        }
    }

    // 4. Route terminals: VAULT DISTRICT / START and AIRFIELD / GOAL
    drawTerminal(window, sf::Vector2f(560.0f, 3480.0f), "VAULT DISTRICT / START", sf::Color(250, 208, 72));
    drawTerminal(window, sf::Vector2f(960.0f, 170.0f), "AIRFIELD / GOAL", sf::Color(226, 30, 24));

    // 5. Campaign stops (ring + status cue + label plate)
    float ringR = 26.0f * mapScale;
    if (ringR < 17.0f) ringR = 17.0f;

    for (int i = 0; i < stopCount; i++)
    {
        sf::Vector2f center = mapToScreen(stopMapPos[i]);
        int st = getStopStatus(i);
        int stars = getStopStars(i);
        bool isHov = (i == hoveredStop) && (st == STOP_AVAILABLE || st == STOP_COMPLETED);

        sf::Color statusCol(125, 128, 136);
        sf::Color plateFill(16, 14, 18, 212);
        string statusBadge = "LOCKED";

        if (st == STOP_COMPLETED)
        {
            statusCol = sf::Color(92, 235, 132);
            plateFill = isHov ? sf::Color(22, 68, 38, 238) : sf::Color(12, 34, 22, 224);
            statusBadge = "OK";
        }
        else if (st == STOP_AVAILABLE)
        {
            statusCol = sf::Color(255, 212, 72);
            plateFill = isHov ? sf::Color(68, 48, 14, 242) : sf::Color(24, 16, 10, 228);
            statusBadge = "AVAILABLE";
        }

        // Stop ring
        sf::CircleShape ring(ringR);
        ring.setOrigin(ringR, ringR);
        ring.setPosition(center);
        ring.setFillColor(sf::Color(12, 8, 10, 235));
        ring.setOutlineThickness(isHov ? 4.5f : 3.4f);
        ring.setOutlineColor(statusCol);
        window.draw(ring);

        // Second status cue inside ring (never colour alone)
        if (st == STOP_COMPLETED)
        {
            drawCheckMark(window, center, ringR * 0.95f, statusCol);
        }
        else if (st == STOP_AVAILABLE)
        {
            float dotR = ringR * 0.42f;
            sf::CircleShape dot(dotR);
            dot.setOrigin(dotR, dotR);
            dot.setPosition(center);
            dot.setFillColor(statusCol);
            window.draw(dot);
        }
        else
        {
            drawPadlock(window, center, ringR * 0.85f, statusCol);
        }

        // Label plate
        sf::FloatRect pr = getStopPlateRect(i);
        sf::RectangleShape plate(sf::Vector2f(pr.width, pr.height));
        plate.setPosition(pr.left, pr.top);
        plate.setFillColor(plateFill);
        plate.setOutlineThickness(isHov ? 2.8f : 1.6f);
        plate.setOutlineColor(statusCol);
        window.draw(plate);

        float cx = pr.left + pr.width / 2.0f;

        // "LEVEL x.y"
        sf::Text codeTxt;
        codeTxt.setFont(font);
        codeTxt.setString("LEVEL " + stopCodes[i]);
        unsigned int cSize = (unsigned int)(pr.height * 0.27f);
        if (cSize < 14) cSize = 14;
        if (cSize > 22) cSize = 22;
        codeTxt.setCharacterSize(cSize);
        codeTxt.setLetterSpacing(2.5f);
        codeTxt.setFillColor((st == STOP_LOCKED) ? sf::Color(150, 150, 156) : sf::Color(250, 244, 238));
        centerText(codeTxt, cx, pr.top + pr.height * 0.22f);
        window.draw(codeTxt);

        // Mission title
        sf::Text titleTxt;
        titleTxt.setFont(font);
        titleTxt.setString(stopTitles[i]);
        unsigned int tSize = (unsigned int)(pr.height * 0.22f);
        if (tSize < 13) tSize = 13;
        if (tSize > 19) tSize = 19;
        titleTxt.setCharacterSize(tSize);
        titleTxt.setLetterSpacing(1.5f);
        titleTxt.setFillColor((st == STOP_LOCKED) ? sf::Color(132, 132, 138) : sf::Color(238, 230, 222));
        sf::FloatRect tb = titleTxt.getLocalBounds();
        if (tb.width > pr.width - 14.0f && tb.width > 1.0f)
        {
            unsigned int shrunk = (unsigned int)((float)tSize * ((pr.width - 14.0f) / tb.width));
            if (shrunk < 11) shrunk = 11;
            titleTxt.setCharacterSize(shrunk);
        }
        centerText(titleTxt, cx, pr.top + pr.height * 0.50f);
        window.draw(titleTxt);

        // Bottom status strip inside plate: OK + stars / AVAILABLE / LOCKED
        float stY = pr.top + pr.height * 0.79f;
        if (st == STOP_COMPLETED)
        {
            float pillW = 34.0f;
            float pillH = 18.0f;
            float pillX = pr.left + pr.width * 0.24f;
            sf::RectangleShape pill(sf::Vector2f(pillW, pillH));
            pill.setOrigin(pillW / 2.0f, pillH / 2.0f);
            pill.setPosition(pillX, stY);
            pill.setFillColor(statusCol);
            window.draw(pill);

            sf::Text okTxt;
            okTxt.setFont(font);
            okTxt.setString("OK");
            okTxt.setCharacterSize(13);
            okTxt.setLetterSpacing(1.5f);
            okTxt.setFillColor(sf::Color(10, 14, 12));
            centerText(okTxt, pillX, stY);
            window.draw(okTxt);

            float starStart = pr.left + pr.width * 0.50f;
            float starStep = 18.0f;
            for (int s = 0; s < 3; s++)
            {
                drawMiniStar(window, starStart + (float)s * starStep, stY, 7.2f, s < stars);
            }
        }
        else
        {
            float pillW = pr.width * 0.54f;
            float pillH = 18.0f;
            sf::RectangleShape pill(sf::Vector2f(pillW, pillH));
            pill.setOrigin(pillW / 2.0f, pillH / 2.0f);
            pill.setPosition(cx, stY);
            pill.setFillColor((st == STOP_AVAILABLE) ? statusCol : sf::Color(44, 44, 50));
            pill.setOutlineThickness(1.0f);
            pill.setOutlineColor(statusCol);
            window.draw(pill);

            sf::Text bTxt;
            bTxt.setFont(font);
            bTxt.setString(statusBadge);
            bTxt.setCharacterSize(13);
            bTxt.setLetterSpacing(2.0f);
            bTxt.setFillColor((st == STOP_AVAILABLE) ? sf::Color(14, 10, 8) : sf::Color(180, 180, 186));
            centerText(bTxt, cx, stY);
            window.draw(bTxt);
        }
    }

    // 6. Fixed UI layer on top (does not scroll)
    sf::RectangleShape header(sf::Vector2f(windowW, topBarH));
    header.setPosition(0.0f, 0.0f);
    header.setFillColor(sf::Color(10, 5, 7, 232));
    header.setOutlineThickness(1.8f);
    header.setOutlineColor(sf::Color(226, 30, 24, 195));
    window.draw(header);

    sf::Text hdrTitle;
    hdrTitle.setFont(font);
    hdrTitle.setString("CAMPAIGN MAP  |  ESCAPE ROUTE: VAULT DISTRICT TO AIRFIELD");
    unsigned int hSize = (unsigned int)(topBarH * 0.42f);
    if (hSize < 22) hSize = 22;
    if (hSize > 34) hSize = 34;
    hdrTitle.setCharacterSize(hSize);
    hdrTitle.setLetterSpacing(3.5f);
    hdrTitle.setFillColor(sf::Color(246, 240, 234));
    centerText(hdrTitle, windowW / 2.0f, topBarH * 0.34f);
    window.draw(hdrTitle);

    sf::Text hdrSub;
    hdrSub.setFont(font);
    hdrSub.setString("SCROLL TO FOLLOW THE ROUTE - CLICK AN AVAILABLE STOP TO START THE MISSION");
    unsigned int sSize = (unsigned int)(topBarH * 0.24f);
    if (sSize < 14) sSize = 14;
    if (sSize > 20) sSize = 20;
    hdrSub.setCharacterSize(sSize);
    hdrSub.setLetterSpacing(2.6f);
    hdrSub.setFillColor(sf::Color(226, 30, 24));
    centerText(hdrSub, windowW / 2.0f, topBarH * 0.74f);
    window.draw(hdrSub);

    // Fixed bottom bar with BACK TO MENU and legend
    sf::RectangleShape footer(sf::Vector2f(windowW, botBarH));
    footer.setPosition(0.0f, windowH - botBarH);
    footer.setFillColor(sf::Color(10, 5, 7, 232));
    footer.setOutlineThickness(1.8f);
    footer.setOutlineColor(sf::Color(226, 30, 24, 195));
    window.draw(footer);

    float marginX = windowW * 0.022f;
    sf::Text legend;
    legend.setFont(font);
    legend.setString("[AVAILABLE] GOLD + OUTLINE | [OK] GREEN + STARS | [LOCKED] GREY");
    unsigned int lSize = (unsigned int)(botBarH * 0.34f);
    if (lSize < 14) lSize = 14;
    if (lSize > 20) lSize = 20;
    legend.setCharacterSize(lSize);
    legend.setLetterSpacing(2.0f);
    legend.setFillColor(sf::Color(215, 205, 200));
    sf::FloatRect lb = legend.getLocalBounds();
    legend.setOrigin(lb.left + lb.width, lb.top + lb.height / 2.0f);
    legend.setPosition(windowW - marginX, windowH - botBarH / 2.0f);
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
