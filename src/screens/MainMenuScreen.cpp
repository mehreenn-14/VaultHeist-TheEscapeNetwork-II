#include "screens/MainMenuScreen.h"
#include <cmath>
#include <iostream>
using namespace std;

void MainMenuScreen::centerText(sf::Text& text, float x, float y)
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    text.setPosition(x, y);
}

void MainMenuScreen::alignTextLeft(sf::Text& text, float x, float y)
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left, bounds.top + bounds.height / 2.0f);
    text.setPosition(x, y);
}

void MainMenuScreen::fitTextWidth(sf::Text& text, float maxWidth)
{
    sf::FloatRect bounds = text.getLocalBounds();
    if (bounds.width > maxWidth && bounds.width > 1.0f)
    {
        float ratio = maxWidth / bounds.width;
        unsigned int curSize = text.getCharacterSize();
        unsigned int newSize = (unsigned int)(curSize * ratio);
        if (newSize < 12)
        {
            newSize = 12;
        }
        text.setCharacterSize(newSize);
    }
}

// make angled corner box shape for menu panels
void MainMenuScreen::buildChamferBox(sf::ConvexShape& shape, float x, float y, float w, float h, float cutTL, float cutTR, float cutBR, float cutBL)
{
    shape.setPointCount(8);
    shape.setPoint(0, sf::Vector2f(x + cutTL, y));
    shape.setPoint(1, sf::Vector2f(x + w - cutTR, y));
    shape.setPoint(2, sf::Vector2f(x + w, y + cutTR));
    shape.setPoint(3, sf::Vector2f(x + w, y + h - cutBR));
    shape.setPoint(4, sf::Vector2f(x + w - cutBR, y + h));
    shape.setPoint(5, sf::Vector2f(x + cutBL, y + h));
    shape.setPoint(6, sf::Vector2f(x, y + h - cutBL));
    shape.setPoint(7, sf::Vector2f(x, y + cutTL));
}

void MainMenuScreen::setupLineSegment(sf::RectangleShape& line, sf::Vector2f a, sf::Vector2f b, float thickness, sf::Color color)
{
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float len = sqrt(dx * dx + dy * dy);
    float angle = atan2(dy, dx) * 180.0f / 3.14159265f;

    line.setSize(sf::Vector2f(len, thickness));
    line.setOrigin(0.0f, thickness / 2.0f);
    line.setPosition(a);
    line.setRotation(angle);
    line.setFillColor(color);
}

// scale menu background to fill the window
void MainMenuScreen::fitBackground()
{
    sf::Vector2u size = bgTexture.getSize();
    float scaleX = windowW / size.x;
    float scaleY = windowH / size.y;
    float scale = scaleX;
    if (scaleY > scaleX)
    {
        scale = scaleY;
    }
    bgSprite.setScale(scale, scale);
    bgSprite.setPosition((windowW - size.x * scale) / 2.0f, (windowH - size.y * scale) / 2.0f);
}

// setup how-to-play popup panel and text
void MainMenuScreen::setupHelp()
{
    float cx = windowW / 2.0f;
    float cy = windowH / 2.0f;

    helpBackdrop.setSize(sf::Vector2f(windowW, windowH));
    helpBackdrop.setPosition(0.0f, 0.0f);
    helpBackdrop.setFillColor(sf::Color(0, 0, 0, 150));

    helpPanel.setSize(sf::Vector2f(windowW * 0.62f, windowH * 0.78f));
    helpPanel.setOrigin(helpPanel.getSize().x / 2.0f, helpPanel.getSize().y / 2.0f);
    helpPanel.setPosition(cx, cy);
    helpPanel.setFillColor(sf::Color(8, 2, 3, 235));
    helpPanel.setOutlineThickness(2.0f);
    helpPanel.setOutlineColor(sf::Color(226, 30, 24));

    helpTitle.setFont(font);
    helpTitle.setString("HOW TO PLAY");
    helpTitle.setCharacterSize((unsigned int)(windowH * 0.06f));
    helpTitle.setLetterSpacing(5.0f);
    helpTitle.setFillColor(sf::Color(226, 30, 24));
    centerText(helpTitle, cx, cy - windowH * 0.33f);

    string lines[INSTRUCTION_LINES] =
    {
        "You escaped the vault, but the city alarm is blaring.",
        "Districts are vertices. Streets are edges.",
        "Reach the Airfield by clearing ten graph-algorithm missions.",
        "",
        "Select a vertex or edge to make the next algorithm decision.",
        "RUN   -  execute the algorithm to completion.",
        "STEP  -  show the next meaningful algorithm state.",
        "RESTART  -  restore the level to its start.",
        "",
        "Every wrong choice raises your HEAT. Run out of heat and you fail.",
        "Earn up to 3 stars per mission for optimal, mistake-free play."
    };

    float startY = cy - windowH * 0.23f;
    float gap = windowH * 0.052f;
    for (int i = 0; i < INSTRUCTION_LINES; i++)
    {
        helpLines[i].setFont(font);
        helpLines[i].setString(lines[i]);
        helpLines[i].setCharacterSize((unsigned int)(windowH * 0.03f));
        helpLines[i].setLetterSpacing(1.5f);
        helpLines[i].setFillColor(sf::Color(225, 215, 210));
        centerText(helpLines[i], cx, startY + i * gap);
    }

    helpHint.setFont(font);
    helpHint.setString("CLICK ANYWHERE OR PRESS ESC TO GO BACK");
    helpHint.setCharacterSize((unsigned int)(windowH * 0.026f));
    helpHint.setLetterSpacing(3.0f);
    helpHint.setFillColor(sf::Color(226, 30, 24));
    centerText(helpHint, cx, cy + windowH * 0.34f);
}

// build city skyline silhouette at bottom of menu
void MainMenuScreen::setupSkyline(float leftX, float rightX, float baselineY)
{
    float totalW = rightX - leftX;
    float maxH = panelH * 0.115f;

    // varied skyscraper height ratios for an authentic noir city skyline silhouette
    float heightRatios[SKYLINE_BUILDINGS] =
    {
        0.34f, 0.62f, 0.44f, 0.86f, 0.52f,
        0.96f, 0.68f, 0.40f, 0.78f, 1.00f,
        0.58f, 0.82f, 0.48f, 0.66f, 0.36f
    };

    float gap = 3.0f;
    float bldW = (totalW - gap * (SKYLINE_BUILDINGS - 1)) / (float)SKYLINE_BUILDINGS;

    for (int i = 0; i < SKYLINE_BUILDINGS; i++)
    {
        float bh = maxH * heightRatios[i];
        float bx = leftX + i * (bldW + gap);
        skylineBuildings[i].setSize(sf::Vector2f(bldW, bh));
        skylineBuildings[i].setPosition(bx, baselineY - bh);
        skylineBuildings[i].setFillColor(sf::Color(14, 5, 7, 230));
        skylineBuildings[i].setOutlineThickness(1.0f);
        skylineBuildings[i].setOutlineColor(sf::Color(180, 22, 24, 95));
    }

    // place tiny crisp lit skyscraper windows inside selected buildings
    int winBuildings[SKYLINE_WINDOWS] =
    {
        1, 1, 3, 3, 3, 4, 5, 5, 5, 6, 6,
        8, 8, 9, 9, 9, 10, 11, 11, 12, 13, 13
    };
    float winRelX[SKYLINE_WINDOWS] =
    {
        0.28f, 0.62f, 0.25f, 0.60f, 0.35f, 0.45f, 0.22f, 0.58f, 0.38f, 0.30f, 0.62f,
        0.26f, 0.58f, 0.24f, 0.62f, 0.42f, 0.44f, 0.28f, 0.60f, 0.42f, 0.26f, 0.58f
    };
    float winRelY[SKYLINE_WINDOWS] =
    {
        0.24f, 0.52f, 0.18f, 0.36f, 0.64f, 0.34f, 0.16f, 0.34f, 0.58f, 0.28f, 0.56f,
        0.22f, 0.50f, 0.14f, 0.36f, 0.62f, 0.32f, 0.22f, 0.54f, 0.38f, 0.24f, 0.52f
    };

    float winW = bldW * 0.20f;
    if (winW < 2.5f) winW = 2.5f;
    if (winW > 5.0f) winW = 5.0f;
    float winH = winW * 1.35f;

    for (int i = 0; i < SKYLINE_WINDOWS; i++)
    {
        int bIdx = winBuildings[i];
        sf::Vector2f bPos = skylineBuildings[bIdx].getPosition();
        sf::Vector2f bSize = skylineBuildings[bIdx].getSize();

        skylineWindows[i].setSize(sf::Vector2f(winW, winH));
        skylineWindows[i].setPosition(bPos.x + bSize.x * winRelX[i], bPos.y + bSize.y * winRelY[i]);
        skylineWindows[i].setFillColor(sf::Color(226, 36, 30, 180));
        windowPhase[i] = i * 0.95f;
    }

    // street horizon baseline & escape route dots
    skylineStreetLine.setSize(sf::Vector2f(totalW, 2.0f));
    skylineStreetLine.setPosition(leftX, baselineY);
    skylineStreetLine.setFillColor(sf::Color(226, 30, 24, 185));

    float dotPositions[3] = { 0.14f, 0.52f, 0.86f };
    for (int i = 0; i < 3; i++)
    {
        skylineRouteDots[i].setRadius(3.0f);
        skylineRouteDots[i].setOrigin(3.0f, 3.0f);
        skylineRouteDots[i].setPosition(leftX + totalW * dotPositions[i], baselineY + 1.0f);
        skylineRouteDots[i].setFillColor(sf::Color(255, 70, 58, 220));
    }
}

// position menu frame, accents, and decorative lines
void MainMenuScreen::setupBoxDesign()
{
    // position the architectural menu monolith on the left so the center street canyon shines
    panelW = windowW * 0.365f;
    panelH = windowH * 0.82f;
    panelX = windowW * 0.055f;
    panelY = (windowH - panelH) / 2.0f;

    float cutTL = 12.0f;
    float cutTR = 44.0f;
    float cutBR = 12.0f;
    float cutBL = 44.0f;

    // keep dimPanel synced as a reference bounds rectangle (unused directly in draw)
    dimPanel.setSize(sf::Vector2f(panelW, panelH));
    dimPanel.setOrigin(0.0f, 0.0f);
    dimPanel.setPosition(panelX, panelY);
    dimPanel.setFillColor(sf::Color::Transparent);
    dimPanel.setOutlineThickness(0.0f);

    // 1. drop shadow behind the monolith
    buildChamferBox(panelShadow, panelX + 6.0f, panelY + 8.0f, panelW, panelH, cutTL, cutTR, cutBR, cutBL);
    panelShadow.setFillColor(sf::Color(0, 0, 0, 140));

    // 2. subtle crimson ambient outer border
    buildChamferBox(panelOuterGlow, panelX - 4.0f, panelY - 4.0f, panelW + 8.0f, panelH + 8.0f, cutTL + 2.0f, cutTR + 2.0f, cutBR + 2.0f, cutBL + 2.0f);
    panelOuterGlow.setFillColor(sf::Color::Transparent);
    panelOuterGlow.setOutlineThickness(2.0f);
    panelOuterGlow.setOutlineColor(sf::Color(226, 30, 24, 58));

    // 3. smoked obsidian glass main body
    buildChamferBox(panelBody, panelX, panelY, panelW, panelH, cutTL, cutTR, cutBR, cutBL);
    panelBody.setFillColor(sf::Color(8, 4, 5, 212));
    panelBody.setOutlineThickness(1.8f);
    panelBody.setOutlineColor(sf::Color(200, 26, 24, 185));

    // 4. inner double-border architectural hairline frame
    float inset = 10.0f;
    buildChamferBox(panelInnerFrame, panelX + inset, panelY + inset, panelW - 2.0f * inset, panelH - 2.0f * inset,
        cutTL * 0.7f, cutTR * 0.85f, cutBR * 0.7f, cutBL * 0.85f);
    panelInnerFrame.setFillColor(sf::Color::Transparent);
    panelInnerFrame.setOutlineThickness(1.0f);
    panelInnerFrame.setOutlineColor(sf::Color(226, 30, 24, 72));

    // 5. bold crimson vertical structural left rail
    float railTop = panelY + cutTL + 12.0f;
    float railBot = panelY + panelH - cutBL - 12.0f;
    panelLeftRail.setSize(sf::Vector2f(4.0f, railBot - railTop));
    panelLeftRail.setPosition(panelX + 1.0f, railTop);
    panelLeftRail.setFillColor(sf::Color(226, 30, 24, 225));

    for (int i = 0; i < 2; i++)
    {
        railNodes[i].setRadius(3.5f);
        railNodes[i].setOrigin(3.5f, 3.5f);
        railNodes[i].setPosition(panelX + 3.0f, (i == 0) ? railTop : railBot);
        railNodes[i].setFillColor(sf::Color(255, 85, 72));
    }

    // 6. top sliding highlight accent along the upper box edge
    topRailLeft = panelX + cutTL + 6.0f;
    topRailWidth = panelW - cutTL - cutTR - 12.0f;
    topAccentBeam.setSize(sf::Vector2f(topRailWidth * 0.28f, 2.5f));
    topAccentBeam.setPosition(topRailLeft, panelY - 1.0f);
    topAccentBeam.setFillColor(sf::Color(255, 55, 42, 215));

    // 7. crisp architectural corner brackets hugging top-left & bottom-right of box
    float bLen = 22.0f;
    float bThick = 2.5f;
    sf::Color bCol(235, 36, 30, 220);

    // top-left outer bracket
    cornerBrackets[0].setSize(sf::Vector2f(bLen, bThick));
    cornerBrackets[0].setPosition(panelX - 6.0f, panelY - 6.0f);
    cornerBrackets[0].setFillColor(bCol);
    cornerBrackets[1].setSize(sf::Vector2f(bThick, bLen));
    cornerBrackets[1].setPosition(panelX - 6.0f, panelY - 6.0f);
    cornerBrackets[1].setFillColor(bCol);

    // bottom-right outer bracket
    cornerBrackets[2].setSize(sf::Vector2f(bLen, bThick));
    cornerBrackets[2].setPosition(panelX + panelW + 6.0f - bLen, panelY + panelH + 6.0f - bThick);
    cornerBrackets[2].setFillColor(bCol);
    cornerBrackets[3].setSize(sf::Vector2f(bThick, bLen));
    cornerBrackets[3].setPosition(panelX + panelW + 6.0f - bThick, panelY + panelH + 6.0f - bLen);
    cornerBrackets[3].setFillColor(bCol);

    // crisp subtle ruler ticks along right vertical edge of box
    for (int i = 4; i < 8; i++)
    {
        float ty = panelY + cutTR + 24.0f + (i - 4) * 14.0f;
        float tw = (i % 2 == 0) ? 10.0f : 5.0f;
        cornerBrackets[i].setSize(sf::Vector2f(tw, 1.5f));
        cornerBrackets[i].setPosition(panelX + panelW - tw - 5.0f, ty);
        cornerBrackets[i].setFillColor(sf::Color(226, 30, 24, 145));
    }

    // diagonal bevel highlights along the two bold 45-degree architectural cuts
    setupLineSegment(
        bevelHighlights[0],
        sf::Vector2f(panelX + panelW - cutTR + 4.0f, panelY - 4.0f),
        sf::Vector2f(panelX + panelW + 4.0f, panelY + cutTR - 4.0f),
        2.5f,
        sf::Color(245, 42, 34, 215)
    );
    setupLineSegment(
        bevelHighlights[1],
        sf::Vector2f(panelX - 4.0f, panelY + panelH - cutBL + 4.0f),
        sf::Vector2f(panelX + cutBL - 4.0f, panelY + panelH + 4.0f),
        2.5f,
        sf::Color(245, 42, 34, 215)
    );

    // 8. subtle escape-network micro-constellation in top-right header of the box
    sf::Vector2f netPts[HEADER_NET_NODES] =
    {
        sf::Vector2f(panelX + panelW - cutTR - 72.0f, panelY + 26.0f),
        sf::Vector2f(panelX + panelW - cutTR - 38.0f, panelY + 42.0f),
        sf::Vector2f(panelX + panelW - cutTR - 8.0f,  panelY + 24.0f),
        sf::Vector2f(panelX + panelW - 22.0f,         panelY + cutTR + 12.0f)
    };
    for (int i = 0; i < HEADER_NET_EDGES; i++)
    {
        setupLineSegment(headerEdges[i], netPts[i], netPts[i + 1], 1.2f, sf::Color(226, 30, 24, 110));
    }
    for (int i = 0; i < HEADER_NET_NODES; i++)
    {
        headerNodes[i].setRadius(2.8f);
        headerNodes[i].setOrigin(2.8f, 2.8f);
        headerNodes[i].setPosition(netPts[i]);
        headerNodes[i].setFillColor(sf::Color(245, 65, 52, 200));
    }

    // 9. minimal classy architectural framing brackets on the far right viewport corners
    float sMargin = 28.0f;
    float sLen = 30.0f;
    float sThick = 2.0f;
    sf::Color sCol(226, 30, 24, 145);

    // top-right viewport corner
    screenBrackets[0].setSize(sf::Vector2f(sLen, sThick));
    screenBrackets[0].setPosition(windowW - sMargin - sLen, sMargin);
    screenBrackets[0].setFillColor(sCol);
    screenBrackets[1].setSize(sf::Vector2f(sThick, sLen));
    screenBrackets[1].setPosition(windowW - sMargin - sThick, sMargin);
    screenBrackets[1].setFillColor(sCol);

    // bottom-right viewport corner
    screenBrackets[2].setSize(sf::Vector2f(sLen, sThick));
    screenBrackets[2].setPosition(windowW - sMargin - sLen, windowH - sMargin - sThick);
    screenBrackets[2].setFillColor(sCol);
    screenBrackets[3].setSize(sf::Vector2f(sThick, sLen));
    screenBrackets[3].setPosition(windowW - sMargin - sThick, windowH - sMargin - sLen);
    screenBrackets[3].setFillColor(sCol);
}

// load menu art, font, buttons, and help overlay
bool MainMenuScreen::load()
{
    if (!bgTexture.loadFromFile("assets/backgrounds/menu_bg.png"))
    {
        cout << "Could not load main menu background" << endl;
        return false;
    }
    bgTexture.setSmooth(true);
    bgSprite.setTexture(bgTexture);
    fitBackground();

    if (!font.loadFromFile("assets/fonts/BebasNeue-Regular.ttf"))
    {
        cout << "Could not load font" << endl;
        return false;
    }

    setupBoxDesign();

    float padL = panelW * 0.105f;
    if (padL < 54.0f) padL = 54.0f;
    float padR = panelW * 0.095f;
    if (padR < 50.0f) padR = 50.0f;

    float contentLeft = panelX + padL;
    float contentRight = panelX + panelW - padR;
    float contentW = contentRight - contentLeft;

    // title & subtitle inside the top architectural header
    titleText.setFont(font);
    titleText.setString("VAULT HEIST");
    titleText.setCharacterSize((unsigned int)(windowH * 0.105f));
    titleText.setLetterSpacing(3.0f);
    titleText.setFillColor(sf::Color(246, 241, 236));
    titleText.setOutlineThickness(2.5f);
    titleText.setOutlineColor(sf::Color(150, 12, 14));
    fitTextWidth(titleText, contentW);
    alignTextLeft(titleText, contentLeft, panelY + panelH * 0.145f);

    subtitleText.setFont(font);
    subtitleText.setString("THE ESCAPE NETWORK");
    subtitleText.setCharacterSize((unsigned int)(windowH * 0.036f));
    subtitleText.setLetterSpacing(6.5f);
    subtitleText.setFillColor(sf::Color(226, 30, 24));
    fitTextWidth(subtitleText, contentW);
    alignTextLeft(subtitleText, contentLeft + 2.0f, panelY + panelH * 0.252f);

    // street dashed road-stripe divider echoing the center city road
    float divY = panelY + panelH * 0.325f;
    curbTop.setSize(sf::Vector2f(contentW, 1.0f));
    curbTop.setPosition(contentLeft, divY - 6.0f);
    curbTop.setFillColor(sf::Color(226, 30, 24, 95));

    curbBottom.setSize(sf::Vector2f(contentW, 1.0f));
    curbBottom.setPosition(contentLeft, divY + 6.0f);
    curbBottom.setFillColor(sf::Color(226, 30, 24, 95));

    float dashPitch = contentW / (float)ROAD_DASH_COUNT;
    float dashW = dashPitch * 0.56f;
    for (int i = 0; i < ROAD_DASH_COUNT; i++)
    {
        roadDashes[i].setSize(sf::Vector2f(dashW, 3.0f));
        roadDashes[i].setPosition(contentLeft + i * dashPitch + (dashPitch - dashW) * 0.5f, divY - 1.5f);
        roadDashes[i].setFillColor(sf::Color(226, 30, 24, 210));
    }

    // street-plate option buttons connected by a vertical escape-route rail
    float railX = contentLeft + 8.0f;
    float btnLeft = contentLeft + 28.0f;
    float btnW = contentRight - btnLeft - 12.0f;
    float btnH = panelH * 0.102f;
    float firstY = panelY + panelH * 0.440f;
    float gap = panelH * 0.140f;

    routeRail.setSize(sf::Vector2f(1.5f, gap * (MENU_BUTTON_COUNT - 1)));
    routeRail.setPosition(railX - 0.75f, firstY);
    routeRail.setFillColor(sf::Color(200, 26, 24, 120));

    for (int i = 0; i < MENU_BUTTON_COUNT; i++)
    {
        float y = firstY + i * gap;
        buttonBaseX[i] = btnLeft;
        buttonBaseY[i] = y;
        hoverAnim[i] = (i == selected) ? 1.0f : 0.0f;

        // hitbox rectangle kept cleanly aligned with the button plate
        buttons[i].setSize(sf::Vector2f(btnW + 12.0f, btnH));
        buttons[i].setOrigin(0.0f, btnH / 2.0f);
        buttons[i].setPosition(btnLeft, y);
        buttons[i].setFillColor(sf::Color::Transparent);
        buttons[i].setOutlineThickness(0.0f);

        // chamfered metropolitan street-plate shape
        buildChamferBox(buttonPlates[i], 0.0f, 0.0f, btnW, btnH, 4.0f, 4.0f, 18.0f, 4.0f);
        buttonPlates[i].setPosition(btnLeft, y - btnH / 2.0f);
        buttonPlates[i].setFillColor(sf::Color(18, 7, 9, 210));
        buttonPlates[i].setOutlineThickness(1.5f);
        buttonPlates[i].setOutlineColor(sf::Color(125, 18, 22, 175));

        // vertical crimson route indicator bar on left of plate
        buttonAccents[i].setSize(sf::Vector2f(4.0f, btnH - 12.0f));
        buttonAccents[i].setOrigin(0.0f, (btnH - 12.0f) / 2.0f);
        buttonAccents[i].setPosition(btnLeft + 7.0f, y);
        buttonAccents[i].setFillColor(sf::Color(180, 24, 24, 185));

        // escape-network node beside each option
        buttonNodeHalos[i].setRadius(9.0f);
        buttonNodeHalos[i].setOrigin(9.0f, 9.0f);
        buttonNodeHalos[i].setPosition(railX, y);
        buttonNodeHalos[i].setFillColor(sf::Color(226, 30, 24, 0));

        buttonNodes[i].setRadius(4.2f);
        buttonNodes[i].setOrigin(4.2f, 4.2f);
        buttonNodes[i].setPosition(railX, y);
        buttonNodes[i].setFillColor(sf::Color(18, 6, 8));
        buttonNodes[i].setOutlineThickness(1.8f);
        buttonNodes[i].setOutlineColor(sf::Color(200, 26, 24, 190));

        // option text (unchanged font & option strings)
        buttonTexts[i].setFont(font);
        buttonTexts[i].setString(buttonLabels[i]);
        buttonTexts[i].setCharacterSize((unsigned int)(windowH * 0.040f));
        buttonTexts[i].setLetterSpacing(3.5f);
        buttonTexts[i].setFillColor(sf::Color(220, 212, 206));
        fitTextWidth(buttonTexts[i], btnW - 64.0f);
        alignTextLeft(buttonTexts[i], btnLeft + 24.0f, y);

        // crisp street-arrow chevron on right side of plate
        float chevLen = 10.0f;
        buttonChevronTop[i].setSize(sf::Vector2f(chevLen, 2.2f));
        buttonChevronTop[i].setOrigin(chevLen, 1.1f);
        buttonChevronTop[i].setRotation(42.0f);
        buttonChevronTop[i].setPosition(btnLeft + btnW - 22.0f, y);
        buttonChevronTop[i].setFillColor(sf::Color(245, 65, 55, 0));

        buttonChevronBot[i].setSize(sf::Vector2f(chevLen, 2.2f));
        buttonChevronBot[i].setOrigin(chevLen, 1.1f);
        buttonChevronBot[i].setRotation(-42.0f);
        buttonChevronBot[i].setPosition(btnLeft + btnW - 22.0f, y);
        buttonChevronBot[i].setFillColor(sf::Color(245, 65, 55, 0));
    }

    setupSkyline(contentLeft, contentRight, panelY + panelH * 0.945f);
    setupHelp();
    clock.restart();
    update();
    return true;
}

void MainMenuScreen::activate(int index)
{
    if (index == 0)
    {
        result = MENU_START_CAMPAIGN;
    }
    else if (index == 1)
    {
        showHelp = true;
    }
    else
    {
        result = MENU_EXIT;
    }
}

// handle menu button clicks, hover, and help popup close
void MainMenuScreen::handleEvent(const sf::Event& event, const sf::RenderWindow& window)
{
    if (showHelp)
    {
        if (event.type == sf::Event::MouseButtonPressed || (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape))
        {
            showHelp = false;
        }
        return;
    }

    if (event.type == sf::Event::MouseMoved)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
        for (int i = 0; i < MENU_BUTTON_COUNT; i++)
        {
            if (buttons[i].getGlobalBounds().contains(mouse))
            {
                selected = i;
            }
        }
    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
        for (int i = 0; i < MENU_BUTTON_COUNT; i++)
        {
            if (buttons[i].getGlobalBounds().contains(mouse))
            {
                selected = i;
                activate(i);
            }
        }
    }
    else if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Up)
        {
            selected = (selected + MENU_BUTTON_COUNT - 1) % MENU_BUTTON_COUNT;
        }
        else if (event.key.code == sf::Keyboard::Down)
        {
            selected = (selected + 1) % MENU_BUTTON_COUNT;
        }
        else if (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Space)
        {
            activate(selected);
        }
    }
}

// animate menu button highlights and idle glow
void MainMenuScreen::update()
{
    float t = clock.getElapsedTime().asSeconds();
    float pulse = (sin(t * 3.0f) + 1.0f) / 2.0f;

    // subtle animated crimson sheen gliding across the top edge of the box
    float beamW = topAccentBeam.getSize().x;
    float travel = (sin(t * 1.15f) + 1.0f) / 2.0f;
    topAccentBeam.setPosition(topRailLeft + (topRailWidth - beamW) * travel, panelY - 1.0f);
    topAccentBeam.setFillColor(sf::Color(255, 48 + (int)(30 * pulse), 38, 175 + (int)(75 * pulse)));

    // subtle breathing crimson rim aura on the architectural box
    panelOuterGlow.setOutlineColor(sf::Color(226, 30, 24, 42 + (int)(32 * pulse)));
    panelLeftRail.setFillColor(sf::Color(226, 26 + (int)(16 * pulse), 22, 205 + (int)(45 * pulse)));

    // gentle street-signal wave along the road-stripe divider dashes
    for (int i = 0; i < ROAD_DASH_COUNT; i++)
    {
        float wave = (sin(t * 2.6f - i * 0.65f) + 1.0f) / 2.0f;
        roadDashes[i].setFillColor(sf::Color(226, 28 + (int)(22 * wave), 24, 130 + (int)(115 * wave)));
    }

    // subtle breathing glow on skyscraper windows in the city skyline
    for (int i = 0; i < SKYLINE_WINDOWS; i++)
    {
        float twinkle = (sin(t * 1.4f + windowPhase[i]) + 1.0f) / 2.0f;
        if (i % 4 == 0)
        {
            // warm ivory-amber penthouse window
            skylineWindows[i].setFillColor(sf::Color(245, 200, 175, 95 + (int)(120 * twinkle)));
        }
        else
        {
            // crimson city-night window
            skylineWindows[i].setFillColor(sf::Color(232, 34, 28, 70 + (int)(145 * twinkle)));
        }
    }

    // smooth hover/selection animation for the 3 street-plate options
    float btnH = buttons[0].getSize().y;
    float plateW = buttons[0].getSize().x - 12.0f;

    for (int i = 0; i < MENU_BUTTON_COUNT; i++)
    {
        float target = (i == selected) ? 1.0f : 0.0f;
        hoverAnim[i] += (target - hoverAnim[i]) * 0.22f;
        float h = hoverAnim[i];
        float slide = 10.0f * h;

        buttonPlates[i].setPosition(buttonBaseX[i] + slide, buttonBaseY[i] - btnH / 2.0f);
        buttonPlates[i].setFillColor(sf::Color(
            (sf::Uint8)(18 + 144 * h),
            (sf::Uint8)(7 + 7 * h),
            (sf::Uint8)(9 + 9 * h),
            (sf::Uint8)(208 + 32 * h)
        ));
        buttonPlates[i].setOutlineColor(sf::Color(
            (sf::Uint8)(125 + 130 * h),
            (sf::Uint8)(18 + (24 + 34 * pulse) * h),
            (sf::Uint8)(22 + 16 * h),
            (sf::Uint8)(175 + 80 * h)
        ));

        buttonAccents[i].setSize(sf::Vector2f(3.5f + 2.5f * h, btnH - 12.0f));
        buttonAccents[i].setPosition(buttonBaseX[i] + slide + 7.0f, buttonBaseY[i]);
        buttonAccents[i].setFillColor(sf::Color(
            (sf::Uint8)(180 + 75 * h),
            (sf::Uint8)(24 + 195 * h),
            (sf::Uint8)(24 + 185 * h),
            (sf::Uint8)(170 + 85 * h)
        ));

        alignTextLeft(buttonTexts[i], buttonBaseX[i] + slide + 24.0f, buttonBaseY[i]);
        buttonTexts[i].setFillColor(sf::Color(
            (sf::Uint8)(215 + 40 * h),
            (sf::Uint8)(206 + 44 * h),
            (sf::Uint8)(200 + 45 * h)
        ));

        // route node glow beside the selected option
        buttonNodes[i].setFillColor(sf::Color(
            (sf::Uint8)(18 + 237 * h),
            (sf::Uint8)(6 + 54 * h),
            (sf::Uint8)(8 + 42 * h)
        ));
        buttonNodeHalos[i].setFillColor(sf::Color(255, 36, 28, (sf::Uint8)((55 + 45 * pulse) * h)));

        // right-side street chevron slides in & lights up
        float chevX = buttonBaseX[i] + slide + plateW - 22.0f + 4.0f * h;
        sf::Color chevCol(255, 225, 215, (sf::Uint8)(45 + 205 * h));
        buttonChevronTop[i].setPosition(chevX, buttonBaseY[i]);
        buttonChevronTop[i].setFillColor(chevCol);
        buttonChevronBot[i].setPosition(chevX, buttonBaseY[i]);
        buttonChevronBot[i].setFillColor(chevCol);
    }
}

// draw menu background, framed box, skyline, buttons, and help popup
void MainMenuScreen::draw(sf::RenderWindow& window)
{
    window.draw(bgSprite);

    // minimal right-side widescreen framing brackets
    for (int i = 0; i < 4; i++)
    {
        window.draw(screenBrackets[i]);
    }

    // classy chamfered architectural box layers
    window.draw(panelShadow);
    window.draw(panelOuterGlow);
    window.draw(panelBody);
    window.draw(panelInnerFrame);
    window.draw(panelLeftRail);
    for (int i = 0; i < 2; i++)
    {
        window.draw(railNodes[i]);
        window.draw(bevelHighlights[i]);
    }
    window.draw(topAccentBeam);
    for (int i = 0; i < 8; i++)
    {
        window.draw(cornerBrackets[i]);
    }

    // escape-network mini-constellation in box header
    for (int i = 0; i < HEADER_NET_EDGES; i++)
    {
        window.draw(headerEdges[i]);
    }
    for (int i = 0; i < HEADER_NET_NODES; i++)
    {
        window.draw(headerNodes[i]);
    }

    // title & subtitle
    window.draw(titleText);
    window.draw(subtitleText);

    // street dashed road-stripe divider
    window.draw(curbTop);
    window.draw(curbBottom);
    for (int i = 0; i < ROAD_DASH_COUNT; i++)
    {
        window.draw(roadDashes[i]);
    }

    // escape-route rail & street-plate options
    window.draw(routeRail);
    sf::RenderStates glowState(sf::BlendAdd);
    for (int i = 0; i < MENU_BUTTON_COUNT; i++)
    {
        window.draw(buttonNodeHalos[i], glowState);
        window.draw(buttonNodes[i]);
        window.draw(buttonPlates[i]);
        window.draw(buttonAccents[i]);
        window.draw(buttonTexts[i]);
        window.draw(buttonChevronTop[i]);
        window.draw(buttonChevronBot[i]);
    }

    // architectural city skyline silhouette at bottom of box
    for (int i = 0; i < SKYLINE_BUILDINGS; i++)
    {
        window.draw(skylineBuildings[i]);
    }
    for (int i = 0; i < SKYLINE_WINDOWS; i++)
    {
        window.draw(skylineWindows[i]);
    }
    window.draw(skylineStreetLine);
    for (int i = 0; i < 3; i++)
    {
        window.draw(skylineRouteDots[i]);
    }

    if (showHelp)
    {
        window.draw(helpBackdrop);
        window.draw(helpPanel);
        window.draw(helpTitle);
        for (int i = 0; i < INSTRUCTION_LINES; i++)
        {
            window.draw(helpLines[i]);
        }
        window.draw(helpHint);
    }
}
